obj-$(CONFIG_BCM_BDMF) = bdmf.o

bdmf-objs += bdmf_dep.o

$(obj)/bdmf_dep.o:
	cp $(obj)/bdmf.o $@
	@echo "cmd_$@ := cp $< $@" > $(dir $@).$(notdir $@).cmd

applinks:

