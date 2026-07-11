[English](/README.md) | [ 简体中文](/README_zh-Hans.md) | [繁體中文](/README_zh-Hant.md) | [日本語](/README_ja.md) | [Deutsch](/README_de.md) | [한국어](/README_ko.md)

<div align=center>
<img src="/doc/image/logo.svg" width="400" height="150"/>
</div>

## LibDriver PCF8551A

[![MISRA](https://img.shields.io/badge/misra-compliant-brightgreen.svg)](/misra/README.md) [![API](https://img.shields.io/badge/api-reference-blue.svg)](https://www.libdriver.com/docs/pcf8551a/index.html) [![License](https://img.shields.io/badge/license-MIT-brightgreen.svg)](/LICENSE)

PCF8551是一款超低功耗LCD段驅動器，具有4個背板驅動輸出和36個段驅動輸出，可選帶I2C介面（PCF8551A）。它包含一個內部振盪器、偏壓生成器、指令解碼器和顯示控制器。

LibDriver PCF8551A是LibDriver推出的PCF8551A的全功能驅動，該驅動提供液晶屏顯示等功能並且它符合MISRA標準。

### 目錄

  - [說明](#說明)
  - [安裝](#安裝)
  - [使用](#使用)
    - [example basic](#example-basic)
  - [文檔](#文檔)
  - [貢獻](#貢獻)
  - [版權](#版權)
  - [聯繫我們](#聯繫我們)

### 說明

/src目錄包含了LibDriver PCF8551A的源文件。

/interface目錄包含了LibDriver PCF8551A與平台無關的IIC總線模板。

/test目錄包含了LibDriver PCF8551A驅動測試程序，該程序可以簡單的測試芯片必要功能。

/example目錄包含了LibDriver PCF8551A編程範例。

/doc目錄包含了LibDriver PCF8551A離線文檔。

/datasheet目錄包含了PCF8551A數據手冊。

/project目錄包含了常用Linux與單片機開發板的工程樣例。所有工程均採用shell腳本作為調試方法，詳細內容可參考每個工程裡面的README.md。

/misra目錄包含了LibDriver MISRA程式碼掃描結果。

### 安裝

參考/interface目錄下與平台無關的IIC總線模板，完成指定平台的IIC總線驅動。

將/src目錄，您使用平臺的介面驅動和您開發的驅動加入工程，如果您想要使用默認的範例驅動，可以將/example目錄加入您的工程。

### 使用

您可以參考/example目錄下的程式設計範例完成適合您的驅動，如果您想要使用默認的程式設計範例，以下是它們的使用方法。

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

### 文檔

在線文檔: [https://www.libdriver.com/docs/pcf8551a/index.html](https://www.libdriver.com/docs/pcf8551a/index.html)。

離線文檔: /doc/html/index.html。

### 貢獻

請參攷CONTRIBUTING.md。

### 版權

版權 (c) 2015 - 現在 LibDriver 版權所有

MIT 許可證（MIT）

特此免費授予任何獲得本軟件副本和相關文檔文件（下稱“軟件”）的人不受限制地處置該軟件的權利，包括不受限制地使用、複製、修改、合併、發布、分發、轉授許可和/或出售該軟件副本，以及再授權被配發了本軟件的人如上的權利，須在下列條件下：

上述版權聲明和本許可聲明應包含在該軟件的所有副本或實質成分中。

本軟件是“如此”提供的，沒有任何形式的明示或暗示的保證，包括但不限於對適銷性、特定用途的適用性和不侵權的保證。在任何情況下，作者或版權持有人都不對任何索賠、損害或其他責任負責，無論這些追責來自合同、侵權或其它行為中，還是產生於、源於或有關於本軟件以及本軟件的使用或其它處置。

### 聯繫我們

請聯繫lishifenging@outlook.com。