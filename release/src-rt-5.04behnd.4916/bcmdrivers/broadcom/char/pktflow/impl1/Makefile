obj-$(CONFIG_BCM_PKTFLOW) += pktflow.o

pktflow-objs += pktflow_dep.o

$(obj)/pktflow_dep.o:
	cp $(obj)/pktflow.o $@
	@echo "cmd_$@ := cp $< $@" > $(dir $@).$(notdir $@).cmd

applinks:

