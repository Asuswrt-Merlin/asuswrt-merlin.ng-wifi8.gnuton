#
# Toplevel Makefile for the BCM947xx Linux Router release
#
# Copyright (C) 2026, Broadcom. All Rights Reserved.
#
# Permission to use, copy, modify, and/or distribute this software for any
# purpose with or without fee is hereby granted, provided that the above
# copyright notice and this permission notice appear in all copies.
#
# THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES
# WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF
# MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY
# SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES
# WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION
# OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN
# CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
#
#
# <<Broadcom-WL-IPTag/Open>>
#
# $Id: toplevel-release.mk 840757 2024-05-31 03:21:04Z $
#

SRCBASE := $(CURDIR)
RELEASEDIR := $(shell (cd $(SRCBASE)/.. && pwd -P))
ARCH ?= mips
PLT ?= mipsel

ifeq ($(PLT),arm)
ARCH = arm
endif

install: all
	install -d $(RELEASEDIR)/image
	+$(MAKE) -C ../components/router install PLT=$(PLT)
	-cp ../components/router/$(PLT)/linux.trx $(RELEASEDIR)/image/linux-glibc.trx
	-cp ../components/router/$(PLT)-uclibc/linux.trx $(RELEASEDIR)/image/linux.trx
	-cp ../components/router/$(PLT)-uclibc/linux-gzip.trx $(RELEASEDIR)/image/linux-gzip.trx
	-cp ../components/router/$(PLT)-uclibc/linux.bin $(RELEASEDIR)/image/linux.bin
	-cp dongle/rte/wl/builds/4322-bmac-usbap/roml-ag-nodis/rtecdc.exe $(RELEASEDIR)/image/rtecdc-4323.exe
	-cp dongle/rte/wl/builds/43236-bmac-usbap/roml-ag-nodis/rtecdc.exe $(RELEASEDIR)/image/rtecdc-43236.exe
	# Create linux-apsta.trx or linux-ap.trx sibling
	+$(MAKE) -C ../components/router sibling SIBLING_INSTALL_DIR=$(RELEASEDIR)/image
ifneq ($(wildcard ../components/cfe),)
	cp ../components/cfe/build/broadcom/bcm947xx/cfe.bin $(RELEASEDIR)/image/
	cp ../components/cfe/build/broadcom/bcm947xx/compressed/cfez.bin $(RELEASEDIR)/image/
ifneq ($(PLT),arm)
	# Clean and make one more time linked at 3MB
	+$(MAKE) -C ../components/cfe clean
	+$(MAKE) -C ../components/cfe CFG_TEXT_START=0x80300000
	cp ../components/cfe/build/broadcom/bcm947xx/cfe.bin $(RELEASEDIR)/image/cfe4.bin
	cp ../components/cfe/build/broadcom/bcm947xx/compressed/cfez.bin $(RELEASEDIR)/image/cfez4.bin
	# Clean and make one more time with GigE
	+$(MAKE) -C ../components/cfe clean
	+$(MAKE) -C ../components/cfe CFG_PCI=1
	cp ../components/cfe/build/broadcom/bcm947xx/cfe.bin $(RELEASEDIR)/image/cfe-gige.bin
	cp ../components/cfe/build/broadcom/bcm947xx/compressed/cfez.bin $(RELEASEDIR)/image/cfez-gige.bin
	# Clean and make one more time with GMAC
	+$(MAKE) -C ../components/cfe clean
	+$(MAKE) -C ../components/cfe CFG_GMAC=1
	cp ../components/cfe/build/broadcom/bcm947xx/cfe.bin $(RELEASEDIR)/image/cfe-gmac.bin
	cp ../components/cfe/build/broadcom/bcm947xx/compressed/cfez.bin $(RELEASEDIR)/image/cfez-gmac.bin
	cp ../components/cfe/build/chipimages/bcm5357/cfe_script.cfesh $(RELEASEDIR)/image/
else
	# Clean and make one more time with CA7
	+$(MAKE) -C ../components/cfe clean
	+$(MAKE) -C ../components/cfe CFG_PMU=1 CFG_NFLASH=1
	cp ../components/cfe/build/broadcom/bcm947xx/cfe.bin $(RELEASEDIR)/image/cfe-a7.bin
	cp ../components/cfe/build/broadcom/bcm947xx/compressed/cfez.bin $(RELEASEDIR)/image/cfez-a7.bin
endif
	# Clean and make one more time with NFLASH
	+$(MAKE) -C ../components/cfe ARCH=$(ARCH) clean
	+$(MAKE) -C ../components/cfe ARCH=$(ARCH) CFG_GMAC=1 CFG_NFLASH=1
	cp ../components/cfe/build/broadcom/bcm947xx/cfe.bin $(RELEASEDIR)/image/cfe-nflash.bin
	cp ../components/cfe/build/broadcom/bcm947xx/compressed/cfez.bin $(RELEASEDIR)/image/cfez-nflash.bin
endif
	cp ../components/nvram/*.txt $(RELEASEDIR)/image/

all clean:
	+$(MAKE) -C ../components/router PLT=$(PLT) $@
ifneq ($(wildcard ../components/cfe),)
	+$(MAKE) -C ../components/cfe ARCH=$(ARCH) $@
endif

.PHONY: all clean install

# This comment block must stay at the bottom of the file.
# Local Variables:
# mode: makefile-gmake
# fill-column: 80
# End:
#
# vim: filetype=make sw=2 tw=80 cc=+1 noet
