/*
<:copyright-BRCM:2025:DUAL/GPL:standard 

   Copyright (c) 2025 Broadcom 
   All Rights Reserved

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

#include "pmc_drv.h"
#include "clk_rst.h"
#include "BPCM.h"
#include "pmc_pll.h"

int pll_vco_freq_get(unsigned int pll_addr, unsigned int *fvco);
int pll_vco_freq_get(unsigned int pll_addr, unsigned int *fvco)
{
	int ret = 0;
	u32 ndiv, pdiv;

	ret = pmc_pll_get_ndiv_pdiv(pll_addr, &ndiv, &pdiv);
	
	if (!ret)
		*fvco = (PLL_REFCLK * ndiv) / pdiv;

	return ret;
}

int pll_ch_freq_get(unsigned int pll_addr, unsigned int ch, unsigned int *freq)
{
	int ret;
	unsigned int fvco, mdiv;
	
	ret = pll_vco_freq_get(pll_addr, &fvco);
	if (ret != 0)
		return -1;

	ret = pmc_pll_get_chn_mdiv(pll_addr, ch, &mdiv);
	if (ret != 0)
		return -1;

	*freq = fvco / mdiv;

	return 0;
}

int biu_ch_freq_get(unsigned int ch, unsigned int *freq)
{
    return pll_ch_freq_get(PMB_ADDR_BIU_PLL, ch, freq);
}
EXPORT_SYMBOL(biu_ch_freq_get);

#if defined(PMB_ADDR_RDPPLL)
unsigned long get_rdp_freq(unsigned int *rdp_freq)
{
	return pll_ch_freq_get(PMB_ADDR_RDPPLL, XRDPPLL_RUNNER_CHANNEL, rdp_freq);
}
EXPORT_SYMBOL(get_rdp_freq);
#endif

int pll_ch_freq_set(unsigned int pll_addr, unsigned int ch, unsigned int mdiv)
{
	return pmc_pll_set_chn_mdiv(pll_addr, ch, mdiv);
}

int pll_ch_freq_set_offs(unsigned int pll_addr, unsigned int ch, unsigned int mdiv, unsigned int offset)
{
	/* offset is not needed as it can be calculated with pll_addr and ch */
	return pll_ch_freq_set(pll_addr, ch, mdiv);
}

static void set_vreg_clk(void)
{
	int ret;
	BPCM_CLKRST_VREG_CONTROL vreg_control_reg;

	vreg_control_reg.Bits.enable = 1;
	vreg_control_reg.Bits.counter = VREG_COUNTER_VALUE;
#if defined(CONFIG_BCM94918)
	printk("##### 4918 VERIFY VREG_COUNTER_VALUE=%d\n", VREG_COUNTER_VALUE);
#endif
	ret = WriteBPCMRegister(PMB_ADDR_CHIP_CLKRST,
				CLKRSTBPCMRegOffset(vreg_control),
				vreg_control_reg.Reg32);
	if (ret)
		printk("Failed to writeBPCMRegister CHIP_CLKRST block "
		       "VREG_CONTROL. Error=%d\n", ret);
}

void bcm_set_vreg_sync(void)
{
	set_vreg_clk();
}
EXPORT_SYMBOL(bcm_set_vreg_sync);

int pll_ch_mdiv_get(unsigned int pll_addr, unsigned int ch, unsigned int *pmdiv);
int pll_ch_mdiv_get(unsigned int pll_addr, unsigned int ch, unsigned int *pmdiv)
{
	return pmc_pll_get_chn_mdiv(pll_addr, ch, pmdiv);
}

int pll_ch_mdiv_set(unsigned int pll_addr, unsigned int ch, unsigned int mdiv);
int pll_ch_mdiv_set(unsigned int pll_addr, unsigned int ch, unsigned int mdiv)
{
	return pmc_pll_set_chn_mdiv(pll_addr, ch, mdiv);
}

#if defined(PMB_ADDR_RDPPLL)
static int _xrdp_div_get(unsigned int *div)
{
    return pll_ch_mdiv_get(PMB_ADDR_RDPPLL, XRDPPLL_RUNNER_CHANNEL, div);
}

static int _xrdp_div_set(unsigned int div)
{
    return pll_ch_mdiv_set(PMB_ADDR_RDPPLL, XRDPPLL_RUNNER_CHANNEL, div);
}

static unsigned int xrdp_divider;

int xrdp_div_get(int *enable)
{
    unsigned int _xrdp_divider = 0;

    if (!xrdp_divider)
        _xrdp_div_get(&xrdp_divider);

    if (_xrdp_div_get(&_xrdp_divider))
        return -1;

    *enable = (_xrdp_divider != xrdp_divider);

    return 0;
}
EXPORT_SYMBOL(xrdp_div_get);

int xrdp_div_set(int enable)
{
    unsigned int _xrdp_divider;

    if (!xrdp_divider)
        _xrdp_div_get(&xrdp_divider);

    _xrdp_divider = enable ? xrdp_divider * 4 : xrdp_divider;
    if (_xrdp_div_set(_xrdp_divider))
        return -1;

    return 0;
}
EXPORT_SYMBOL(xrdp_div_set);
#endif
