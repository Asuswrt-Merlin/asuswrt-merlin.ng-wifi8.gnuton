obj-$(CONFIG_BCM_CMDLIST) += cmdlist.o

cmdlist-objs += cmdlist_dep.o

$(obj)/cmdlist_dep.o:
	cp $(obj)/cmdlist.o $@
	@echo "cmd_$@ := cp $< $@" > $(dir $@).$(notdir $@).cmd

applinks:

