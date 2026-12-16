obj-$(CONFIG_BCM_OTP) := otp.o 

otp-objs += otp_dep.o

$(obj)/otp_dep.o:
	cp $(obj)/otp.o $@
	@echo "cmd_$@ := cp $< $@" > $(dir $@).$(notdir $@).cmd

applinks:

