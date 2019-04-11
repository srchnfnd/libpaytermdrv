/**
 * @addtogroup grp_lcd LCD 화면
 * LCD 스크린과 관련된 드라이버 명령 처리
 *
 * @{
 */
#ifndef LCD_H_
#define LCD_H_
#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief   화면 전체를 180도 돌린다.
 * @param   flip 0이면 정상화면으로, 1이면 뒤집힌 상태로
 * @return  성공시 0, 실패시 -1, 미지원 -2
 */
int lcd_flip(int flip);

/**
 * @brief   화면 전체가 180도 돌려진 상태인지를 감지한다.
 * @return  0이면 뒤집힌 상태 아님, 1이면 뒤집힌 상태, 미지원 -2
 */
int lcd_is_flipped(void);

/**
 * @brief   LCD화면의 밝기를 조절한다.
 * @details 선명도(contrast) 조절은 따로 없음.
 * @param   brightness 밝기 0~100
 * @return  성공시 0, 실패시 -1, 미지원 -2
 */
int lcd_set_brightness(int brightness);

/**
 * @brief   LCD의 백라이트를 켜거나 끈다.
 * @param   onoff 1이면 켬, 0이면 끔. 끄게되면 화면이 아예 꺼짐.
 * @return  성공시 0, 실패시 -1, 미지원 -2
 */
int lcd_backlight_onoff(int onoff);

#ifdef __cplusplus
}
#endif

#endif  /* LCD_H_ */
/*! @} */
