# File: bcmdrivers/char/pdc/bcm963xx/Makefile
#
# Makefile for the BCM63xx Crypto PDC module
#

obj-$(CONFIG_BCM_PDC) += bcmpdc.o

bcmpdc-objs += pdc.o pdc_debug.o

ccflags-y += -I$(src) -I$(INC_BRCMDRIVER_PUB_PATH)/$(BRCM_BOARD) -I$(INC_BRCMDRIVER_PUB_PATH)/$(BRCM_BOARD)/pmc
ccflags-y += -Werror -Wfatal-errors

clean:
	rm -f core *.o *.a .*.cmd *.ko
