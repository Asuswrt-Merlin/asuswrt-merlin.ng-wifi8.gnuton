obj-$(CONFIG_BCM_PKTRUNNER) += pktrunner.o

pktrunner-objs += pktrunner_dep.o

$(obj)/pktrunner_dep.o:
	cp $(obj)/pktrunner.o $@
	@echo "cmd_$@ := cp $< $@" > $(dir $@).$(notdir $@).cmd

applinks:

