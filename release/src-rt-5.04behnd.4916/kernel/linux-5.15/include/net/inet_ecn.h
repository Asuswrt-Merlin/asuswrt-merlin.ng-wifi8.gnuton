/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _INET_ECN_H_
#define _INET_ECN_H_

#include <linux/ip.h>
#include <linux/skbuff.h>
#include <linux/if_vlan.h>

#include <net/inet_sock.h>
#include <net/dsfield.h>
#include <net/checksum.h>

enum {
	INET_ECN_NOT_ECT = 0,
	INET_ECN_ECT_1 = 1,
	INET_ECN_ECT_0 = 2,
	INET_ECN_CE = 3,
	INET_ECN_MASK = 3,
};

extern int sysctl_tunnel_ecn_log;

static inline int INET_ECN_is_ce(__u8 dsfield)
{
	return (dsfield & INET_ECN_MASK) == INET_ECN_CE;
}

static inline int INET_ECN_is_not_ect(__u8 dsfield)
{
	return (dsfield & INET_ECN_MASK) == INET_ECN_NOT_ECT;
}

static inline int INET_ECN_is_capable(__u8 dsfield)
{
	return dsfield & INET_ECN_ECT_0;
}

/*
 * RFC 3168 9.1.1
 *  The full-functionality option for ECN encapsulation is to copy the
 *  ECN codepoint of the inside header to the outside header on
 *  encapsulation if the inside header is not-ECT or ECT, and to set the
 *  ECN codepoint of the outside header to ECT(0) if the ECN codepoint of
 *  the inside header is CE.
 */
static inline __u8 INET_ECN_encapsulate(__u8 outer, __u8 inner)
{
	outer &= ~INET_ECN_MASK;
#ifdef CONFIG_BCM_KF_ECN_RFC6040
	/* RFC 6040 Section 4.1 - Normal Mode (Simple Copy)
	 * When CONFIG_BCM_KF_ECN_RFC6040 is enabled, use RFC 6040 "normal mode"
	 * encapsulation which directly copies all ECN bits from inner to outer header.
	 */
	outer |= (inner & INET_ECN_MASK);
#else
	outer |= !INET_ECN_is_ce(inner) ? (inner & INET_ECN_MASK) :
					  INET_ECN_ECT_0;
#endif
	return outer;
}

static inline void INET_ECN_xmit(struct sock *sk)
{
	inet_sk(sk)->tos |= INET_ECN_ECT_0;
	if (inet6_sk(sk) != NULL)
		inet6_sk(sk)->tclass |= INET_ECN_ECT_0;
}

static inline void INET_ECN_dontxmit(struct sock *sk)
{
	inet_sk(sk)->tos &= ~INET_ECN_MASK;
	if (inet6_sk(sk) != NULL)
		inet6_sk(sk)->tclass &= ~INET_ECN_MASK;
}

#define IP6_ECN_flow_init(label) do {		\
      (label) &= ~htonl(INET_ECN_MASK << 20);	\
    } while (0)

#define	IP6_ECN_flow_xmit(sk, label) do {				\
	if (INET_ECN_is_capable(inet6_sk(sk)->tclass))			\
		(label) |= htonl(INET_ECN_ECT_0 << 20);			\
    } while (0)

static inline int IP_ECN_set_ce(struct iphdr *iph)
{
	u32 ecn = (iph->tos + 1) & INET_ECN_MASK;
	__be16 check_add;

	/*
	 * After the last operation we have (in binary):
	 * INET_ECN_NOT_ECT => 01
	 * INET_ECN_ECT_1   => 10
	 * INET_ECN_ECT_0   => 11
	 * INET_ECN_CE      => 00
	 */
	if (!(ecn & 2))
		return !ecn;

	/*
	 * The following gives us:
	 * INET_ECN_ECT_1 => check += htons(0xFFFD)
	 * INET_ECN_ECT_0 => check += htons(0xFFFE)
	 */
	check_add = (__force __be16)((__force u16)htons(0xFFFB) +
				     (__force u16)htons(ecn));

	iph->check = csum16_add(iph->check, check_add);
	iph->tos |= INET_ECN_CE;
	return 1;
}

static inline int IP_ECN_set_ect1(struct iphdr *iph)
{
	if ((iph->tos & INET_ECN_MASK) != INET_ECN_ECT_0)
		return 0;

	iph->check = csum16_add(iph->check, htons(0x1));
	iph->tos ^= INET_ECN_MASK;
	return 1;
}

static inline void IP_ECN_clear(struct iphdr *iph)
{
	iph->tos &= ~INET_ECN_MASK;
}

static inline void ipv4_copy_dscp(unsigned int dscp, struct iphdr *inner)
{
	dscp &= ~INET_ECN_MASK;
	ipv4_change_dsfield(inner, INET_ECN_MASK, dscp);
}

struct ipv6hdr;

/* Note:
 * IP_ECN_set_ce() has to tweak IPV4 checksum when setting CE,
 * meaning both changes have no effect on skb->csum if/when CHECKSUM_COMPLETE
 * In IPv6 case, no checksum compensates the change in IPv6 header,
 * so we have to update skb->csum.
 */
static inline int IP6_ECN_set_ce(struct sk_buff *skb, struct ipv6hdr *iph)
{
	__be32 from, to;

	if (INET_ECN_is_not_ect(ipv6_get_dsfield(iph)))
		return 0;

	from = *(__be32 *)iph;
	to = from | htonl(INET_ECN_CE << 20);
	*(__be32 *)iph = to;
	if (skb->ip_summed == CHECKSUM_COMPLETE)
		skb->csum = csum_add(csum_sub(skb->csum, (__force __wsum)from),
				     (__force __wsum)to);
	return 1;
}

static inline int IP6_ECN_set_ect1(struct sk_buff *skb, struct ipv6hdr *iph)
{
	__be32 from, to;

	if ((ipv6_get_dsfield(iph) & INET_ECN_MASK) != INET_ECN_ECT_0)
		return 0;

	from = *(__be32 *)iph;
	to = from ^ htonl(INET_ECN_MASK << 20);
	*(__be32 *)iph = to;
	if (skb->ip_summed == CHECKSUM_COMPLETE)
		skb->csum = csum_add(csum_sub(skb->csum, (__force __wsum)from),
				     (__force __wsum)to);
	return 1;
}

static inline void ipv6_copy_dscp(unsigned int dscp, struct ipv6hdr *inner)
{
	dscp &= ~INET_ECN_MASK;
	ipv6_change_dsfield(inner, INET_ECN_MASK, dscp);
}

#ifdef CONFIG_BCM_KF_ECN_RFC6040
/**
 * __ecn_get_ip_offset - Calculate offset from network_header to IP header
 * @skb: packet buffer
 * @proto_out: output parameter for inner protocol (IPv4/IPv6)
 *
 * Skips VLAN tags (including QinQ) to find the actual IP header.
 * Returns offset in bytes from skb->network_header to IP header,
 * or -1 if unable to determine.
 */
static inline int __ecn_get_ip_offset(const struct sk_buff *skb, __be16 *proto_out)
{
	__be16 proto = skb->protocol;
	int offset = 0;

	/* Skip VLAN tags to find actual IP header */
	while (eth_type_vlan(proto)) {
		struct vlan_hdr vhdr, *vh;

		vh = skb_header_pointer(skb, skb_network_offset(skb) + offset,
					sizeof(vhdr), &vhdr);
		if (!vh)
			return -1;  /* Can't read VLAN header */

		proto = vh->h_vlan_encapsulated_proto;
		offset += VLAN_HLEN;
	}

	if (proto_out)
		*proto_out = proto;

	/*TODO: Handle PPPoE*/
	return offset;
}
#endif /* CONFIG_BCM_KF_ECN_RFC6040 */

static inline int INET_ECN_set_ce(struct sk_buff *skb)
{
#ifdef CONFIG_BCM_KF_ECN_RFC6040
	__be16 proto;
	int offset;

	/* Skip VLANs to find actual IP header */
	offset = __ecn_get_ip_offset(skb, &proto);
	if (offset < 0)
		return 0;

	/* Write CE to actual IP header */
	switch (proto) {
	case cpu_to_be16(ETH_P_IP):
		{
			unsigned char *ptr = skb_network_header(skb) + offset;

			if (ptr + sizeof(struct iphdr) <= skb_tail_pointer(skb))
				return IP_ECN_set_ce((struct iphdr *)ptr);
		}
		break;
	case cpu_to_be16(ETH_P_IPV6):
		{
			unsigned char *ptr = skb_network_header(skb) + offset;

			if (ptr + sizeof(struct ipv6hdr) <= skb_tail_pointer(skb))
				return IP6_ECN_set_ce(skb, (struct ipv6hdr *)ptr);
		}
		break;
	}

	return 0;
#else
	switch (skb_protocol(skb, true)) {
	case cpu_to_be16(ETH_P_IP):
		if (skb_network_header(skb) + sizeof(struct iphdr) <=
		    skb_tail_pointer(skb))
			return IP_ECN_set_ce(ip_hdr(skb));
		break;

	case cpu_to_be16(ETH_P_IPV6):
		if (skb_network_header(skb) + sizeof(struct ipv6hdr) <=
		    skb_tail_pointer(skb))
			return IP6_ECN_set_ce(skb, ipv6_hdr(skb));
		break;
	}

	return 0;
#endif
}

static inline int INET_ECN_set_ect1(struct sk_buff *skb)
{
#ifdef CONFIG_BCM_KF_ECN_RFC6040
	__be16 proto;
	int offset;

	/* Skip VLANs to find actual IP header */
	offset = __ecn_get_ip_offset(skb, &proto);
	if (offset < 0)
		return 0;

	/* Write ECT1 to actual IP header */
	switch (proto) {
	case cpu_to_be16(ETH_P_IP):
		{
			unsigned char *ptr = skb_network_header(skb) + offset;

			if (ptr + sizeof(struct iphdr) <= skb_tail_pointer(skb))
				return IP_ECN_set_ect1((struct iphdr *)ptr);
		}
		break;
	case cpu_to_be16(ETH_P_IPV6):
		{
			unsigned char *ptr = skb_network_header(skb) + offset;

			if (ptr + sizeof(struct ipv6hdr) <= skb_tail_pointer(skb))
				return IP6_ECN_set_ect1(skb, (struct ipv6hdr *)ptr);
		}
		break;
	}

	return 0;
#else
	switch (skb_protocol(skb, true)) {
	case cpu_to_be16(ETH_P_IP):
		if (skb_network_header(skb) + sizeof(struct iphdr) <=
		    skb_tail_pointer(skb))
			return IP_ECN_set_ect1(ip_hdr(skb));
		break;

	case cpu_to_be16(ETH_P_IPV6):
		if (skb_network_header(skb) + sizeof(struct ipv6hdr) <=
		    skb_tail_pointer(skb))
			return IP6_ECN_set_ect1(skb, ipv6_hdr(skb));
		break;
	}

	return 0;
#endif
}

/*
 * RFC 6040 4.2
 *  To decapsulate the inner header at the tunnel egress, a compliant
 *  tunnel egress MUST set the outgoing ECN field to the codepoint at the
 *  intersection of the appropriate arriving inner header (row) and outer
 *  header (column) in Figure 4
 *
 *      +---------+------------------------------------------------+
 *      |Arriving |            Arriving Outer Header               |
 *      |   Inner +---------+------------+------------+------------+
 *      |  Header | Not-ECT | ECT(0)     | ECT(1)     |     CE     |
 *      +---------+---------+------------+------------+------------+
 *      | Not-ECT | Not-ECT |Not-ECT(!!!)|Not-ECT(!!!)| <drop>(!!!)|
 *      |  ECT(0) |  ECT(0) | ECT(0)     | ECT(1)     |     CE     |
 *      |  ECT(1) |  ECT(1) | ECT(1) (!) | ECT(1)     |     CE     |
 *      |    CE   |      CE |     CE     |     CE(!!!)|     CE     |
 *      +---------+---------+------------+------------+------------+
 *
 *             Figure 4: New IP in IP Decapsulation Behaviour
 *
 *  returns 0 on success
 *          1 if something is broken and should be logged (!!! above)
 *          2 if packet should be dropped
 */
static inline int __INET_ECN_decapsulate(__u8 outer, __u8 inner, bool *set_ce)
{
	if (INET_ECN_is_not_ect(inner)) {
		switch (outer & INET_ECN_MASK) {
		case INET_ECN_NOT_ECT:
			return 0;
		case INET_ECN_ECT_0:
		case INET_ECN_ECT_1:
			return 1;
		case INET_ECN_CE:
			return 2;
		}
	}

	*set_ce = INET_ECN_is_ce(outer);
	return 0;
}

static inline int INET_ECN_decapsulate(struct sk_buff *skb,
				       __u8 outer, __u8 inner)
{
	bool set_ce = false;
	int rc;

	rc = __INET_ECN_decapsulate(outer, inner, &set_ce);
	if (!rc) {
		if (set_ce)
			INET_ECN_set_ce(skb);
		else if ((outer & INET_ECN_MASK) == INET_ECN_ECT_1)
			INET_ECN_set_ect1(skb);
	}

	return rc;
}

#ifdef CONFIG_BCM_KF_ECN_RFC6040
/* Helper to read inner packet's dsfield, handling VLAN tags */
static inline int __ecn_get_inner_dsfield(struct sk_buff *skb, __u8 *inner)
{
	__be16 proto;
	int offset;

	/* Skip VLANs to find actual IP header */
	offset = __ecn_get_ip_offset(skb, &proto);
	if (offset < 0)
		return -1;  /* Can't determine protocol */

	/* Read inner TOS/dsfield from actual IP header */
	switch (proto) {
	case htons(ETH_P_IP):
		{
			struct iphdr iph_buf, *iph;

			iph = skb_header_pointer(skb,
						 skb_network_offset(skb) + offset,
						 sizeof(iph_buf), &iph_buf);
			if (!iph)
				return -1;
			*inner = iph->tos;
		}
		break;
	case htons(ETH_P_IPV6):
		{
			struct ipv6hdr ip6h_buf, *ip6h;

			ip6h = skb_header_pointer(skb,
						  skb_network_offset(skb) + offset,
						  sizeof(ip6h_buf), &ip6h_buf);
			if (!ip6h)
				return -1;
			*inner = ipv6_get_dsfield(ip6h);
		}
		break;
	default:
		return -1;
	}

	return 0;
}
#endif /* CONFIG_BCM_KF_ECN_RFC6040 */

static inline int IP_ECN_decapsulate(const struct iphdr *oiph,
				     struct sk_buff *skb)
{
	__u8 inner;

#ifdef CONFIG_BCM_KF_ECN_RFC6040
	if (__ecn_get_inner_dsfield(skb, &inner) < 0)
		return 0;
#else
	switch (skb_protocol(skb, true)) {
	case htons(ETH_P_IP):
		inner = ip_hdr(skb)->tos;
		break;
	case htons(ETH_P_IPV6):
		inner = ipv6_get_dsfield(ipv6_hdr(skb));
		break;
	default:
		return 0;
	}
#endif

	return INET_ECN_decapsulate(skb, oiph->tos, inner);
}

static inline int IP6_ECN_decapsulate(const struct ipv6hdr *oipv6h,
				      struct sk_buff *skb)
{
	__u8 inner;

#ifdef CONFIG_BCM_KF_ECN_RFC6040
	if (__ecn_get_inner_dsfield(skb, &inner) < 0)
		return 0;
#else
	switch (skb_protocol(skb, true)) {
	case htons(ETH_P_IP):
		inner = ip_hdr(skb)->tos;
		break;
	case htons(ETH_P_IPV6):
		inner = ipv6_get_dsfield(ipv6_hdr(skb));
		break;
	default:
		return 0;
	}
#endif

	return INET_ECN_decapsulate(skb, ipv6_get_dsfield(oipv6h), inner);
}
#endif
