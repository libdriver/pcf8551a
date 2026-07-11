[English](/README.md) | [ 简体中文](/README_zh-Hans.md) | [繁體中文](/README_zh-Hant.md) | [日本語](/README_ja.md) | [Deutsch](/README_de.md) | [한국어](/README_ko.md)

<div align=center>
<img src="/doc/image/logo.svg" width="400" height="150"/>
</div>

## LibDriver PCF8551A

[![MISRA](https://img.shields.io/badge/misra-compliant-brightgreen.svg)](/misra/README.md) [![API](https://img.shields.io/badge/api-reference-blue.svg)](https://www.libdriver.com/docs/pcf8551a/index.html) [![License](https://img.shields.io/badge/license-MIT-brightgreen.svg)](/LICENSE)

PCF8551 is an ultra low-power LCD segment driver with 4 backplane- and 36 segmentdriver outputs, with either an I2C- (PCF8551A) .It comprises an internal oscillator, bias generation, instruction decoding, and display controller.

LibDriver PCF8551A is a full-featured driver for PCF8551A, launched by LibDriver. It provides LCD display and additional features. LibDriver is MISRA compliant.

### Table of Contents

  - [Instruction](#Instruction)
  - [Install](#Install)
  - [Usage](#Usage)
    - [example basic](#example-basic)
  - [Document](#Document)
  - [Contributing](#Contributing)
  - [License](#License)
  - [Contact Us](#Contact-Us)

### Instruction

/src includes LibDriver PCF8551A source files.

/interface includes LibDriver PCF8551A IIC platform independent template.

/test includes LibDriver PCF8551A driver test code and this code can test the chip necessary function simply.

/example includes LibDriver PCF8551A sample code.

/doc includes LibDriver PCF8551A offline document.

/datasheet includes PCF8551A datasheet.

/project includes the common Linux and MCU development board sample code. All projects use the shell script to debug the driver and the detail instruction can be found in each project's README.md.

/misra includes the LibDriver MISRA code scanning results.

### Install

Reference /interface IIC platform independent template and finish your platform IIC driver.

Add the /src directory, the interface driver for your platform, and your own drivers to your project, if you want to use the default example drivers, add the /example directory to your project.

### Usage

You can refer to the examples in the /example directory to complete your own driver. If you want to use the default programming examples, here's how to use them.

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

### Document

Online documents: [https://www.libdriver.com/docs/pcf8551a/index.html](https://www.libdriver.com/docs/pcf8551a/index.html).

Offline documents: /doc/html/index.html.

### Contributing

Please refer to CONTRIBUTING.md.

### License

Copyright (c) 2015 - present LibDriver All rights reserved



The MIT License (MIT) 



Permission is hereby granted, free of charge, to any person obtaining a copy

of this software and associated documentation files (the "Software"), to deal

in the Software without restriction, including without limitation the rights

to use, copy, modify, merge, publish, distribute, sublicense, and/or sell

copies of the Software, and to permit persons to whom the Software is

furnished to do so, subject to the following conditions: 



The above copyright notice and this permission notice shall be included in all

copies or substantial portions of the Software. 



THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR

IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,

FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE

AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER

LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,

OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE

SOFTWARE. 

### Contact Us

Please send an e-mail to lishifenging@outlook.com.