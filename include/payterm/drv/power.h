/**
 * @addtogroup grp_power 전원관리
 * 단말기의 전원을 끄거나 전원절약모드를 실행하는 등의 전원관리 기능을 수행한다.
 * @{
 */
#ifndef POWER_H_
#define POWER_H_

#ifdef __cplusplus
extern "C" {
#endif

#define DEV_ID_LTE		0
#define DEV_ID_CDMA		1
#define DEV_ID_GSM		2
#define DEV_ID_PSTN		3
#define DEV_ID_ICC		4

/**
 * @brief	시스템의 전원을 끈다.
 * @return  성공이면 0, 실패면 -1, 미지원 -2
 */
int power_off(void);

/**
 * @brief	시스템의 전원을 껐다 켠다.
 * @return  성공이면 0, 실패면 -1, 미지원 -2
 */
int power_reset(void);

/**
 * @brief	전원 절약 모드로 들어간다.
 * @return  성공이면 0, 실패면 -1, 미지원 -2
 */
void power_suspend(void);

typedef void (*PowerSuspendCallback)(int enter_leave);
void power_suspend_callback_set(PowerSuspendCallback cb);
void power_suspend_callback_unset(PowerSuspendCallback cb);

/**
 * @brief   특정 주변장치에 대한 전원 공급을 차단하거나 복구시킨다.
 * @details dev_id로 지정된 주변장치에 대하여 내부적으로 GPIO를 통해 전원을 켜거나 끈다.
 *          특정 주변장치에 대한 파워 온/오프 요구가 너무 짧은 시간 내에 들어올 경우 이 함수는
 *          일정시간 호출스레드를 대기시킬 수 있다.
 *
 * @param   dev_id      조작 대상 장치 식별 번호 DEV_ID_LTE, DEV_ID_PSTN,
 *                      DEV_ID_CDMA, DEV_ID_ICC
 * @param   onoff       1이면 켬, 0이면 끔
 * @return  성공시 0, 실패시 -1, 미지원 -2
 */
int power_onoff_device(int dev_id, int onoff);

/**
 * @brief	리셋기능을 지원하는 주변장치에 대하여 리셋을 수행
 * @detail	현재로서는 PCB Version 4에서부터 도입된 AK9564에 대한 리셋만 지원
 * @return  성공시 0, 실패시 -1, 미지원 -2
 */
int power_reset_device(int dev_id);

#ifdef __cplusplus
}
#endif

#endif  /* POWER_H_ */
/*! @} */
