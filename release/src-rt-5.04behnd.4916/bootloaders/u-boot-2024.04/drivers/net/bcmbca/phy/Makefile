PROFILE  = $(shell cat ../../../.last_profile)
ifneq ($(findstring BUILD_HND_MFG=, $(shell cat ../../../targets/$(PROFILE)/$(PROFILE))),)
EXTRA_CFLAGS += -DHND_MFG
endif

BRCM_CHIP = $(patsubst "bcm%",%,$(CONFIG_SYS_SOC))
BCMBCA_PATH = $(srctree)/drivers/net/bcmbca
ccflags-y += -Wno-error=attribute-warning # For _LML build

DRV_OBJS :=

EXTRA_CFLAGS += -I$(BCMBCA_PATH)/phy
EXTRA_CFLAGS += -I$(BCMBCA_PATH)/lport
EXTRA_CFLAGS += -I$(BCMBCA_PATH)/lport/ag
EXTRA_CFLAGS += -I$(BCMBCA_PATH)/xrdp
EXTRA_CFLAGS += -I$(srctree)/include/dt-bindings/leds

ifdef CONFIG_BCMBCA_PMC
EXTRA_CFLAGS += -I$(srctree)/arch/$(ARCH)/mach-bcmbca/pmc
endif

EXTRA_CFLAGS += -DCONFIG_BCM9$(BRCM_CHIP) -D_BYTE_ORDER_LITTLE_ENDIAN_

# XPORT
ifneq ($(findstring _$(strip $(BRCM_CHIP))_,_4912_6813_4918_6776_68880_6837_68375_),)
ifeq ($(strip $(BRCM_CHIP)),4912)
    XPORT_CHIP=4912A0
endif
ifeq ($(strip $(BRCM_CHIP)),6813)
    XPORT_CHIP=6813A0
endif
ifeq ($(strip $(BRCM_CHIP)),4918)
    XPORT_CHIP=4918A0
endif
ifeq ($(strip $(BRCM_CHIP)),6776)
    XPORT_CHIP=6776A0
endif
ifeq ($(strip $(BRCM_CHIP)),6888)
    XPORT_CHIP=6888A0
endif
ifeq ($(strip $(BRCM_CHIP)),68880)
    XPORT_CHIP=6888A0
endif
ifeq ($(strip $(BRCM_CHIP)),6837)
    XPORT_CHIP=6837A0
endif
ifeq ($(strip $(BRCM_CHIP)),68375)
    XPORT_CHIP=68375A0
endif
ifeq ($(strip $(BRCM_CHIP)),4918)
    XPORT_CHIP=4918A0
endif
    DRV_OBJS += ../xport/xport_drv.o
    DRV_OBJS += ../xport/xport_stats.o
    DRV_OBJS += $(patsubst %.c, ../%.o, $(shell cd $(BCMBCA_PATH) && find xport/ag/$(XPORT_CHIP) -type f -name '*.c'))
    EXTRA_CFLAGS += -I$(BCMBCA_PATH)/xport -I$(BCMBCA_PATH)/xport/ag/$(XPORT_CHIP)
endif

# Merlin28 mptwo
ifneq ($(findstring _$(strip $(BRCM_CHIP))_,_6858_6756_),)
    EXTRA_CFLAGS += -DEXCLUDE_STD_HEADERS -DUINT16_MAX=0xFFFF
    EXTRA_CFLAGS += -include linux/kernel.h -include linux/types.h -include linux/string.h
    EXTRA_CFLAGS += -I$(BCMBCA_PATH)/phy/merlin_mptwo/include
    EXTRA_CFLAGS += -I$(BCMBCA_PATH)/phy/merlin_mptwo/src
    DRV_OBJS += merlin_mptwo/serdes_wrapper.o
endif

# Merlin16 shortfin
ifneq ($(findstring _$(strip $(BRCM_CHIP))_,_68880_6837_63146_4912_6813_6765_6766_6764_4918_),)
    EXTRA_CFLAGS += -DEXCLUDE_STD_HEADERS -DUINT16_MAX=0xFFFF
    EXTRA_CFLAGS += -include linux/kernel.h -include linux/types.h -include linux/string.h -include vsprintf.h
    EXTRA_CFLAGS += -I$(BCMBCA_PATH)/phy/merlin_shortfin/include
    DRV_OBJS += $(patsubst %.c, %.o, $(shell cd $(BCMBCA_PATH)/phy && find merlin_shortfin -type f -name '*.c'))
