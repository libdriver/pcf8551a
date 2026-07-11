[English](/README.md) | [ 简体中文](/README_zh-Hans.md) | [繁體中文](/README_zh-Hant.md) | [日本語](/README_ja.md) | [Deutsch](/README_de.md) | [한국어](/README_ko.md)

<div align=center>
<img src="/doc/image/logo.svg" width="400" height="150"/>
</div>

## LibDriver PCF8551A

[![MISRA](https://img.shields.io/badge/misra-compliant-brightgreen.svg)](/misra/README.md) [![API](https://img.shields.io/badge/api-reference-blue.svg)](https://www.libdriver.com/docs/pcf8551a/index.html) [![License](https://img.shields.io/badge/license-MIT-brightgreen.svg)](/LICENSE) 

Der PCF8551 ist ein LCD-Segmenttreiber mit extrem niedrigem Stromverbrauch, vier Backplane-Ansteuerausgängen und 36 Segment-Ansteuerausgängen sowie einer optionalen I²C-Schnittstelle (PCF8551A). Er enthält einen internen Oszillator, einen Bias-Generator, einen Befehlsdecoder und einen Display-Controller.

LibDriver PCF8551A ist ein umfassender Treiber für den PCF8551A, entwickelt von LibDriver. Er bietet LCD-Display-Unterstützung und weitere Funktionen. LibDriver ist MISRA-konform.

### Inhaltsverzeichnis

  - [Anweisung](#Anweisung)
  - [Installieren](#Installieren)
  - [Nutzung](#Nutzung)
    - [example basic](#example-basic)
  - [Dokument](#Dokument)
  - [Beitrag](#Beitrag)
  - [Lizenz](#Lizenz)
  - [Kontaktieren Sie uns](#Kontaktieren-Sie-uns)

### Anweisung

/src enthält LibDriver PCF8551A-Quelldateien.

/interface enthält die plattformunabhängige Vorlage LibDriver PCF8551A IIC.

/test enthält den Testcode des LibDriver PCF8551A-Treibers und dieser Code kann die erforderliche Funktion des Chips einfach testen.

/example enthält LibDriver PCF8551A-Beispielcode.

/doc enthält das LibDriver PCF8551A-Offlinedokument.

/Datenblatt enthält PCF8551A-Datenblatt.

/project enthält den allgemeinen Beispielcode für Linux- und MCU-Entwicklungsboards. Alle Projekte verwenden das Shell-Skript, um den Treiber zu debuggen, und die detaillierten Anweisungen finden Sie in der README.md jedes Projekts.

/misra enthält die Ergebnisse des LibDriver MISRA Code Scans.

### Installieren

Verweisen Sie auf eine plattformunabhängige IIC-Schnittstellenvorlage und stellen Sie Ihren Plattform-IIC-Treiber fertig.

Fügen Sie das Verzeichnis /src, den Schnittstellentreiber für Ihre Plattform und Ihre eigenen Treiber zu Ihrem Projekt hinzu. Wenn Sie die Standardbeispieltreiber verwenden möchten, fügen Sie das Verzeichnis /example zu Ihrem Projekt hinzu.

### Nutzung

Sie können auf die Beispiele im Verzeichnis /example zurückgreifen, um Ihren eigenen Treiber zu vervollständigen. Wenn Sie die Standardprogrammierbeispiele verwenden möchten, erfahren Sie hier, wie Sie diese verwenden.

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

### Dokument

Online-Dokumente: [https://www.libdriver.com/docs/pcf8551a/index.html](https://www.libdriver.com/docs/pcf8551a/index.html).

Offline-Dokumente: /doc/html/index.html.

### Beitrag

Bitte beachten Sie CONTRIBUTING.md.

### Lizenz

Urheberrechte © (c) 2015 - Gegenwart LibDriver Alle Rechte vorbehalten



Die MIT-Lizenz (MIT)



Hiermit wird jeder Person kostenlos die Erlaubnis erteilt, eine Kopie zu erhalten

dieser Software und zugehörigen Dokumentationsdateien (die „Software“) zu behandeln

in der Software ohne Einschränkung, einschließlich, aber nicht beschränkt auf die Rechte

zu verwenden, zu kopieren, zu modifizieren, zusammenzuführen, zu veröffentlichen, zu verteilen, unterzulizenzieren und/oder zu verkaufen

Kopien der Software und Personen, denen die Software gehört, zu gestatten

dazu eingerichtet werden, unter folgenden Bedingungen:



Der obige Urheberrechtshinweis und dieser Genehmigungshinweis müssen in allen enthalten sein

Kopien oder wesentliche Teile der Software.



DIE SOFTWARE WIRD "WIE BESEHEN" BEREITGESTELLT, OHNE JEGLICHE GEWÄHRLEISTUNG, AUSDRÜCKLICH ODER

STILLSCHWEIGEND, EINSCHLIESSLICH, ABER NICHT BESCHRÄNKT AUF DIE GEWÄHRLEISTUNG DER MARKTGÄNGIGKEIT,

EIGNUNG FÜR EINEN BESTIMMTEN ZWECK UND NICHTVERLETZUNG VON RECHTEN DRITTER. IN KEINEM FALL DARF DAS

AUTOREN ODER URHEBERRECHTSINHABER HAFTEN FÜR JEGLICHE ANSPRÜCHE, SCHÄDEN ODER ANDERE

HAFTUNG, OB AUS VERTRAG, DELIKT ODER ANDERWEITIG, ENTSTEHEND AUS,

AUS ODER IM ZUSAMMENHANG MIT DER SOFTWARE ODER DER VERWENDUNG ODER ANDEREN HANDLUNGEN MIT DER

SOFTWARE.

### Kontaktieren Sie uns

Bitte senden Sie eine E-Mail an lishifenging@outlook.com.