obj-$(CONFIG_BCM_BPM) += bcm_bpm.o

bcm_bpm-objs += bcm_bpm_dep.o

$(obj)/bcm_bpm_dep.o:
	cp $(obj)/bcm_bpm.o $@
	@echo "cmd_$@ := cp $< $@" > $(dir $@).$(notdir $@).cmd

	rm -f core *.ko *.o *.a *.s

