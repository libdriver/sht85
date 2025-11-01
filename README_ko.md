[English](/README.md) | [ 简体中文](/README_zh-Hans.md) | [繁體中文](/README_zh-Hant.md) | [日本語](/README_ja.md) | [Deutsch](/README_de.md) | [한국어](/README_ko.md)

<div align=center>
<img src="/doc/image/logo.svg" width="400" height="150"/>
</div>

## LibDriver SHT85

[![MISRA](https://img.shields.io/badge/misra-compliant-brightgreen.svg)](/misra/README.md) [![API](https://img.shields.io/badge/api-reference-blue.svg)](https://www.libdriver.com/docs/sht85/index.html) [![License](https://img.shields.io/badge/license-MIT-brightgreen.svg)](/LICENSE)

SHT85는 Sensirion의 동급 최고 습도 센서로, 핀 타입 커넥터를 사용하여 쉽게 통합하고 교체할 수 있습니다. 이 제품은 Sensirion의 견고한 습도 및 온도 플랫폼의 핵심인 고정밀도와 장기 안정성을 갖춘 SHT3x 센서를 기반으로 합니다. 고유한 패키지 설계를 통해 주변 환경과의 열 결합을 최적화하고 메인보드의 잠재적 열원으로부터 분리할 수 있습니다. SHT85는 IP67 등급의 PTFE 멤브레인을 사용하여 센서 개구부를 액체 및 먼지로부터 보호하면서도 RH 신호의 응답 시간에 영향을 미치지 않습니다. 따라서 가혹한 환경 조건(예: 분무수 및 높은 먼지 노출)에서도 센서를 사용할 수 있습니다. Sensirion은 습도 센서에 패키지 내 필터 멤브레인을 적용하기 위한 여러 특허에 대한 독점 라이선스를 보유하고 있습니다. 제품 수준에서 최종 정확도 테스트를 통해 최상의 성능을 보장하므로 SHT85는 가장 까다로운 애플리케이션에도 최고의 선택입니다.

LibDriver SHT85은 LibDriver에서 출시한 SHT85의 전체 기능 드라이버입니다. 온습도 연속 모드 판독 및 온습도 단일 모드 판독 기능을 제공합니다. LibDriver는 MISRA를 준수합니다.

### 콘텐츠

  - [설명](#설명)
  - [설치](#설치)
  - [사용](#사용)
    - [example basic](#example-basic)
    - [example shot](#example-shot)
  - [문서](#문서)
  - [기고](#기고)
  - [저작권](#저작권)
  - [문의하기](#문의하기)

### 설명

/src 디렉토리에는 LibDriver SHT85의 소스 파일이 포함되어 있습니다.

/interface 디렉토리에는 LibDriver SHT85용 플랫폼 독립적인 IIC버스 템플릿이 포함되어 있습니다.

/test 디렉토리에는 LibDriver SHT85드라이버 테스트 프로그램이 포함되어 있어 칩의 필요한 기능을 간단히 테스트할 수 있습니다.

/example 디렉토리에는 LibDriver SHT85프로그래밍 예제가 포함되어 있습니다.

/doc 디렉토리에는 LibDriver SHT85오프라인 문서가 포함되어 있습니다.

/datasheet 디렉토리에는 SHT85데이터시트가 있습니다.

/project 디렉토리에는 일반적으로 사용되는 Linux 및 마이크로컨트롤러 개발 보드의 프로젝트 샘플이 포함되어 있습니다. 모든 프로젝트는 디버깅 방법으로 셸 스크립트를 사용하며, 자세한 내용은 각 프로젝트의 README.md를 참조하십시오.

/misra 에는 LibDriver misra 코드 검색 결과가 포함됩니다.

### 설치

/interface 디렉토리에서 플랫폼 독립적인IIC 버스 템플릿을 참조하여 지정된 플랫폼에 대한 IIC버스 드라이버를 완성하십시오.

/src 디렉터리, 플랫폼용 인터페이스 드라이버 및 자체 드라이버를 프로젝트에 추가합니다. 기본 예제 드라이버를 사용하려면 /example 디렉터리를 프로젝트에 추가합니다.

### 사용

/example 디렉터리의 예제를 참조하여 자신만의 드라이버를 완성할 수 있습니다. 기본 프로그래밍 예제를 사용하려는 경우 사용 방법은 다음과 같습니다.

#### example basic

```C
#include "driver_sht85_basic.h"

uint8_t res;
uint32_t i;
float temperature;
float humidity;
uint8_t sn[4];

/* basic init */
res = sht85_basic_init();
if (res != 0)
{
    return 1;
}

...
    
/* loop */
for (i = 0; i < 3; i++)
{
    /* delay 1000ms */
    sht85_interface_delay_ms(1000);

    /* read data */
    res = sht85_basic_read((float *)&temperature, (float *)&humidity);
    if (res != 0)
    {
        (void)sht85_basic_deinit();

        return 1;
    }

    /* output */
    sht85_interface_debug_print("sht85: %d/%d.\n", (uint32_t)(i + 1), (uint32_t)3);
    sht85_interface_debug_print("sht85: temperature is %0.2fC.\n", temperature);
    sht85_interface_debug_print("sht85: humidity is %0.2f%%.\n", humidity);
    
    ...
}

...

/* get serial number */
res = sht85_basic_get_serial_number(sn);
if (res != 0)
{
    sht85_basic_deinit();

    return 1;
}
sht85_interface_debug_print("sht85: serial number is 0x%02X 0x%02X 0x%02X 0x%02X.\n", sn[0], sn[1], sn[2], sn[3]);

...
    
/* basic deinit */
(void)sht85_basic_deinit();

return 0;
```

#### example shot

```C
#include "driver_sht85_shot.h"

uint8_t res;
uint32_t i;
float temperature;
float humidity;

/* shot init */
res = sht85_shot_init();
if (res != 0)
{
    return 1;
}

...
    
/* loop */
for (i = 0; i < 3; i++)
{
    /* delay 1000ms */
    sht85_interface_delay_ms(1000);

    /* read data */
    res = sht85_shot_read((float *)&temperature, (float *)&humidity);
    if (res != 0)
    {
        (void)sht85_shot_deinit();

        return 1;
    }

    /* output */
    sht85_interface_debug_print("sht85: %d/%d.\n", (uint32_t)(i + 1), (uint32_t)3);
    sht85_interface_debug_print("sht85: temperature is %0.2fC.\n", temperature);
    sht85_interface_debug_print("sht85: humidity is %0.2f%%.\n", humidity);
    
    ...
}

...
    
/* shot deinit */
(void)sht85_shot_deinit();

return 0;
```

### 문서

온라인 문서: [https://www.libdriver.com/docs/sht85/index.html](https://www.libdriver.com/docs/sht85/index.html).

오프라인 문서: /doc/html/index.html.

### 기고

CONTRIBUTING.md 를 참조하십시오.

### 저작권

저작권 (c) 2015 - 지금 LibDriver 판권 소유

MIT 라이선스(MIT)

이 소프트웨어 및 관련 문서 파일("소프트웨어")의 사본을 얻은 모든 사람은 이에 따라 무제한 사용, 복제, 수정, 통합, 출판, 배포, 2차 라이선스를 포함하여 소프트웨어를 처분할 수 있는 권리가 부여됩니다. 소프트웨어의 사본에 대한 라이선스 및/또는 판매, 그리고 소프트웨어가 위와 같이 배포된 사람의 권리에 대한 2차 라이선스는 다음 조건에 따릅니다.

위의 저작권 표시 및 이 허가 표시는 이 소프트웨어의 모든 사본 또는 내용에 포함됩니다.

이 소프트웨어는 상품성, 특정 목적에의 적합성 및 비침해에 대한 보증을 포함하되 이에 국한되지 않는 어떠한 종류의 명시적 또는 묵시적 보증 없이 "있는 그대로" 제공됩니다. 어떤 경우에도 저자 또는 저작권 소유자는 계약, 불법 행위 또는 기타 방식에 관계없이 소프트웨어 및 기타 소프트웨어 사용으로 인해 발생하거나 이와 관련하여 발생하는 청구, 손해 또는 기타 책임에 대해 책임을 지지 않습니다.

### 문의하기

연락주세요lishifenging@outlook.com.