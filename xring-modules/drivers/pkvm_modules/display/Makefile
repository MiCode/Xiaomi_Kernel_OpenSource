obj-$(CONFIG_XRING_PKVM_DISPLAY) += xring_pkvm_display.o
xring_pkvm_display-objs := display.o

ifeq ($(CONFIG_XRING_PKVM_DISPLAY),m)
$(obj)/hyp/kvm_nvhe.o: FORCE
	$(Q)$(MAKE) $(build)=$(obj)/hyp $(obj)/hyp/kvm_nvhe.o

clean-files := hyp/hyp.lds hyp/hyp-reloc.S

xring_pkvm_display-objs += hyp/kvm_nvhe.o
endif
