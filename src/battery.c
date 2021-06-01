#include <stdio.h>
#include <sys/ioctl.h>

#include "payterm/drv/driver.h"
#include "driver_ioctl.h"

extern int misc_adc_read(int ch);

int battery_is_attached(void)
{
	/*
		int ret, value;

		value = misc_adc_read(3);
		ret = (value > 3000) ? 0 : 1;
		return ret;
	*/
	return 1;

}

int battery_is_charging(void)
{
	int ret, value;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;

	ret = ioctl(fd, CTRL_GET_CHARGING_STAT, &value);
	if(ret != 0 || value != 1) return 0;

	return 1;	// Charging...
}

int battery_is_adapter_connected(void)
{
	int ret, value;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;

	ret = ioctl(fd, CTRL_GET_ADAPTER_STAT, &value);
	if(ret != 0 || value != 1) return 0;

	return 1;	// Connected.
}

static int batt_adc_ = 0;

int battery_get_level(void)
{
	int ret, value;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;

	ret = misc_adc_read(0);

	value = (ret < 0) ? 0 : ret;
	value >>= 1;

	//adc 값이 500미만 이면 쓰레기값이라고 보고 에러를 리턴한다.
	if(value < 500)
	{
		//driver_printf("ADC is out of range(%d)\n", value);
		return CAT_DRV_FAILURE;
	}
	batt_adc_ = value;

	if (!value)
		return 0;

	// 배터리 모델별로 데이터를 수집하여 기울기와 절편을 구한다음 소스에
	// slope, intercept 고정값으로 넣는다.
	// battery_stats.py참조
	static const float slope = 0.888771146422;
	static const float intercept = -730.611516007;

	//driver_printf("Battery ADC value(%d)\n",value);

	ret = value * slope + intercept;

	if(ret > 100)
		return 100;
	if(ret < 0)
		return 0;
	return ret;
}

int battery_get_adc(void)
{
	return batt_adc_;
}

