obj-$(CONFIG_BCM_LICENSE) += bcm_license.o

bcm_license-objs += bcm_license_dep.o

$(obj)/bcm_license_dep.o:
	cp $(obj)/bcm_license.o $@
	@echo "cmd_$@ := cp $< $@" > $(dir $@).$(notdir $@).cmd

applinks:

