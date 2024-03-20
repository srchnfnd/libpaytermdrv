/** @mainpage Payment Terminal Device Driver API
 *
 * @section sec_summary 1. 개요
 * 카드단말기의 하드웨어 기능에는 디스플레이 출력, 키패드 입력, 터치스크린 입력,
 * 신용카드 리더기 입력, 서멀프린터 출력 등이 포함된다.
 * Device Driver API는 커널 드라이버와 통신함으로써 의미
 * 있는 하드웨어 기능을 구현하는 저수준의 API이다.
 *
 * Device Driver API는 키패드 입려과 touch 입력을 읽기 위한 API 함수를
 * 제공하지 않는다. 응용프로그램에서는 /dev/input/event0,
 * /dev/input/event1와 같은 장치파일을 통해서 입력처리를 해야한다.\n
 * 또한 화면에 선그리기, 점찍기, 사각형 그리기 등을 하는 함수를 제공하지 않는다. 응용프로그램에서는
 *  /dev/fb0 프레임버퍼 장치를 통하여 관련 기능을 구현해야 한다.
 *
 * 이 장에서는 각각의 하드웨어 기능요소에 대해 개략적으로 소개한다.
 *
 * @subsection sec_init 1.1. 초기화
 * 드라이버를 사용하기 전에 driver_init()을 호출하여 초기화를 시켜야 한다.
 * @ref grp_driver 참조.
 *
 * @subsection sec_lcd 1.2. LCD 화면
 * LCD 화면을 뒤집거나 밝기 등을 조절한다. @ref grp_lcd 참조.
 *
 * @subsection sec_cardreading 1.3. 카드리딩
 * 신용카드의 정보를 읽는 장치는 MSR(Magnetic Stripe Reader)과 IFD(Interface Device)
 * 두가지 종류가 있다.
 * - MSR은 신용카드의 마그네틱 테입에 있는 정보를 읽어오는 기능을 한다. @ref grp_msr 참조.
 * - IFD는 IC카드의 칩에 접촉하여 정보를 주고 받는 기능을 한다. 보통 응용프로그램에서
 *   IFD 장치와 직접 통신하는 경우는 없고, EMV 커널이 IFD와 정보를 주고 받으며
 *   IC카드 업무 처리의 세부사항을 수행한다. 응용프로그램은 EMV커널에서 제공하는 콜백
 *   인터페이스를 사용하게 된다.
 *
 * @subsection sec_printer 1.4. 서멀프린터
 * 서멀프린트 용지에 흑백 비트맵 정보를 출력한다. @ref grp_printer 참조.
 *
 * @subsection sec_buzzer 1.5. 부저
 * 부저장치를 사용하여 비프음을 낸다. @ref grp_buzzer 참조.
 *
 * @subsection sec_power 1.6. 전원관리
 * 단말기의 전원상태를 제어한다. @ref grp_power 참조.
 *
 * @subsection sec_battery 1.7. 배터리
 * 배터리의 상태정보를 얻어온다. @ref grp_battery 참조.
 *
 * @subsection sec_serial 1.8. 시리얼포트
 * 리눅스 콘솔 및 모뎀 등의 주변장치에 대한 UART/USART 시리얼 포트를 연결한다.
 * @ref grp_serial 참조.
 *
 * @subsection sec_gpio 1.9. GPIO
 * GPIO 통신을 사용하여 주변장치의 동작을 제어하거나 정보를 받아온다. @ref grp_misc 참조.
 *
 * <br><hr><br>
 * @section sec_design_focus 2. 참고사항
 * 여기서는 Device Driver API를 유지관리함에 있어서 고려해야 될 사항들을 살펴본다.
 *
 * @subsection sec_simplicity 2.1.단순명료함
 * Device Driver API는 단순명료해야한다. Driver API 영역에서 처리하는 일은 장치제어
 * 영역만으로 국한되어야 한다.
 * 예컨대, Driver API에서 어플리케이션 레벨의 설정 옵션을 기억한다든지 파일 처리와 연계된 어떤
 * 작업을 한다든지, 화면 출력에 영향을 주는 작업을 Driver API 영역에서 수행해서는 안된다.
 *
 * 낮은 결합도를 유지하여야 한다. 즉, 개개의 함수그룹은 암묵적인 상호 참조를 최소화해야 한다.
 * 또한 특정 어플리케이션 기능을 염두에 둔 코드가 Driver API쪽에 포함되지 않도록 해야 한다.
 *
 * 헤더파일을 깔끔하게 유지해야 한다. 개개의 함수그룹은 자신이 하는 일에 관련된 것만 정의하고
 * 클라이언트 코드에서 참조할 필요가 없는 항목들은 노출시키지 말아야 한다.
 *
 * @subsection sec_nameing 2.2.통일성 있는 네이밍 룰
 *
 * C언어의 네이밍 스타일은  크게 언더바 형식(underscore)과 낙타형(camel case) 두가지로
 * 나뉜다. 언더바 형식은 주로 gnu 프로젝트에서, 낙타형은 windows 쪽에서 많이 쓰인다.
 * 리눅스 쪽에서는 GNU 스타일이 지배적이다. 윈도우 쪽에서는 Win32 SDK의 낙타형이 지배적이다.
 *
 * 펌웨어 분야에서는 양상이 조금 다른데 언더바 형식과 낙타형을 혼용한 90년대 초반의
 * <a href="http://www.literateprogramming.com/ellemtel.pdf">Ellemtel 스타일</a>이나
 * 2000년대 초반의 <a href=" http://caxapa.ru/thumbs/468328/misra-c-2004.pdf">MISRA 스타일</a>이
 * 널리 사용되고 있다.
 * Ellemtel 스타일 명명규칙에서 하나의 특징을 꼽아보면, 장치카테고리 접두어 부분과 메소드 명칭
 * 부분을 '_'로 구분하고 있다는 특징이 있다.
 *
 * 한편, 주목할 것은 최근의 <a href="http://www.atmel.com/images/doc8432.pdf">Atmel 스타일</a>은
 * 기존의 Ellemtel 스타일을 버리고 GNU스타일로 이행했다. 분명하진 않지만, GNU 툴에 기반한
 * Atmel Studio를 내놓으면서 GNU 명명규칙을 따르기로 한 것이 아닌가 추정된다.
 *
 * 비교를 위해 낙타형과 언더바형에 있어서 눈에 띄는 단점 몇가지를 보자면 다음과 같다.
 *
 * @subsubsection sec_camelcase_cons 낙타형의 단점
 *  언제 대문자를 쓸 것이냐에 대하여 통일된 기준을 마련하기 어렵다는 것, 대소문자 선택과 단어
 *  구분에 있어서 지속적으로 자연어와의 간섭이 발생한다는 것 등이 지적되고 있다.\n
 * ~~~~~~~~~~~~~~~
 * tcpIpSocket()
 *
 * TcpIpSocket()
 *
 * TCPIPSocket()
 *
 * TCP_IP_Socket()
 * ~~~~~~~~~~~~~~~
 *
 * @subsubsection sec_underbar_cons 언더바형의 단점
 * "_" 타이핑이 불편하다는 것과 함수명이 횡으로 길어진다라는 것 등이 지적되고 있다. 가독성이
 *  낙타형보다 떨어진다는
 *  <a href="http://www.cs.loyola.edu/~binkley/papers/icpc09-clouds.pdf">연구</a>가
 *  있으나 실험대상자가 낙타형에만 훈련된 대상이라는 점에서 설득력은 떨어진다.\n
 * ~~~~~~~~~~~~~~~
 * tcp_ip_socket()
 * ~~~~~~~~~~~~~~~
 *
 * 중요한 점은, 어느쪽을 사용하든 일관되고 설명적인 이름을 사용하는 것이 중요하다.
 *
 * C++, Java와 같은 프로그래밍 언어에서는 낙타형이 대세인데, C와 C++을 섞어 쓰게 될 경우
 * 구분되는 C 코드 스타일을 구별하여 가져갈 것인지도 고민해봐야 한다.
 * C++ 영역과 구분되는 C스타일을 가져가면 역할분담에 따라 ‘내가 안봐도 되는 소스’로 판단하고
 * 스킵할 수 있다.
 *
 * @subsection sec_descriptive_name 2.2. 설명적인 식별자
 * 식별자에 너무 짧거나 쉽게 유추하기 힘든 약어를 쓰는 것은 지양해야 한다. 요즘에는 vim을 위시한
 * 대부분의 C 에디터가 자동완성을 지원하며 모니터 해상도가 높아졌므로 함수명을 짧게 해서 얻는
 * 이익보다 약간 길어지더라도 설명적인 이름을 부여해서 알아보기 쉽게 하는 것이 바람직하다.
 *
 * 예를 들어,\n
 * batt_is_ac_conn() 보다는 battery_is_ac_adapter_connected()가 낫다.
 *
 * @subsection sec_charset 2.3. 인코딩 방식 독립성
 * - Driver API 내부에서는 특정 문자인코딩(EUC-KR, Shift-JIS, UTF-8 등)을
 *   전제해서는 안된다.
 * - Driver API 내에서 글꼴관련 처리를 하지 않는다.
 * - freetype 등의 처리를 거쳐서 가공된 이미지 데이터를 받아서 처리하는 구조가 되어야 한다.
 *
 * 기타: 소스코드 주석의 인코딩 방식과 언어를 어떻게 가져가야할 지 결정해야 한다. 참고로 소스코드
 * 주석으로부터 API 문서가 생성된다.
 *
 * @subsection sec_backward_compat 2.4.하위호환성
 * 버전이 높은 API 라이브러리로 업그레이드 했을 때 기존 API 라이브러리에 의존하고 있던 프로그램이
 * 수정 없이 정상적으로 동작해야한다.
 *
 * @subsection sec_api_meaning 2.5. API라는 명칭에 대하여
 *
 * API라는 용어는 꽤 광범위하게 사용되고 있어서 그냥 API라고 칭해도 무방하다.
 * 그런데 일반적으로 어플리케이션 프로그래머에게 있어서 API라고
 * 하면 하드웨어 지향적인 저수준의 API가 아닌 응용프로그램 구현을 위해 업무개념 단위로 추상화된
 * API를 의미한다. 이를테면, 저수준의 점찍기 기능을 응용하여 글꼴을 화면에 출력한다고 했을 때,
 * 점찍기 기능은 저수준 API이고 글꼴 출력은 업무개념 단위의 API라고 할 수 있다.
 *
 * 그러면 어떠한 명칭이 적절한가. <a href="http://contiki.sourceforge.net/docs/2.6/a01801.html">Contiki OS</a>는
 * 마이크로컨트롤러에서 펌웨어 구현을 쉽게 하기 위한 MicroC/OS-II와 같은 라이브러리인데
 * 오픈소스로 배포되며 널리 사용되고 있다.
 * Contiki OS에서는 이러한 저수준 API를 "Device Driver API"라고 명명하고 있다.
 * 우리가 Contiki의 명명법을 차용한다면, 주로 ioctl()이나
 * 장치파일 입출력을 직접적으로 상대하는 기존의 API는 Device Driver API로, 그것들을 모아서
 * 업무개념으로 추상화 한 것을 Library API로 명명하면 될 것이다.
 *
 *
 *
 * @subsection sec_async_support 2.6. 이벤트 기반 프로그래밍 지원
 * Driver API는 이벤트 기반 프로그래밍을 지원해야한다. 이벤트 기반 프로그래밍을
 * 지원해야하는 이유는 다음과 같다.
 * - 스레드 사용을 최소화 할 수 있다. 어플리케이션을 단일스레드로 구현하더라도 select()나
 *   poll()을 통해 여러가지 입력에 대해 비동기 처리를 할 수 있다.
 * - 입출력 이벤트 모니터링이 가능해야 Qt와 같은 이벤트 기반 프레임웍과 쉽게 연동할 수 있다.
 * - 이벤트 기반 프로그래밍을 통해 입력에 대한 반응시간을 최소화하면서도 CPU 사용률을 최적화할
 *   수 있다.
 *
 * Driver API는 절차식 프로그래밍 패러다임도 지원해야 한다. 기존 단말기 프로그램들은
 * 여전히 주변장치에 대한 입출력 대기를 위하여 바쁜대기(Busy Wait)방식의 폴링 방식을 사용하는데
 * 이들에 대한 하위호환성을 제공해야 한다. 절차식 패러다임을 지원하려면 데이터가 없을 경우
 * 호출스레드를 대기시키지 않으면서 즉시 리턴하는 방식의 함수들을 제공해야한다.
 *
 */

