TARGET = sudo_test
obj-m := $(TARGET).o
DIR :=  $(shell uname -r)
$(TARGET)-objs =  test_case.o 
			
KERNEL := /lib/modules/$(DIR)/build
KBUILD_EXTRA_SYMBOLS += $(PWD)/../yd_ntb/Module.symvers
PWD :=$(shell pwd)
modules :
	$(MAKE) -C $(KERNEL) M=$(PWD) modules
.PHONEY:clean
clean :  
	rm -f *.o *.ko  