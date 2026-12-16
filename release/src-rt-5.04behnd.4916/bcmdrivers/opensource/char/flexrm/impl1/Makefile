# File: bcmdrivers/char/flexrm/bcm963xx/Makefile
#
# Makefile for the BCM63xx Crypto FlexRM module
#

obj-$(CONFIG_BCM_FLEXRM) += bcmflex.o

bcmflex-objs += flexrm.o

ccflags-y += -I$(src) -I$(INC_BRCMDRIVER_PUB_PATH)/$(BRCM_BOARD) -I$(INC_BRCMDRIVER_PUB_PATH)/$(BRCM_BOARD)/pmc
ccflags-y += -Werror -Wfatal-errors

ifneq ($(strip $(CONFIG_BCM_SPU_HW_OFFLOAD)),)
ccflags-y += -I$(INC_RDPA_MW_PATH) $(INC_RDP_FLAGS)
endif
clean:
	rm -f core *.o *.a .*.cmd *.ko
