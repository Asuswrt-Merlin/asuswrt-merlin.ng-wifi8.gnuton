obj-$(CONFIG_BCM_CHIPINFO) := chipinfo.o 

chipinfo-objs += chipinfo_dep.o

$(obj)/chipinfo_dep.o:
	cp $(obj)/chipinfo.o $@
	@echo "cmd_$@ := cp $< $@" > $(dir $@).$(notdir $@).cmd

applinks:

