/**
 * @addtogroup grp_serial 시리얼포트
 * UART/USART로 콘솔장치 및 SAM 장치를 열고 파일디스크립터를 리턴한다. 리턴된 파일디스크립터를
 * 사용하여 데이터를 주고받는 일은 사용자코드에서 이루어진다.
 * 리턴된 파일디스크립터는 범용터미널 인터페이스로서 TERMIOS 함수들을 적용할 수 있다.
 * 어플리케이션에서는 파일디스크립터 사용이 끝난 후 반드시 close() 처리를 해야한다.
 * @{
 */
#ifndef SERIAL_H_
#define SERIAL_H_

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief   IC(EMV/SAM) 카드와 통신할 수 있는 UART 채널을 연다.
 * @details 한번 지정된 슬롯 번호는 프로그램 재실행시까지 유지된다.
 * @return  파일 디스크립터
 */
int serial_icc_open(void);

/**
 * @brief   LTE 혹은 PSTN 모뎀 명령 전달을 위한 시리얼 포트를 연다.
 * @return  cfsetspeed(), tcsetattr() 처리된 파일디스크립터
 */
int serial_modem_open(void);

/**
 * @brief   사인패드에 대한 시리얼포트를 연다.
 * @return  cfsetspeed(), tcsetattr() 처리된 파일디스크립터
 */
int serial_signpad_open(void);

/**
 * @brief   바코드 스캐너에 대한 시리얼포트를 연다.
 * @return  cfsetspeed(), tcsetattr() 처리된 파일디스크립터
 */
int serial_scanner_open(void);

/**
 * @brief   임의의 시리얼 포트를 연다.
 * @param	baud  	speed_t 타입의 octal value
 * @param	bits	character size. 일반적으로 8.
 * @param	parity	현재까지 미지원 default none
 * @param	stop	현재까지 미지원 0이 아닌 값을 주면 내부적으로 1비트
 * @return  serial_config() 처리된 파일디스크립터. 실패시 -1.
 */
int serial_open(const char *dev_path, unsigned int/* speed_t */ baud, int bits, int parity, int stop);

/**
 * @brief   시리얼포트의 통신 방식을 설정 한다.
 *
 */
int serial_config(int fd, int baud, int bits, int parity, int stop);

#ifdef __cplusplus
}
#endif
#endif  /* SERIAL_H_ */
/*! @} */
