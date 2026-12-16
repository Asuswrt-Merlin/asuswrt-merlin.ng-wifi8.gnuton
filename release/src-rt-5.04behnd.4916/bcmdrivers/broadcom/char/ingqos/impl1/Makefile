obj-$(CONFIG_BCM_INGQOS) += bcm_ingqos.o

bcm_ingqos-objs += bcm_ingqos_dep.o

$(obj)/bcm_ingqos_dep.o:
	cp $(obj)/bcm_ingqos.o $@
	@echo "cmd_$@ := cp $< $@" > $(dir $@).$(notdir $@).cmd

applinks:

