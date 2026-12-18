#ifndef __SOC_H__
#define __SOC_H__

#include "timer.h"
#include "prescaler.h"
#include "interrupt.h"
#include "gpio.h"
#include "uart.h"
#include "pwm.h"
#include "hub.h"
#include "mac.h"
#include "i2c.h"
#include "wd.h"
#include "audiodac.h"
#include "cga.h"
#include "usb.h"
#include "usb10.h"

#define TIMER_PRESCALER	((Prescaler_Reg*)0xF0020000)
#define TIMER_INTERRUPT	((InterruptCtrl_Reg*)0xF0020010)
#define TIMER0		((Timer_Reg*)0xF0020000)
#define TIMER1		((Timer_Reg*)0xF0021000)
#define UART0		((Uart_Reg*)(0xF0010000))
#define UART1		((Uart_Reg*)(0xF0011000))
#define PWM		((Pwm_Reg*)0xF0030000)
#define HUB		((Hub_Reg*)(0xF0050000))
#define PLIC		((PLIC_Reg*)(0xF0060000))
#define MAC		((MAC_Reg*)(0xF0070000))
#define I2C0		((I2C_Reg*)(0xF0090000))
#define WD		((WD_Reg*)(0xF00A0000))
#define MTIME		(*(volatile uint64_t*)(0xF00B0000))
#define AUDIODAC0	((AUDIODAC_Reg*)(0xF00C0000))
#define SPI0		((SPI_Reg*)(0xF00C1000))
#define SPI1		((SPI_Reg*)(0xF00C3000))
//#define USB		((USB_Reg*)(0xF00D0000)) // Legacy USB written in Verilog
#define USB0		((USB10_Reg*)(0xF00D0000))
#define USB1		((USB10_Reg*)(0xF00D1000))

//#define	SYSTEM_CLOCK_HZ	58333000
//#define	SYSTEM_CLOCK_HZ	50000000
//#define	SYSTEM_CLOCK_HZ	59380000
//#define	SYSTEM_CLOCK_HZ	65000000
//#define	SYSTEM_CLOCK_HZ	62000000
#define	SYSTEM_CLOCK_HZ	60000000
#define	MONITOR_ADDRESS	0xa00e0000	// Address of the Monitor entry point

static struct {
	unsigned int addr;
	unsigned int size;
} ram_regions[] = {
	{ .addr = 0x80000000, .size = 72 * 1024 },
	{ .addr = 0x90000000, .size = 512 * 1024 }
};

static int check_ram_regions(unsigned int addr, unsigned int size) {
	for(int i = 0; i < sizeof(ram_regions) / sizeof(ram_regions[0]); i++) {
		if(addr >= ram_regions[i].addr &&
		  (addr + size) <= (ram_regions[i].addr + ram_regions[i].size))
			return 0;
	}
	return -1;
}

static inline uint64_t get_mtime(void) {
	return MTIME;
}


#endif /* __SOC_H__ */
