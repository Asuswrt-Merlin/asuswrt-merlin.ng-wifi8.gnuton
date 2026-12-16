/*
   Copyright (c) 2017 Broadcom Corporation
   All Rights Reserved

    <:label-BRCM:2017:DUAL/GPL:standard

    Unless you and Broadcom execute a separate written software license
    agreement governing use of this software, this software is licensed
    to you under the terms of the GNU General Public License version 2
    (the "GPL"), available at http://www.broadcom.com/licenses/GPLv2.php,
    with the following added to such license:

       As a special exception, the copyright holders of this software give
       you permission to link this software with independent modules, and
       to copy and distribute the resulting executable under terms of your
       choice, provided that you also meet, for each linked independent
       module, the terms and conditions of the license of that module.
       An independent module is a module which is not derived from this
       software.  The special exception does not apply to any modifications
       of the software.

    Not withstanding the above, under no circumstances may you combine
    this software in any way with any other Broadcom software provided
    under a license other than the GPL, without Broadcom's express prior
    written consent.

:>
*/

#include "mac_drv.h"
#include "port_macro/pm_drv_defs.h"
#include "port_macro/pm_drv_pm50_cfg.h"

static mac_stats_t cached_stats[PM50_LANES];
static mac_speed_t mac_speed[PM50_LANES];
static uint8_t instance = 0;

static int _mac_read_status(mac_dev_t *mac_dev, mac_status_t *mac_status)
{
	int lane = mac_dev->mac_id;

	if (mac_speed[lane] > MAC_SPEED_UNKNOWN) {
		mac_status->link = 1;
		mac_status->speed = mac_speed[lane];
		mac_status->duplex = MAC_DUPLEX_FULL;
	}
	else {
		mac_status->link = 0;
		mac_status->speed = MAC_SPEED_UNKNOWN;
		mac_status->duplex = MAC_DUPLEX_UNKNOWN;
	}

	mac_dev_pause_get(mac_dev, &mac_status->pause_rx, &mac_status->pause_tx);

	return 0;
}

static int _mac_enable(mac_dev_t *mac_dev)
{
	int err = 0;
	int lane = mac_dev->mac_id;

	err |= pm_drv_pm50_mac_enable_set(instance, lane, 1, 1);

	return err;
}

static int _mac_disable(mac_dev_t *mac_dev)
{
	int err = 0;
	int lane = mac_dev->mac_id;

	err |= pm_drv_pm50_mac_enable_set(instance, lane, 0, 0);

	return err;
}

static int _mac_cfg_get(mac_dev_t *mac_dev, mac_cfg_t *mac_cfg)
{
	int lane = mac_dev->mac_id;

	mac_cfg->speed = mac_speed[lane];

	return 0;
}

static int _mac_cfg_set(mac_dev_t *mac_dev, mac_cfg_t *mac_cfg)
{
	int lane = mac_dev->mac_id;

	mac_speed[lane] = mac_cfg->speed;

	if (mac_cfg->speed != MAC_SPEED_UNKNOWN)
		mac_dev->stats_refresh_interval = mac_dev_get_stats_refresh_interval(mac_dev, 48, 40, mac_cfg->speed);

	return 0;
}

static int _mac_stats_get(mac_dev_t *mac_dev, mac_stats_t *mac_stats)
{
	int lane = mac_dev->mac_id;
	mac_stats_t *cached = &cached_stats[lane];
	pm50_stats_t stats = {};

	pm_drv_pm50_stats_get(instance, lane, &stats);

	cached->rx_byte +=			 			stats.RX_BYTES;
	cached->rx_packet +=					stats.RX_FRAMES;
	cached->rx_frame_64 +=					stats.RX_FRAMES_64;
	cached->rx_frame_65_127 +=				stats.RX_FRAMES_65_127;
	cached->rx_frame_128_255 +=				stats.RX_FRAMES_128_255;
	cached->rx_frame_256_511 +=				stats.RX_FRAMES_256_511;
	cached->rx_frame_512_1023 +=			stats.RX_FRAMES_512_1023;
	cached->rx_frame_1024_1518 +=			stats.RX_FRAMES_1024_1518;
	cached->rx_frame_1519_mtu +=			stats.RX_FRAMES_1519_1522 + stats.RX_FRAMES_1519_2047 + stats.RX_FRAMES_2048_4095 + stats.RX_FRAMES_4096_9216 + stats.RX_FRAMES_9217_16383;
	cached->rx_multicast_packet +=			stats.RX_MULTICAST_FRAME;
	cached->rx_broadcast_packet +=			stats.RX_BROADCAST_FRAMES;
	cached->rx_unicast_packet +=			stats.RX_UNICAST_FRAMES;
	cached->rx_alignment_error +=			0; // ??? stats.GRXALN;
	cached->rx_frame_length_error +=		stats.RX_LENGTH_OUT_OF_RANGE;
	cached->rx_code_error +=				stats.RX_CODE_ERRORS;
	cached->rx_carrier_sense_error +=		0; // ??? stats.GRXFCR;
	cached->rx_fcs_error +=					stats.RX_FCS_ERROR;
	cached->rx_undersize_packet +=			stats.RX_UNDERSIZE_FRAMES;
	cached->rx_oversize_packet +=			stats.RX_OVERSIZE_ERROR;
	cached->rx_fragments +=					stats.RX_FRAGMENTED_FRAMES;
	cached->rx_jabber +=					stats.RX_JABBER_FRAMES;
	cached->rx_overflow +=					0; // ??? stats.GRXTRFU;
	cached->rx_control_frame +=				stats.RX_CONTROL_FRAMES;
	cached->rx_pause_control_frame +=		stats.RX_PAUSE_FRAMES;
	cached->rx_unknown_opcode +=			stats.RX_UNSUPPORTED_OPCODE;

	cached->tx_byte +=						stats.TX_BYTES;
	cached->tx_packet +=					stats.TX_FRAMES;
	cached->tx_frame_64 +=					stats.TX_FRAMES_64;
	cached->tx_frame_65_127 +=				stats.TX_FRAMES_65_127;
	cached->tx_frame_128_255 +=				stats.TX_FRAMES_128_255;
	cached->tx_frame_256_511 +=				stats.TX_FRAMES_256_511;
	cached->tx_frame_512_1023 +=			stats.TX_FRAMES_512_1023;
	cached->tx_frame_1024_1518 +=			stats.TX_FRAMES_1024_1518;
	cached->tx_frame_1519_mtu +=			stats.TX_FRAMES_1519_1522 + stats.TX_FRAMES_1519_2047 + stats.TX_FRAMES_2048_4095 + stats.TX_FRAMES_4096_9216 + stats.TX_FRAMES_9217_16383;
	cached->tx_fcs_error +=					stats.TX_FCS_ERROR;
	cached->tx_multicast_packet +=			stats.TX_MULTICAST_FRAMES;
	cached->tx_broadcast_packet +=			stats.TX_BROADCAST_FRAMES;
	cached->tx_unicast_packet +=			stats.TX_UNICAST_FRAMES;
	cached->tx_total_collision +=			0; // ??? stats.GTXNCL;
	cached->tx_jabber_frame +=				stats.TX_JABBER_FRAMES;
	cached->tx_oversize_frame +=			stats.TX_OVERSIZE_FRAMES;
	cached->tx_undersize_frame +=			0; // ??? stats.GTXRPKT;
	cached->tx_fragments_frame +=			stats.TX_FRAGMENTED_FRAMES;
	cached->tx_error +=						stats.TX_ERROR_FRAMES;
	cached->tx_underrun +=					stats.TX_UNDERRUN_FRAMES;
	cached->tx_excessive_collision +=		0; // ??? stats.GTXXCL;
	cached->tx_late_collision +=			0; // ??? stats.GTXLCL;
	cached->tx_single_collision +=			0; // ??? stats.GTXSCL;
	cached->tx_multiple_collision +=		0; // ??? stats.GTXMCL;
	cached->tx_pause_control_frame +=		stats.TX_PAUSE_FRAMES;
	cached->tx_deferral_packet +=			0; // ??? stats.GTXDFR;
	cached->tx_excessive_deferral_packet +=	0; // ??? stats.GTXEDF;
	cached->tx_control_frame +=				stats.TX_CONTROL_FRAMES;
	cached->tx_fifo_errors +=				0; // ??? stats.GTXUFL;

	memcpy(mac_stats, cached, sizeof(mac_stats_t));

	return 0;
}

