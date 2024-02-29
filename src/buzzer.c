#include <unistd.h>
#include <sys/ioctl.h>
#include <stdio.h>

#include "payterm/drv/driver.h"
#ifdef BOARD_CLT2300
#include "driver_ioctl_clt2300.h"
#else
#include "driver_ioctl.h"
#endif


static unsigned int buzzer_enable_ = 1;

typedef struct _BuzzerControl {
	unsigned int time;
	unsigned int frequency;
	unsigned int duty_cycle;
} BuzzerControl;

void buzzer_sound(int frequency, int duty_cycle, int time)
{
	if(!buzzer_enable_)
		return;
#ifdef BOARD_CLT2300
	(void)frequency;
	(void)duty_cycle;
	(void)time;
	fprintf(stderr, "%s: not supported by hardware!\n", __func__);
#else
	BuzzerControl control;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return;

	control.time = time;
	control.frequency = frequency;
	control.duty_cycle = duty_cycle;
	ioctl(fd, CTRL_BUZ_SET_FREQ, &control);
#endif
}

void buzzer_enable(int enable)
{
	buzzer_enable_ = enable;
}