endif

# Merlin16 shasta
ifneq ($(findstring _$(strip $(BRCM_CHIP))_,_68880_6837_),)
    EXTRA_CFLAGS += -DEXCLUDE_STD_HEADERS -DUINT16_MAX=0xFFFF
    EXTRA_CFLAGS += -include linux/kernel.h -include linux/types.h -include linux/string.h -include vsprintf.h
    EXTRA_CFLAGS += -I$(BCMBCA_PATH)/phy/merlin_shasta/include
    DRV_OBJS += $(patsubst %.c, %.o, $(shell cd $(BCMBCA_PATH)/phy && find merlin_shasta -type f -name '*.c'))
endif

# Merlin8 phy1
ifneq ($(findstring _$(strip $(BRCM_CHIP))_,_68375_4918_),)
    EXTRA_CFLAGS += -DEXCLUDE_STD_HEADERS -DUINT16_MAX=0xFFFF
    EXTRA_CFLAGS += -include linux/kernel.h -include linux/types.h -include linux/string.h -include vsprintf.h -include stdlib.h
    EXTRA_CFLAGS += -I$(BCMBCA_PATH)/phy/merlin8_phy1/include
    DRV_OBJS += $(patsubst %.c, %.o, $(shell cd $(BCMBCA_PATH)/phy && find merlin8_phy1 -type f -name '*.c'))
endif

ifneq ($(findstring _$(strip $(BRCM_CHIP))_,_6858_6856_6855_68880_6837_68375_4908_63178_47622_6756_63146_4912_6813_4918_6765_6766_6764_),)
    DRV_OBJS += mac_drv.o
    DRV_OBJS += bus_drv.o
    DRV_OBJS += phy_drv.o
    DRV_OBJS += phy_drv_mii.o
    DRV_OBJS += phy_drv_brcm.o
    DRV_OBJS += dt_access.o
    DRV_OBJS += $(if $(wildcard $(srctree)/drivers/net/bcmbca/phy/dt_parsing.c),dt_parsing.o,dt_parsing_preb.o)
ifeq ($(strip ${BRCM_CHIP}),6858)
    DRV_OBJS += mdio_drv_common.o
    DRV_OBJS += mdio_drv_v1.o
    DRV_OBJS += bus_drv_mdio_v1.o
    DRV_OBJS += mac_drv_lport.o
    DRV_OBJS += phy_drv_egphy.o
    DRV_OBJS += phy_drv_ext1.o
    DRV_OBJS += phy_drv_ext2.o
    DRV_OBJS += phy_drv_ext3.o
    DRV_OBJS += serdes_access.o
    DRV_OBJS += phy_drv_mptwo.o
    EXTRA_CFLAGS += -DBUS_MDIO_V1
    EXTRA_CFLAGS += -DMAC_LPORT
    EXTRA_CFLAGS += -DPHY_EGPHY -DPHY_EXT1 -DPHY_EXT2 -DPHY_EXT3 -DPHY_MPTWO
    EXTRA_CFLAGS += -DSERDES_MODULE_DETECT
endif
ifeq ($(strip ${BRCM_CHIP}),6856)
    DRV_OBJS += unimac_drv_impl1.o
    DRV_OBJS += mdio_drv_common.o
    DRV_OBJS += mdio_drv_v1.o
    DRV_OBJS += bus_drv_mdio_v1.o
    DRV_OBJS += mac_drv_unimac.o
    DRV_OBJS += phy_drv_egphy.o
    DRV_OBJS += phy_drv_sgmii_plus2.o
    DRV_OBJS += phy_drv_ext1.o
    DRV_OBJS += phy_drv_ext3.o
    DRV_OBJS += brcm_rgmii.o
    EXTRA_CFLAGS += -DBUS_MDIO_V1
    EXTRA_CFLAGS += -DBRCM_RGMII
    EXTRA_CFLAGS += -DMAC_UNIMAC
    EXTRA_CFLAGS += -DPHY_EGPHY -DPHY_SGMII -DPHY_EXT1 -DPHY_EXT3
endif
ifeq ($(strip ${BRCM_CHIP}),6855)
    DRV_OBJS += unimac_drv_impl2.o
    DRV_OBJS += mdio_drv_common.o
    DRV_OBJS += mdio_drv_v1.o
    DRV_OBJS += bus_drv_mdio_v1.o
    DRV_OBJS += mac_drv_unimac.o
    DRV_OBJS += phy_drv_egphy.o
    DRV_OBJS += phy_drv_sgmii_plus2.o
    DRV_OBJS += phy_drv_ext1.o
    DRV_OBJS += phy_drv_ext3.o
    DRV_OBJS += brcm_rgmii.o
    DRV_OBJS += xrdp_led_init.o
    EXTRA_CFLAGS += -DBUS_MDIO_V1
    EXTRA_CFLAGS += -DBRCM_RGMII
    EXTRA_CFLAGS += -DMAC_UNIMAC -DBRCM_64B_UMAC_MIB
    EXTRA_CFLAGS += -DPHY_EGPHY -DPHY_SGMII -DPHY_EXT1 -DPHY_EXT3
    EXTRA_CFLAGS += -DXRDP_LED
endif
ifneq ($(findstring _$(strip $(BRCM_CHIP))_,_68880_6837_),)
    DRV_OBJS += unimac_drv_impl2.o
    DRV_OBJS += mdio_drv_common.o
    DRV_OBJS += mdio_drv_v1.o
    DRV_OBJS += bus_drv_mdio_v1.o
    DRV_OBJS += mac_drv_unimac.o
    DRV_OBJS += ephy_led_init.o
    DRV_OBJS += eth_phy_top.o
    DRV_OBJS += mac_drv_xport.o
    DRV_OBJS += phy_drv_egphy.o
    DRV_OBJS += serdes_access.o
    DRV_OBJS += phy_drv_shortfin.o
    DRV_OBJS += phy_drv_shasta.o
    DRV_OBJS += phy_drv_ext3.o
    EXTRA_CFLAGS += -DBUS_MDIO_V1
    EXTRA_CFLAGS += -DMAC_UNIMAC -DBRCM_64B_UMAC_MIB -DMAC_XPORT
    EXTRA_CFLAGS += -DPHY_EGPHY -DPHY_SHORTFIN -DPHY_SHASTA -DPHY_EXT3
    EXTRA_CFLAGS += -DSERDES_MODULE_DETECT
    EXTRA_CFLAGS += -DEPHY_LED
endif
ifneq ($(findstring _$(strip $(BRCM_CHIP))_,_68375_),)
    DRV_OBJS += mdio_drv_common.o
    DRV_OBJS += mdio_drv_v1.o
    DRV_OBJS += bus_drv_mdio_v1.o
    DRV_OBJS += mac_drv_xport.o
    DRV_OBJS += eth_phy_top.o
    DRV_OBJS += serdes_access.o
    DRV_OBJS += phy_drv_merlin8_phy1.o
    DRV_OBJS += phy_drv_ext3.o
    DRV_OBJS += ephy_led_init.o
    EXTRA_CFLAGS += -DBUS_MDIO_V1
    EXTRA_CFLAGS += -DMAC_XPORT
    EXTRA_CFLAGS += -DPHY_EXT3 -DPHY_MERLIN8_PHY1
    EXTRA_CFLAGS += -DSERDES_MODULE_DETECT -DSERDES_LINK_POWER_DOWN
    EXTRA_CFLAGS += -DEPHY_LED
endif
ifeq ($(strip ${BRCM_CHIP}),47622)
    DRV_OBJS += unimac_drv_impl1.o
    DRV_OBJS += mac_drv_unimac.o
    DRV_OBJS += mdio_drv_common.o
    DRV_OBJS += mdio_drv_sf2.o
    DRV_OBJS += bus_drv_sf2.o
    DRV_OBJS += mac_drv_sf2.o
    DRV_OBJS += ephy_led_init.o
    DRV_OBJS += brcm_rgmii.o
    DRV_OBJS += phy_drv_dsl_phy.o
    DRV_OBJS += phy_drv_dsl_serdes.o
    DRV_OBJS += phy_drv_138class_serdes.o
    DRV_OBJS += phy_drv_dsl_848xx.o
    DRV_OBJS += phy_drv_ext3.o
    EXTRA_CFLAGS += -DBRCM_RGMII -DDSL_DEVICES
    EXTRA_CFLAGS += -DMAC_SF2_EXTERNAL -DMAC_UNIMAC
    EXTRA_CFLAGS += -DPHY_DSL_GPHY -DPHY_M2M -DEPHY_LED
    EXTRA_CFLAGS += -DPHY_138CLASS_SERDES -DPHY_EXT3
endif
ifeq ($(strip ${BRCM_CHIP}),4908)
    DRV_OBJS += mdio_drv_common.o
    DRV_OBJS += mdio_drv_sf2.o
    DRV_OBJS += bus_drv_sf2.o
    DRV_OBJS += mac_drv_sf2.o
    DRV_OBJS += ephy_led_init.o
    DRV_OBJS += brcm_rgmii.o
    DRV_OBJS += phy_drv_dsl_serdes.o
    DRV_OBJS += phy_drv_138class_serdes.o
    DRV_OBJS += phy_drv_dsl_848xx.o
    DRV_OBJS += phy_drv_dsl_phy.o
    DRV_OBJS += phy_drv_ext3.o
    EXTRA_CFLAGS += -DBRCM_RGMII -DPHY_EXT3 -DPHY_138CLASS_SERDES -DDSL_DEVICES
    EXTRA_CFLAGS += -DMAC_SF2
    EXTRA_CFLAGS += -DPHY_DSL_GPHY -DPHY_M2M -DEPHY_LED
endif
ifeq ($(strip ${BRCM_CHIP}),63178)
    DRV_OBJS += mdio_drv_common.o
    DRV_OBJS += mdio_drv_sf2.o
    DRV_OBJS += bus_drv_sf2.o
    DRV_OBJS += mac_drv_sf2.o
    DRV_OBJS += ephy_led_init.o
    DRV_OBJS += brcm_rgmii.o
    DRV_OBJS += phy_drv_dsl_phy.o
    EXTRA_CFLAGS += -DBRCM_RGMII -DDSL_DEVICES
    EXTRA_CFLAGS += -DMAC_SF2
    EXTRA_CFLAGS += -DPHY_DSL_GPHY -DPHY_M2M -DEPHY_LED
endif
ifeq ($(strip ${BRCM_CHIP}),6756)
    DRV_OBJS += mdio_drv_common.o
    DRV_OBJS += mdio_drv_sf2.o
    DRV_OBJS += bus_drv_sf2.o
    DRV_OBJS += mac_drv_sf2.o
    DRV_OBJS += ephy_led_init.o
    DRV_OBJS += phy_drv_ext3.o
    DRV_OBJS += brcm_rgmii.o
    DRV_OBJS += serdes_access.o
    DRV_OBJS += Serdes6756Class/merlin28_shortfin_config.o
    DRV_OBJS += phy_drv_dsl_phy.o
    DRV_OBJS += phy_drv_dsl_serdes.o
    DRV_OBJS += phy_drv_dsl_848xx.o
    DRV_OBJS += phy_drv_6756class_serdes.o
    EXTRA_CFLAGS += -DBRCM_RGMII -DDSL_DEVICES
    EXTRA_CFLAGS += -DMAC_SF2_DUAL
    EXTRA_CFLAGS += -DPHY_DSL_GPHY -DPHY_M2M -DPHY_EXT3 -DEPHY_LED
    EXTRA_CFLAGS += -DPHY_6756CLASS_SERDES -I$(BCMBCA_PATH)/phy/Serdes6756Class -DEXCLUDE_STD_HEADERS
endif
ifeq ($(strip ${BRCM_CHIP}),63146)
    DRV_OBJS += unimac_drv_impl2.o
    DRV_OBJS += mdio_drv_common.o
    DRV_OBJS += mdio_drv_v1.o
    DRV_OBJS += bus_drv_mdio_v1.o
    DRV_OBJS += mac_drv_unimac.o
    DRV_OBJS += phy_drv_dsl_phy.o
    DRV_OBJS += ephy_led_init.o
    DRV_OBJS += brcm_rgmii.o
    EXTRA_CFLAGS += -DBUS_MDIO_V1
    EXTRA_CFLAGS += -DBRCM_RGMII -DDSL_DEVICES
    EXTRA_CFLAGS += -DMAC_UNIMAC -DBRCM_64B_UMAC_MIB
    EXTRA_CFLAGS += -DPHY_DSL_GPHY -DEPHY_LED