static int _mac_stats_clear(mac_dev_t *mac_dev)
{
	int lane = mac_dev->mac_id;

	memset(&cached_stats[lane], 0, sizeof(mac_stats_t));

	return 0;
}

static int _mac_loopback_get(mac_dev_t *mac_dev, mac_loopback_t *mac_loopback)
{
	int err = 0;
	int lane = mac_dev->mac_id;
	pm50_loopback_t pm50_loopback;

	err |= pm_drv_pm50_mac_loopback_get(instance, lane, &pm50_loopback);

	if (pm50_loopback == PM_LOOPBACK_LOCAL)
		*mac_loopback = MAC_LOOPBACK_LOCAL;
	else
		*mac_loopback = MAC_LOOPBACK_NONE;

	return err;
}

static int _mac_loopback_set(mac_dev_t *mac_dev, mac_loopback_t mac_loopback)
{
	int err = 0;
	int lane = mac_dev->mac_id;
	pm50_loopback_t pm50_loopback;

	if (mac_loopback == MAC_LOOPBACK_LOCAL)
		pm50_loopback = PM_LOOPBACK_LOCAL;
	else
		pm50_loopback = PM_LOOPBACK_UNKNOWN;

	err |= pm_drv_pm50_mac_loopback_set(instance, lane, pm50_loopback);

	return err;
}

static int _mac_pause_get(mac_dev_t *mac_dev, int *rx_enable, int *tx_enable)
{
	int err = 0;
	int lane = mac_dev->mac_id;

	err |= pm_drv_pm50_mac_pause_get(instance, lane, rx_enable, tx_enable);

	return err;
}

static int _mac_pause_set(mac_dev_t *mac_dev, int rx_enable, int tx_enable, char *src_addr)
{
	int err = 0;
	int lane = mac_dev->mac_id;

	err |= pm_drv_pm50_mac_pause_set(instance, lane, rx_enable, tx_enable);

	return err;
}

static int _mac_pfc_get(mac_dev_t *mac_dev, int *rx_enable, int *tx_enable)
{
	int err = 0;
	int lane = mac_dev->mac_id;

	err |= pm_drv_pm50_mac_pfc_get(instance, lane, rx_enable, tx_enable);

	return err;
}

static int _mac_pfc_set(mac_dev_t *mac_dev, int rx_enable, int tx_enable, char *src_addr)
{
	int err = 0;
	int lane = mac_dev->mac_id;

	err |= pm_drv_pm50_mac_pfc_set(instance, lane, rx_enable, tx_enable);

	return err;
}

mac_drv_t mac_drv_pm50 =
{
	.mac_type = MAC_TYPE_PM50,
	.name = "PM50",
	.read_status = _mac_read_status,
	.enable = _mac_enable,
	.disable = _mac_disable,
	.cfg_get = _mac_cfg_get,
	.cfg_set = _mac_cfg_set,
	.stats_get = _mac_stats_get,
	.stats_clear = _mac_stats_clear,
	.loopback_get = _mac_loopback_get,
	.loopback_set = _mac_loopback_set,
	.pause_get = _mac_pause_get,
	.pause_set = _mac_pause_set,
	.pfc_get = _mac_pfc_get,
	.pfc_set = _mac_pfc_set,
};
