#include <unistd.h>
#include <sys/ioctl.h>

#include "payterm/drv/driver.h"
#include "driver_ioctl.h"

static unsigned int buzzer_enable_ = 1;

typedef struct _BuzzerControl {
	unsigned int time;
	unsigned int frequency;
	unsigned int duty_cycle;
} BuzzerControl;

void buzzer_sound(int frequency, int duty_cycle, int time)
{
	BuzzerControl control;

	if(!buzzer_enable_)
		return;

	int fd = driver_get_file_descriptor();

	if(fd < 0) return;

	control.time = time;
	control.frequency = frequency;
	control.duty_cycle = duty_cycle;
	ioctl(fd, CTRL_BUZ_SET_FREQ, &control);
}

void buzzer_beeper(int count)
{
	while(count--)
	{
		buzzer_sound(900, 50, 50);
		usleep(50000);
	}
}

void buzzer_success(void)
{
	buzzer_sound(900, 50, 50);
	usleep(50000);
	buzzer_sound(1000, 50, 50);
	usleep(50000);
	buzzer_sound(1200, 50, 50);
}

void buzzer_fail(void)
{
	buzzer_sound(400, 50, 50);
	usleep(50000);
	buzzer_sound(300, 50, 50);
}

void buzzer_enable(int enable)
{
	buzzer_enable_ = enable;
}