ifdef CONFIG_BCMBCA_SERDES
    DRV_OBJS += serdes_access.o
    DRV_OBJS += Serdes146Class/merlin16_shortfin_config.o
    DRV_OBJS += phy_drv_146class_serdes.o
    DRV_OBJS += phy_drv_dsl_serdes.o
    DRV_OBJS += phy_drv_dsl_848xx.o
    DRV_OBJS += phy_drv_ext3.o
    EXTRA_CFLAGS += -DPHY_EXT3
    EXTRA_CFLAGS += -DPHY_146CLASS_SERDES -I$(BCMBCA_PATH)/phy/Serdes146Class -DEXCLUDE_STD_HEADERS
endif
endif
ifeq ($(strip ${BRCM_CHIP}),4912)
    DRV_OBJS += unimac_drv_impl2.o
    DRV_OBJS += mdio_drv_common.o
    DRV_OBJS += mdio_drv_v1.o
    DRV_OBJS += bus_drv_mdio_v1.o
    DRV_OBJS += mac_drv_unimac.o
    DRV_OBJS += mac_drv_xport.o
    DRV_OBJS += phy_drv_dsl_phy.o
    DRV_OBJS += ephy_led_init.o
    DRV_OBJS += brcm_rgmii.o
    EXTRA_CFLAGS += -DBUS_MDIO_V1
    EXTRA_CFLAGS += -DBRCM_RGMII -DDSL_DEVICES
    EXTRA_CFLAGS += -DMAC_UNIMAC -DBRCM_64B_UMAC_MIB -DMAC_XPORT
    EXTRA_CFLAGS += -DPHY_DSL_GPHY -DEPHY_LED
    EXTRA_CFLAGS += -DPHY_146CLASS_SERDES -I$(BCMBCA_PATH)/phy/Serdes146Class -DEXCLUDE_STD_HEADERS
ifdef CONFIG_BCMBCA_SERDES
    DRV_OBJS += serdes_access.o
    DRV_OBJS += Serdes146Class/merlin16_shortfin_config.o
    DRV_OBJS += phy_drv_146class_serdes.o
    DRV_OBJS += phy_drv_dsl_serdes.o
    DRV_OBJS += phy_drv_dsl_848xx.o
    DRV_OBJS += phy_drv_ext3.o
    EXTRA_CFLAGS += -DPHY_EXT3
    EXTRA_CFLAGS += -DPHY_146CLASS_SERDES -I$(BCMBCA_PATH)/phy/Serdes146Class -DEXCLUDE_STD_HEADERS
endif
endif
ifeq ($(strip ${BRCM_CHIP}),6813)
    DRV_OBJS += unimac_drv_impl2.o
    DRV_OBJS += mdio_drv_common.o
    DRV_OBJS += mdio_drv_v1.o
    DRV_OBJS += bus_drv_mdio_v1.o
    DRV_OBJS += eth_phy_top.o
    DRV_OBJS += mac_drv_unimac.o
    DRV_OBJS += mac_drv_xport.o
    DRV_OBJS += phy_drv_dsl_phy.o
    DRV_OBJS += ephy_led_init.o
    EXTRA_CFLAGS += -DBUS_MDIO_V1
    EXTRA_CFLAGS += -DDSL_DEVICES
    EXTRA_CFLAGS += -DMAC_UNIMAC -DBRCM_64B_UMAC_MIB -DMAC_XPORT
    EXTRA_CFLAGS += -DPHY_DSL_GPHY -DEPHY_LED -DXPHY_LED_FIXUP
    EXTRA_CFLAGS += -DPHY_146CLASS_SERDES -I$(BCMBCA_PATH)/phy/Serdes146Class -DEXCLUDE_STD_HEADERS
ifdef CONFIG_BCMBCA_SERDES
    DRV_OBJS += serdes_access.o
    DRV_OBJS += Serdes146Class/merlin16_shortfin_config.o
    DRV_OBJS += phy_drv_146class_serdes.o
    DRV_OBJS += phy_drv_dsl_serdes.o
    DRV_OBJS += phy_drv_dsl_848xx.o
    DRV_OBJS += phy_drv_ext3.o
    EXTRA_CFLAGS += -DPHY_EXT3
    EXTRA_CFLAGS += -DPHY_146CLASS_SERDES -I$(BCMBCA_PATH)/phy/Serdes146Class -DEXCLUDE_STD_HEADERS
endif
endif
ifeq ($(strip ${BRCM_CHIP}),4918)
    DRV_OBJS += mdio_drv_common.o
    DRV_OBJS += mdio_drv_v1.o
    DRV_OBJS += bus_drv_mdio_v1.o
    DRV_OBJS += eth_phy_top.o
    DRV_OBJS += mac_drv_xport.o
    DRV_OBJS += phy_drv_dsl_phy.o
    DRV_OBJS += ephy_led_init.o
    EXTRA_CFLAGS += -DBUS_MDIO_V1
    EXTRA_CFLAGS += -DDSL_DEVICES
    EXTRA_CFLAGS += -DMAC_XPORT
    EXTRA_CFLAGS += -DPHY_M2M -DEPHY_LED -DXPHY_LED_FIXUP
    EXTRA_CFLAGS += -DPHY_146CLASS_SERDES -I$(BCMBCA_PATH)/phy/Serdes146Class -DEXCLUDE_STD_HEADERS
ifdef CONFIG_BCMBCA_SERDES
    DRV_OBJS += serdes_access.o
    DRV_OBJS += Serdes146Class/merlin16_shortfin_config.o
    DRV_OBJS += phy_drv_146class_serdes.o
    DRV_OBJS += phy_drv_dsl_serdes.o
    DRV_OBJS += phy_drv_dsl_848xx.o
    DRV_OBJS += phy_drv_ext3.o
    EXTRA_CFLAGS += -DPHY_EXT3
    EXTRA_CFLAGS += -DPHY_146CLASS_SERDES -I$(BCMBCA_PATH)/phy/Serdes146Class -DEXCLUDE_STD_HEADERS
    EXTRA_CFLAGS := -I$(BCMBCA_PATH)/phy/merlin8_phy1/include $(EXTRA_CFLAGS) # Set merlin8 include on the top over merlin16 shared for PCS
endif
endif
ifeq ($(strip ${BRCM_CHIP}),6765)
    DRV_OBJS += mdio_drv_common.o
    DRV_OBJS += mdio_drv_sf2.o
    DRV_OBJS += bus_drv_sf2.o
    DRV_OBJS += mac_drv_sf2.o
    DRV_OBJS += ephy_led_init.o
    DRV_OBJS += phy_drv_ext3.o
    DRV_OBJS += eth_phy_top.o
    DRV_OBJS += serdes_access.o
    DRV_OBJS += Serdes146Class/merlin16_shortfin_config.o
    DRV_OBJS += phy_drv_146class_serdes.o
    DRV_OBJS += phy_drv_dsl_serdes.o
    DRV_OBJS += phy_drv_dsl_848xx.o
    DRV_OBJS += phy_drv_dsl_phy.o
    EXTRA_CFLAGS += -DDSL_DEVICES
    EXTRA_CFLAGS += -DMAC_SF2_DUAL -DRESCAL_BY_XPHY -DPHY_SHARED_REF_CLK
    EXTRA_CFLAGS += -DPHY_DSL_GPHY -DPHY_M2M -DPHY_EXT3 -DEPHY_LED -DXPHY_LED_FIXUP
    EXTRA_CFLAGS += -DPHY_146CLASS_SERDES -I$(BCMBCA_PATH)/phy/Serdes146Class -DEXCLUDE_STD_HEADERS
