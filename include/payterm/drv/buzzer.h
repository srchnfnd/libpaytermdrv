/**
 * @addtogroup grp_buzzer 부저
 *  PWM 부저장치를 제어하여 원하는 높낮이의 소리를 내도록 한다.
 *  @{
 */
#ifndef BUZZER_H_
#define BUZZER_H_

#ifdef __cplusplus
extern "C" {
#endif

// ST-0503 모델 기준 설정값 범위
#define BUZ_FREQ_MIN			900
#define BUZ_FREQ_DEFAULT		1500
#define BUZ_FREQ_MAX			6000

#define BUZ_DUTY_MIN			0
#define BUZ_DUTY_DEFAULT		50
#define BUZ_DUTY_MAX			1000

#define BUZ_TIME_DEFAULT		50

/**
 * @brief   매개변수에 지정된 옵션값에 따라 부저 소리를 발생시킨다.
 * @param   frequency   높이
 * @param   duty_cycle  크기
 * @param   time        길이
 */
void buzzer_sound(int frequency, int duty_cycle, int time);

/**
 * @brief	부저를 총체적으로 끄거나 켠다. enable을 0으로 주면 buzzder_sound()를 호출해도
 * 			부저가 울리지 않는다. 다시 1로 주면 작동.
 * @param enable   0: 끔, 0이 아닌 값: 켬
 */
void buzzer_enable(int enable);

#ifdef __cplusplus
}
#endif
#endif  /* BUZZER_H_ */
/*! @} */