/**
 * @addtogroup grp_driver 초기화
 *  드라이버를 사용할 수 있도록 초기화를 시킨다. 현재 단말에 탑재된 드라이버의 버전 정보를 가져온다.
 *  @{
 */
#include "battery.h"
#include "buzzer.h"
#include "lcd.h"
#include "misc.h"
#include "msr.h"
#include "power.h"
#include "printer.h"
#include "scanner.h"
#include "serial.h"
#include "nfc.h"

#ifndef INIT_H_
#define INIT_H_
#ifdef __cplusplus
extern "C" {
#endif

#define CAT_DRV_SUCCESS		0
#define CAT_DRV_FAILURE		-1
#define CAT_DRV_NOTSUPPORT	-2


/**
 * @brief   드라이버 API를 초기화한다. 드라이버 API를 사용하기 전에 반드시 호출해야 한다.
 * @details 이미 초기화가 된 경우 -1을 리턴한다. 하나의 프로세스에서 한번만 초기화가 가능하다.
 *
 * @return  성공시 0, 실패시 -1
 */

int driver_init(void);

typedef enum
{
	INVALID_MODEL = -1,
	ZE6350 = 0,
	// ZE7240 = 1, 안씀
	CLT2300 = 2 // CLT2300 == ZE7280
} ZecModel;
/**
 * @brief	드라이버 버전 정보를 가져온다.
 * @param	zec_modl	모델 구분
 * @param	pcb_ver		PCB 버전
 * @param	drv_ver		드라이버 버전
 * @return	성공시 0, 실패시 -1
 */
int driver_get_version(ZecModel *zec_model, int *pcb_ver, int *drv_ver);

int driver_get_pcb_version(void);

#ifndef MIN
#define MIN(a, b) (((a)<(b)) ? (a) : (b))
#endif

#ifdef __cplusplus
}
#endif
#endif  /* INIT_H_ */
/*! @} */