endif
ifeq ($(strip ${BRCM_CHIP}),6766)
    DRV_OBJS += mdio_drv_common.o
    DRV_OBJS += mdio_drv_sf2.o
    DRV_OBJS += bus_drv_sf2.o
    DRV_OBJS += mac_drv_sf2.o
    DRV_OBJS += ephy_led_init.o
    DRV_OBJS += phy_drv_ext3.o
    DRV_OBJS += serdes_access.o
    DRV_OBJS += Serdes146Class/merlin16_shortfin_config.o
    DRV_OBJS += phy_drv_146class_serdes.o
    DRV_OBJS += phy_drv_dsl_serdes.o
    DRV_OBJS += phy_drv_dsl_848xx.o
    DRV_OBJS += phy_drv_dsl_phy.o
    EXTRA_CFLAGS += -DDSL_DEVICES
    EXTRA_CFLAGS += -DMAC_SF2_DUAL -DPHY_SHARED_REF_CLK
    EXTRA_CFLAGS += -DPHY_DSL_GPHY -DPHY_M2M -DPHY_EXT3 -DEPHY_LED
    EXTRA_CFLAGS += -DPHY_146CLASS_SERDES -I$(BCMBCA_PATH)/phy/Serdes146Class -DEXCLUDE_STD_HEADERS
endif
ifeq ($(strip ${BRCM_CHIP}),6764)
    DRV_OBJS += mdio_drv_common.o
    DRV_OBJS += mdio_drv_sf2.o
    DRV_OBJS += bus_drv_sf2.o
    DRV_OBJS += mac_drv_sf2.o
    DRV_OBJS += ephy_led_init.o
    DRV_OBJS += phy_drv_ext3.o
    DRV_OBJS += serdes_access.o
    DRV_OBJS += Serdes146Class/merlin16_shortfin_config.o
    DRV_OBJS += phy_drv_146class_serdes.o
    DRV_OBJS += phy_drv_dsl_serdes.o
    DRV_OBJS += phy_drv_dsl_848xx.o
    DRV_OBJS += phy_drv_dsl_phy.o
    EXTRA_CFLAGS += -DDSL_DEVICES
    EXTRA_CFLAGS += -DMAC_SF2_DUAL -DPHY_SHARED_REF_CLK
    EXTRA_CFLAGS += -DPHY_DSL_GPHY -DPHY_M2M -DPHY_EXT3 -DEPHY_LED
    EXTRA_CFLAGS += -DPHY_146CLASS_SERDES -I$(BCMBCA_PATH)/phy/Serdes146Class -DEXCLUDE_STD_HEADERS
endif
endif

ifneq ($(findstring _$(strip $(BRCM_CHIP))_,_63158_4908_),)
    DRV_OBJS += ephy_led_init.o
    DRV_OBJS += dt_access.o
endif
ifneq ($(findstring _$(strip $(BRCM_CHIP))_,_63138_63148_),)
    DRV_OBJS += ephy_led_init_impl2.o
    DRV_OBJS += dt_access.o
endif

ifneq ("$(CONFIG_BCM_SELECTIVE_PHYS)", "y")
    EXTRA_CFLAGS += -DCONFIG_BCM_PHY_MAKO_A0
    EXTRA_CFLAGS += -DCONFIG_BCM_PHY_ORCA_A0
    EXTRA_CFLAGS += -DCONFIG_BCM_PHY_ORCA_B0
    EXTRA_CFLAGS += -DCONFIG_BCM_PHY_BLACKFIN_A0
    EXTRA_CFLAGS += -DCONFIG_BCM_PHY_BLACKFIN_B0
    EXTRA_CFLAGS += -DCONFIG_BCM_PHY_SHORTFIN_B0
    EXTRA_CFLAGS += -DCONFIG_BCM_PHY_LONGFIN_A0
    EXTRA_CFLAGS += -DCONFIG_BCM_PHY_LONGFIN_B0
    EXTRA_CFLAGS += -DCONFIG_BCM_PHY_KAUAI_A0
    EXTRA_CFLAGS += -DCONFIG_BCM_PHY_LANAI_A0
    EXTRA_CFLAGS += -DCONFIG_BCM_PHY_NIIHAU_A0
    EXTRA_CFLAGS += -DCONFIG_BCM_PHY_XPHY_16
    EXTRA_CFLAGS += -DCONFIG_BCM_PHY_XPHY_8
endif


obj-y += DRV_OBJS

$(obj)/dt_parsing_preb.o:
	cp $(srctree)/drivers/net/bcmbca/phy/dt_parsing.o $(obj)/dt_parsing_preb.o
