# SPDX-License-Identifier: GPL-2.0
# Build hypervisor objects for module
obj-$(CONFIG_ARM_SMMU_V3_PKVM_PV) += arm_smmu_v3_kvm_pv.o
ccflags-$(CONFIG_ARM_SMMU_V3_PKVM_PV) += -Iarch/arm64/kvm/
arm_smmu_v3_kvm_pv-objs-y += arm-smmu-v3-kvm-pv.o arm-smmu-v3-common.o
arm_smmu_v3_kvm_pv-objs := $(arm_smmu_v3_kvm_pv-objs-y)

# Build hypervisor objects for module
ifeq ($(CONFIG_ARM_SMMU_V3_PKVM_PV),m)
$(obj)/pkvm/pv/kvm_nvhe.o: FORCE
	$(Q)$(MAKE) $(build)=$(obj)/pkvm/pv $(obj)/pkvm/pv/kvm_nvhe.o

arm_smmu_v3_kvm_pv-objs += pkvm/pv/kvm_nvhe.o
endif

