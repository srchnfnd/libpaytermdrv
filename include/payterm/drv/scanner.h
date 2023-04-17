/**
 * @addtogroup grp_scanner 바코드 스캐너
 * 바코드 스캐너의 전원을 켜고 끄거나, 스캔을 시작한다.
 * @{
 */
#ifndef SCANNER_H_
#define SCANNER_H_

#ifdef __cplusplus
extern "C" {
#endif
/**
 * @brief   바코드 스캐너 트리거를 on 시킨다.
 * @return  성공시 0, 실패시 -1, 미지원 -2
 */
int scanner_trig_on();

/**
 * @brief   바코드 스캐너 트리거를 off 시킨다.
 * @return  성공시 0, 실패시 -1, 미지원 -2
 */
int scanner_trig_off();

int scanner_power_on();

int scanner_power_off();

#ifdef __cplusplus
}
#endif

#endif  /* QRSCANNER_H_ */
/*! @} */
