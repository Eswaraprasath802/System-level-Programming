obj-m += mychardev.o
obj-m += timer_irq_sim.o
obj-m += main.o

KDIR := /lib/modules/$(shell uname -r)/build
PWD  := $(shell pwd)

all:
	$(MAKE) -C $(KDIR) M=$(PWD) modules

irq:
	$(MAKE) -C $(KDIR) M=$(PWD) timer_irq_sim.ko

module:
	$(MAKE) -C $(KDIR) M=$(PWD) main.ko

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean