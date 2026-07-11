### 1. Chip

#### 1.1 Chip Info

Chip Name: STM32F407ZGT6.

Extern Oscillator: 8MHz.

UART Pin: TX/RX PA9/PA10.

IIC Pin: SCL/SDA PB8/PB9.

### 2. Development and Debugging

#### 2.1 Integrated Development Environment

LibDriver provides both Keil and IAR integrated development environment projects.

MDK is the Keil ARM project and your Keil version must be 5 or higher.Keil ARM project needs STMicroelectronics STM32F4 Series Device Family Pack and you can download from https://www.keil.com/dd2/stmicroelectronics/stm32f407zgtx.

EW is the IAR ARM project and your IAR version must be 9 or higher.

#### 2.2 Serial Port Parameter

Baud Rate: 115200.

Data Bits : 8.

Stop Bits: 1.

Parity: None.

Flow Control: None.

#### 2.3 Serial Port Assistant

We use '\n' to wrap lines.If your serial port assistant displays exceptions (e.g. the displayed content does not divide lines), please modify the configuration of your serial port assistant or replace one that supports '\n' parsing.

### 3. PCF8551A

#### 3.1 Command Instruction

1. Show pcf8551a chip and driver information.

   ```shell
   pcf8551a (-i | --information)
   ```

2. Show pcf8551a help.

   ```shell
   pcf8551a (-h | --help)
   ```

3. Show pcf8551a pin connections of the current board.

   ```shell
   pcf8551a (-p | --port)
   ```

4. Run pcf8551a register test.

   ```shell
   pcf8551a (-t reg | --test=reg)
   ```

5. Run pcf8551a write test, num means test times.

   ```shell
   pcf8551a (-t write | --test=write) [--times=<num>]
   ```

6. Run pcf8551a write function, address means  data address, hex means the number in hex format.

   ```shell
   pcf8551a (-e write | --example=write) [--addr=<address>] [--num=<hex>]
   ```

7. Run pcf8551a blink function.

   ```shell
   pcf8551a (-e blink | --example=blink) [--blink=<OFF | 0.5HZ | 1HZ | 2HZ>] 
   ```
#### 3.2 Command Example

```shell
pcf8551a -i

pcf8551a: chip is NXP PCF8551A.
pcf8551a: manufacturer is NXP.
pcf8551a: interface is IIC.
pcf8551a: driver version is 1.0.
pcf8551a: min supply voltage is 1.8V.
pcf8551a: max supply voltage is 5.5V.
pcf8551a: max current is 50.00mA.
pcf8551a: max temperature is 85.0C.
pcf8551a: min temperature is -40.0C.
```

```shell
pcf8551a -p

pcf8551a: SCL connected to GPIOB PIN8.
pcf8551a: SDA connected to GPIOB PIN9.
```

```shell
pcf8551a -t reg

pcf8551a: chip is NXP PCF8551A.
pcf8551a: manufacturer is NXP.
pcf8551a: interface is IIC.
pcf8551a: driver version is 1.0.
pcf8551a: min supply voltage is 1.8V.
pcf8551a: max supply voltage is 5.5V.
pcf8551a: max current is 50.00mA.
pcf8551a: max temperature is 85.0C.
pcf8551a: min temperature is -40.0C.
pcf8551a: start register test.
pcf8551a: pcf8551a_set_internal_oscillator/pcf8551a_get_internal_oscillator test.
pcf8551a: disable internal oscillator.
pcf8551a: check internal oscillator ok.
pcf8551a: enable internal oscillator.
pcf8551a: check internal oscillator ok.
pcf8551a: pcf8551a_set_clock_output/pcf8551a_get_clock_output test.
pcf8551a: enable clock output.
pcf8551a: check clock output ok.
pcf8551a: disable clock output.
pcf8551a: check clock output ok.
pcf8551a: pcf8551a_set_frame_freq/pcf8551a_get_frame_freq test.
pcf8551a: set frame freq 32hz.
pcf8551a: check frame freq ok.
pcf8551a: set frame freq 64hz.
pcf8551a: check frame freq ok.
pcf8551a: set frame freq 96hz.
pcf8551a: check frame freq ok.
pcf8551a: set frame freq 128hz.
pcf8551a: check frame freq ok.
pcf8551a: pcf8551a_set_boost/pcf8551a_get_boost test.
pcf8551a: enable boost.
pcf8551a: check boost ok.
pcf8551a: disable boost.
pcf8551a: check boost ok.
pcf8551a: pcf8551a_set_mux/pcf8551a_get_mux test.
pcf8551a: set mux com0 - com3.
pcf8551a: check mux ok.
pcf8551a: set mux com0 - com2.
pcf8551a: check mux ok.
pcf8551a: set mux com0 - com1.
pcf8551a: check mux ok.
pcf8551a: set mux com0.
pcf8551a: check mux ok.
pcf8551a: pcf8551a_set_bias/pcf8551a_get_bias test.
pcf8551a: set 1/2 bias.
pcf8551a: check bias ok.
pcf8551a: set 1/3 bias.
pcf8551a: check bias ok.
pcf8551a: pcf8551a_set_display/pcf8551a_get_display test.
pcf8551a: enable display.
pcf8551a: check display ok.
pcf8551a: disable display.
pcf8551a: check display ok.
pcf8551a: pcf8551a_set_blink/pcf8551a_get_blink test.
pcf8551a: set blink 2hz.
pcf8551a: check blink ok.
pcf8551a: set blink 1hz.
pcf8551a: check blink ok.
pcf8551a: set blink 0.5hz.
pcf8551a: check blink ok.
pcf8551a: set blink off.
pcf8551a: check blink ok.
pcf8551a: pcf8551a_set_inversion/pcf8551a_get_inversion test.
pcf8551a: set line inversion.
pcf8551a: check inversion ok.
pcf8551a: set frame inversion.
pcf8551a: check inversion ok.
pcf8551a: pcf8551a_software_reset test.
pcf8551a: software reset.
pcf8551a: check software reset ok.
pcf8551a: finish register test.
```

```shell
pcf8551a -t write --times=3

pcf8551a: chip is NXP PCF8551A.
pcf8551a: manufacturer is NXP.
pcf8551a: interface is IIC.
pcf8551a: driver version is 1.0.
pcf8551a: min supply voltage is 1.8V.
pcf8551a: max supply voltage is 5.5V.
pcf8551a: max current is 50.00mA.
pcf8551a: max temperature is 85.0C.
pcf8551a: min temperature is -40.0C.
pcf8551a: start write test.
pcf8551a: pcf8551a_write_seg/pcf8551a_read_seg test.
pcf8551a: reg test ok.
pcf8551a: pcf8551a_write_all_ram/pcf8551a_read_all_ram test.
pcf8551a: ram test ok.
pcf8551a: blink test.
pcf8551a: 0.5hz.
pcf8551a: 1hz.
pcf8551a: 2hz.
pcf8551a: inversion test.
pcf8551a: line inversion.
pcf8551a: frame inversion.
pcf8551a: finish write test.
```

```shell
pcf8551a -e write --addr=0 --num=0xFF

pcf8551a: write address 0x00, data 0xFF.
```

```shell
pcf8551a -e blink --blink=1HZ

pcf8551a: blink 1Hz.
```

```shell
pcf8551a -h

Usage:
  pcf8551a (-i | --information)
  pcf8551a (-h | --help)
  pcf8551a (-p | --port)
  pcf8551a (-t reg | --test=reg)
  pcf8551a (-t write | --test=write) [--times=<num>]
  pcf8551a (-e write | --example=write) [--addr=<address>] [--num=<hex>]
  pcf8551a (-e blink | --example=blink) [--blink=<OFF | 0.5HZ | 1HZ | 2HZ>]

Options:
      --addr=<address>                      Set the start address and the range is 0-35.([default: 0])
      --blink=<OFF | 0.5HZ | 1HZ | 2HZ>     Set the blink frequency.([default: OFF])
  -e <write | blink>, --example=<write | blink>
                                            Run the driver example.
  -h, --help                                Show the help.
  -i, --information                         Show the chip information.
  -p, --port                                Display the pin connections of the current board.
      --num=<hex>                           Set display number.([default: 0x00])
  -t <reg | write>, --test=<reg | write>    Run the driver test.
      --times=<num>                         Set the running times.([default: 3])
```

