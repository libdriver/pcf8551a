[English](/README.md) | [ 简体中文](/README_zh-Hans.md) | [繁體中文](/README_zh-Hant.md) | [日本語](/README_ja.md) | [Deutsch](/README_de.md) | [한국어](/README_ko.md)

<div align=center>
<img src="/doc/image/logo.svg" width="400" height="150"/>
</div>

## LibDriver PCF8551A

[![MISRA](https://img.shields.io/badge/misra-compliant-brightgreen.svg)](/misra/README.md) [![API](https://img.shields.io/badge/api-reference-blue.svg)](https://www.libdriver.com/docs/pcf8551a/index.html) [![License](https://img.shields.io/badge/license-MIT-brightgreen.svg)](/LICENSE)

PCF8551은 4개의 백플레인 구동 출력과 36개의 세그먼트 구동 출력을 갖춘 초저전력 LCD 세그먼트 드라이버이며, 옵션으로 I2C 인터페이스(PCF8551A)를 제공합니다. 이 제품에는 내부 발진기, 바이어스 발생기, 명령어 디코더 및 디스플레이 컨트롤러가 포함되어 있습니다.

LibDriver PCF8551A는 LibDriver에서 출시한 PCF8551A용 완벽한 기능을 갖춘 드라이버입니다. LCD 디스플레이 및 추가 기능을 제공하며, MISRA 규정을 준수합니다.

### 콘텐츠

  - [설명](#설명)
  - [설치](#설치)
  - [사용](#사용)
    - [example basic](#example-basic)
  - [문서](#문서)
  - [기고](#기고)
  - [저작권](#저작권)
  - [문의하기](#문의하기)

### 설명

/src 디렉토리에는 LibDriver PCF8551A의 소스 파일이 포함되어 있습니다.

/interface 디렉토리에는 LibDriver PCF8551A용 플랫폼 독립적인 IIC버스 템플릿이 포함되어 있습니다.

/test 디렉토리에는 LibDriver PCF8551A드라이버 테스트 프로그램이 포함되어 있어 칩의 필요한 기능을 간단히 테스트할 수 있습니다.

/example 디렉토리에는 LibDriver PCF8551A프로그래밍 예제가 포함되어 있습니다.

/doc 디렉토리에는 LibDriver PCF8551A오프라인 문서가 포함되어 있습니다.

/datasheet 디렉토리에는 PCF8551A데이터시트가 있습니다.

/project 디렉토리에는 일반적으로 사용되는 Linux 및 마이크로컨트롤러 개발 보드의 프로젝트 샘플이 포함되어 있습니다. 모든 프로젝트는 디버깅 방법으로 셸 스크립트를 사용하며, 자세한 내용은 각 프로젝트의 README.md를 참조하십시오.

/misra 에는 LibDriver misra 코드 검색 결과가 포함됩니다.

### 설치

/interface 디렉토리에서 플랫폼 독립적인 IIC버스 템플릿을 참조하여 지정된 플랫폼에 대한 IIC버스 드라이버를 완성하십시오.

/src 디렉터리, 플랫폼용 인터페이스 드라이버 및 자체 드라이버를 프로젝트에 추가합니다. 기본 예제 드라이버를 사용하려면 /example 디렉터리를 프로젝트에 추가합니다.

### 사용

/example 디렉터리의 예제를 참조하여 자신만의 드라이버를 완성할 수 있습니다. 기본 프로그래밍 예제를 사용하려는 경우 사용 방법은 다음과 같습니다.

#### example basic

```C
#include "driver_pcf8551a_basic.h"

uint8_t res;
uint8_t addr = 0;
uint8_t num = 0x00;
pcf8551a_blink_t blink = PCF8551A_BLINK_OFF;
uint8_t data[20];

/* basic init */
res = pcf8551a_basic_init();
if (res != 0)
{
    return 1;
}

...
    
/* output */
pcf8551a_interface_debug_print("pcf8551a: write address 0x%02X, data 0x%02X.\n", addr, num);

/* write seg */
res = pcf8551a_basic_write_seg(addr, &num, 1);
if (res != 0)
{
    return 1;
}

...
    
/* set 0xFF */
memset(data, 0xFF, sizeof(uint8_t) * 20);

/* write all ram */
res = pcf8551a_basic_write_all_ram(data);
if (res != 0)
{
    return 1;
}

...
    
if (blink == PCF8551A_BLINK_OFF)
{
    pcf8551a_interface_debug_print("pcf8551a: blink off.\n");
}
else if (blink == PCF8551A_BLINK_0P5_HZ)
{
    pcf8551a_interface_debug_print("pcf8551a: blink 0.5Hz.\n");
}
else if (blink == PCF8551A_BLINK_1_HZ)
{
    pcf8551a_interface_debug_print("pcf8551a: blink 1Hz.\n");
}
else
{
    pcf8551a_interface_debug_print("pcf8551a: blink 2Hz.\n");
}

/* set blink */
res = pcf8551a_basic_set_blink(blink);
if (res != 0)
{
    return 1;
}

...
    
(void)pcf8551a_basic_init();

return 0;
```

### 문서

온라인 문서: [https://www.libdriver.com/docs/pcf8551a/index.html](https://www.libdriver.com/docs/pcf8551a/index.html).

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