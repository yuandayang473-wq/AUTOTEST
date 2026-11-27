obj-m += nt_cv_test.o

KBUILD_EXTRA_SYMBOLS += $(PWD)/../yd_ntb/Module.symvers

#KDIR=/home/users/qianqianli_sd/workspace/sudo-kernel

NTB_DIR=$(PWD)/../yd_ntb
NT_CV_DIR=$(PWD)

all:
	$(MAKE) ARCH=arm64 CROSS_COMPILE=aarch64-none-linux-gnu- -C $(KDIR) M=$(NTB_DIR) modules
	$(MAKE) ARCH=arm64 CROSS_COMPILE=aarch64-none-linux-gnu- -C $(KDIR) M=$(NT_CV_DIR) modules

ntb:
	$(MAKE) ARCH=arm64 CROSS_COMPILE=aarch64-none-linux-gnu- -C $(KDIR) M=$(NTB_DIR) modules

nt_cv:
	$(MAKE) ARCH=arm64 CROSS_COMPILE=aarch64-none-linux-gnu- -C $(KDIR) M=$(NT_CV_DIR) modules

clean:
	$(MAKE) ARCH=arm64 CROSS_COMPILE=aarch64-none-linux-gnu- -C $(KDIR) M=$(NTB_DIR) clean
	$(MAKE) ARCH=arm64 CROSS_COMPILE=aarch64-none-linux-gnu- -C $(KDIR) M=$(NT_CV_DIR) clean

.PHONY: all clean