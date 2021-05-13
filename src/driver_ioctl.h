/*---------------------------------------------------------------------------*/
/*      PROJECT:       CAT(EFT-POS) for linux                                */
/*      FILE:          driver_ioctl.h                                        */
/*      DESCRIPTION:   CAT(EFT-POS) Driver IOCTL Define Header File          */
/*                                                                           */
/*      AUTHOR:        Zoa Electronics Co., Ltd. (espark@zoaelec.com)        */
/*      VER/DATE:      V1.00 2017/09/29 ~ 2018/02/01                         */
/*                                                                           */
/*---------------------------------------------------------------------------*/

#ifndef _DRIVER_IOCTL_H_
#define _DRIVER_IOCTL_H_

/*---------------------------------------------------------------------------*/
//#define CAT_DRIVER_PATH			""APP_DEV_DIR"/drvCat"
#define CAT_DRIVER_PATH			"/appfile/dev/drvCat"
#define CAT_MAJOR_NUM			245

/*---------------------------------------------------------------------------*/
#define DEFAULT_LCDENV			"CAT_LCDDEV"
#define DEFAULT_TPHENV			"CAT_TPHDEV"
#define DEFAULT_MSRENV			"CAT_MSRDEV"
#if !defined(BOARD_ZE1430)
#define DEFAULT_KEYENV			"CAT_KEYDEV"
#define DEFAULT_PRTENV			"CAT_PRTDEV"
#endif

#define DEFAULT_LCDDEV			"/dev/fb0"
#define DEFAULT_TPHDEV			"/dev/input/event0"
#define DEFAULT_MSRDEV			"/dev/input/event1"
#if !defined(BOARD_ZE1430)
#define DEFAULT_PRTDEV			"/dev/input/event2"
#define DEFAULT_KEYDEV			"/dev/input/event3"
#endif

#if defined(BOARD_ZE5300)
#define LCD_BRIGHTNESS_FILE		"/sys/class/backlight/atmel-pwm-bl/brightness"
#define LCD_BRIGHTNESS_MAX_FILE	"/sys/class/backlight/atmel-pwm-bl/max_brightness"
#else	//6350, 1430 PWM LCD Backlight Control
#define LCD_BRIGHTNESS_FILE		"/sys/class/backlight/pwm-backlight.0/brightness"
#define LCD_BRIGHTNESS_MAX_FILE	"/sys/class/backlight/pwm-backlight.0/max_brightness"
#endif

/*---------------------------------------------------------------------------*/
#define DEFAULT_SERIAL_MODEM	"/dev/ttyS1"	// LTE/PSTN
#if defined(BOARD_ZE5300)
#define DEFAULT_SERIAL_ICC		"/dev/ttyS2"
#else
#define DEFAULT_SERIAL_ICC		"/dev/ttyS6"
#endif

#if !defined(BOARD_ZE1430)
#define DEFAULT_SERIAL_PINPAD	"/dev/ttyS3"
#else
#define DEFAULT_SERIAL_COM1		"/dev/ttyS8"
#define DEFAULT_SERIAL_COM2		"/dev/ttyS3"
#endif

#if defined(BOARD_ZE6350)
#define DEFAULT_SERIAL_SCANNER	"/dev/ttyS9"
#endif

/*---------------------------------------------------------------------------*/
#define DRV_FILE_OPTION			(O_RDWR | O_NONBLOCK)
#define DRV_UART_FILE_OPTION	(O_RDWR | O_NONBLOCK | O_NOCTTY)

/*---------------------------------------------------------------------------*/
#undef  DRV_SYSTEM_MONITOR
#if defined(BOARD_ZE5300)
#define DRV_SYSTEM_MONITOR		1
#endif

/*---------------------------------------------------------------------------*/
#define CTRL_BUZ_VALUE			0x0100

#if !defined(BOARD_ZE1430)
#define CTRL_PRT_VALUE			0x0200
#define CTRL_KEY_VALUE			0x0400
#endif

#define CTRL_MSR_VALUE			0x0300
#define CTRL_GPIO_VALUE			0x0500
#define CTRL_MISC_VALUE			0x0600
#ifdef DRV_SYSTEM_MONITOR
#define CTRL_MON_VALUE			0x0700
#endif

#define CTRL_BUZ_GET_VERSION	CTRL_BUZ_VALUE + 0x00
#define CTRL_BUZ_ON				CTRL_BUZ_VALUE + 0x01
#define CTRL_BUZ_OFF			CTRL_BUZ_VALUE + 0x02
#define CTRL_BUZ_BEEP			CTRL_BUZ_VALUE + 0x03
#define CTRL_BUZ_SET_FREQ		CTRL_BUZ_VALUE + 0x04
#define CTRL_BUZ_GET_INFO		CTRL_BUZ_VALUE + 0x05
#define CTRL_BUZ_GET_STATE		CTRL_BUZ_VALUE + 0x06

#if !defined(BOARD_ZE1430)
#define CTRL_PRT_GET_VERSION	CTRL_PRT_VALUE + 0x00
#define CTRL_PRT_GET_STATUS		CTRL_PRT_VALUE + 0x01
#define CTRL_PRT_FLUSH			CTRL_PRT_VALUE + 0x02
#define CTRL_PRT_LINE_FEED		CTRL_PRT_VALUE + 0x03
#define CTRL_PRT_BUFFER_WRITE	CTRL_PRT_VALUE + 0x04
#define CTRL_PRT_SET_SPEED		CTRL_PRT_VALUE + 0x05
#define CTRL_PRT_SET_DENSITY	CTRL_PRT_VALUE + 0x06
#define CTRL_PRT_SET_SCALE		CTRL_PRT_VALUE + 0x07
#define CTRL_PRT_GET_SCALE		CTRL_PRT_VALUE + 0x08
#define CTRL_PRT_GET_TEMP		CTRL_PRT_VALUE + 0x09
#define CTRL_PRT_GET_WIDTH		CTRL_PRT_VALUE + 0x0A
#define CTRL_PRT_CUT_MODE		CTRL_PRT_VALUE + 0x0B
#endif

#define CTRL_MSR_GET_VERSION	CTRL_MSR_VALUE + 0x00
#define CTRL_MSR_INIT			CTRL_MSR_VALUE + 0x01
#define CTRL_MSR_ENABLE			CTRL_MSR_VALUE + 0x02
#define CTRL_MSR_DISABLE		CTRL_MSR_VALUE + 0x03
#define CTRL_MSR_POLL			CTRL_MSR_VALUE + 0x04
#define CTRL_MSR_READ			CTRL_MSR_VALUE + 0x05

#if !defined(BOARD_ZE1430)
#define CTRL_KEY_GET_VERSION	CTRL_KEY_VALUE + 0x00
#define CTRL_INIT_KEY 			CTRL_KEY_VALUE + 0x01
#define CTRL_GET_KEY 			CTRL_KEY_VALUE + 0x02
#endif

#define CTRL_GPIO_GET_VERSION	CTRL_GPIO_VALUE + 0x00

#define CTRL_ICC_SET_LED1		CTRL_GPIO_VALUE + 0x04
#define CTRL_ICC_SET_LED2		CTRL_GPIO_VALUE + 0x05

#if !defined(BOARD_ZE1430)
#define CTRL_GET_ADAPTER_STAT	CTRL_GPIO_VALUE + 0x01
#define CTRL_GET_CHARGING_STAT	CTRL_GPIO_VALUE + 0x02
#define CTRL_CAT_POWER			CTRL_GPIO_VALUE + 0x03
#define CTRL_CHARGER_POWER		CTRL_GPIO_VALUE + 0x04	//CHG IC PWR Enable / Disable
#define CTRL_ICC_POWER 			CTRL_GPIO_VALUE + 0x05
#define CTRL_ICC_GET_INS		CTRL_GPIO_VALUE + 0x06
#define CTRL_ICC_SEL_SLOT		CTRL_GPIO_VALUE + 0x07
#define CTRL_ICC_GET_MAX_SLOTS	CTRL_GPIO_VALUE + 0x08
#define CTRL_LED_KEY			CTRL_GPIO_VALUE + 0x09
#define CTRL_LED_END			CTRL_GPIO_VALUE + 0x0A
#define CTRL_LED_INPUT			CTRL_GPIO_VALUE + 0x0B
#define CTRL_LTE_POWER			CTRL_GPIO_VALUE + 0x0C	//RF PWR Enable / Disable
#define CTRL_LTE_ONOFF			CTRL_GPIO_VALUE + 0x0D
#define CTRL_LTE_SLEEP			CTRL_GPIO_VALUE + 0x0E	//RF I/F Enable/Disable
#define CTRL_LTE_RESET			CTRL_GPIO_VALUE + 0x0F	//RF RST High Active / Low Normal
#define CTRL_PSTN_POWER			CTRL_GPIO_VALUE + 0x10
#define CTRL_PSTN_RESET			CTRL_GPIO_VALUE + 0x11
#define CTRL_PSTN_GET_STATUS	CTRL_GPIO_VALUE + 0x12
#define CTRL_BAR_POWER			CTRL_GPIO_VALUE + 0x13	//BAR PWR Enable / Disable
#define CTRL_BAR_TRIGGER		CTRL_GPIO_VALUE + 0x14	//BAR TRIG Enable / Disable
#define CTRL_NFC_RESET			CTRL_GPIO_VALUE + 0x15	//NFC RST High Active / Low Normal
#define CTRL_GET_NFC_IRQ		CTRL_GPIO_VALUE + 0x16
#define CTRL_CASHDRAWER_OPEN	CTRL_GPIO_VALUE + 0x17
#define CTRL_CONSOLE_MODE		CTRL_GPIO_VALUE + 0x18
#define CTRL_DEBUG_MODE			CTRL_GPIO_VALUE + 0x19
#define CTRL_USB_SW				CTRL_GPIO_VALUE + 0x22	//Switch USB(High: WIFI / Low: MODEM)
#define CTRL_GET_CHARGING_IC	CTRL_GPIO_VALUE + 0x23	//charging ic status high:charging low:no-charging
#define CTRL_QC_CHG				CTRL_GPIO_VALUE + 0x24
#define CTRL_GET_VBUS			CTRL_GPIO_VALUE + 0x25
#else // BOARD_ZE1430
#define CTRL_ICC_GET_INS		CTRL_GPIO_VALUE + 0x01
#define CTRL_ICC_SEL_SLOT		CTRL_GPIO_VALUE + 0x02
#define CTRL_ICC_GET_MAX_SLOTS	CTRL_GPIO_VALUE + 0x03
#define CTRL_NFC_RESET			CTRL_GPIO_VALUE + 0x10	// NFC RST High Active / Low Normal
#define CTRL_NFC_GET_IRQ		CTRL_GPIO_VALUE + 0x11
#define CTRL_NFC_SET_LED1		CTRL_GPIO_VALUE + 0x12
#define CTRL_NFC_SET_LED2		CTRL_GPIO_VALUE + 0x13
#define CTRL_NFC_SET_LED3		CTRL_GPIO_VALUE + 0x14
#define CTRL_NFC_SET_LED4		CTRL_GPIO_VALUE + 0x15
#define CTRL_ETH_LINK			CTRL_GPIO_VALUE + 0x16
#define CTRL_SET_CPU_ALIVE		CTRL_GPIO_VALUE + 0x20
#define CTRL_GET_HW_VER		CTRL_GPIO_VALUE + 0x21
#endif

#define CTRL_MISC_GET_VERSION	CTRL_MISC_VALUE + 0x00
#define CTRL_GET_BATTERY		CTRL_MISC_VALUE + 0x01
#define CTRL_GET_VERSION		CTRL_MISC_VALUE + 0x02
#define CTRL_GET_OPTIONS		CTRL_MISC_VALUE + 0x03

#ifdef DRV_SYSTEM_MONITOR
#define CTRL_MON_GET_VERSION	CTRL_MON_VALUE + 0x00
#define CTRL_MON_SET_SLEEP_TIME	CTRL_MON_VALUE + 0x01
#define CTRL_MON_REBOOT			CTRL_MON_VALUE + 0x02
#define CTRL_MON_RES_1			CTRL_MON_VALUE + 0x03
#define CTRL_MON_RES_2			CTRL_MON_VALUE + 0x04
#endif

/*---------------------------------------------------------------------------*/
extern int driver_get_file_descriptor(void);
extern int driver_printf(const char *format, ...);
extern void driver_dump(const char *title, void *buff, int len);
extern int driver_system_call(const char *format, ...);

#endif

/*---------------------------------------------------------------------------*/
/*      END OF FILE                                                          */
/*---------------------------------------------------------------------------*/

