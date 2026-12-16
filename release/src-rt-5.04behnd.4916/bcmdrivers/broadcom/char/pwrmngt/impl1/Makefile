obj-$(CONFIG_BCM_PWRMNGT) += pwrmngtd.o

pwrmngtd-objs += pwrmngtd_dep.o

$(obj)/pwrmngtd_dep.o:
	cp $(obj)/pwrmngtd.o $@
	@echo "cmd_$@ := cp $< $@" > $(dir $@).$(notdir $@).cmd

applinks:

