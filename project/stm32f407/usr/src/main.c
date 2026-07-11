/**
 * Copyright (c) 2015 - present LibDriver All rights reserved
 * 
 * The MIT License (MIT)
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE. 
 *
 * @file      main.c
 * @brief     main source file
 * @version   1.0.0
 * @author    Shifeng Li
 * @date      2026-07-23
 *
 * <h3>history</h3>
 * <table>
 * <tr><th>Date        <th>Version  <th>Author      <th>Description
 * <tr><td>2026/07/23  <td>1.0      <td>Shifeng Li  <td>first upload
 * </table>
 */

#include "driver_pcf8551a_basic.h"
#include "driver_pcf8551a_write_test.h"
#include "driver_pcf8551a_register_test.h"
#include "shell.h"
#include "clock.h"
#include "delay.h"
#include "uart.h"
#include "getopt.h"
#include <stdlib.h>
#include <math.h>

/**
 * @brief global var definition
 */
uint8_t g_buf[256];                        /**< uart buffer */
volatile uint16_t g_len;                   /**< uart buffer length */

/**
 * @brief     pcf8551a full function
 * @param[in] argc arg numbers
 * @param[in] **argv arg address
 * @return    status code
 *            - 0 success
 *            - 1 run failed
 *            - 5 param is invalid
 * @note      none
 */
uint8_t pcf8551a(uint8_t argc, char **argv)
{
    int c;
    int longindex = 0;
    const char short_options[] = "hipe:t:";
    const struct option long_options[] =
    {
        {"help", no_argument, NULL, 'h'},
        {"information", no_argument, NULL, 'i'},
        {"port", no_argument, NULL, 'p'},
        {"example", required_argument, NULL, 'e'},
        {"test", required_argument, NULL, 't'},
        {"addr", required_argument, NULL, 1},
        {"blink", required_argument, NULL, 2},
        {"num", required_argument, NULL, 3},
        {"times", required_argument, NULL, 4},
        {NULL, 0, NULL, 0},
    };
    char type[33] = "unknown";
    uint32_t times = 3;
    uint8_t addr = 0;
    uint8_t num = 0x00;
    pcf8551a_blink_t blink = PCF8551A_BLINK_OFF;

    /* if no params */
    if (argc == 1)
    {
        /* goto the help */
        goto help;
    }
    
    /* init 0 */
    optind = 0;
    
    /* parse */
    do
    {
        /* parse the args */
        c = getopt_long(argc, argv, short_options, long_options, &longindex);
        
        /* judge the result */
        switch (c)
        {
            /* help */
            case 'h' :
            {
                /* set the type */
                memset(type, 0, sizeof(char) * 33);
                snprintf(type, 32, "h");
                
                break;
            }
            
            /* information */
            case 'i' :
            {
                /* set the type */
                memset(type, 0, sizeof(char) * 33);
                snprintf(type, 32, "i");
                
                break;
            }
            
            /* port */
            case 'p' :
            {
                /* set the type */
                memset(type, 0, sizeof(char) * 33);
                snprintf(type, 32, "p");
                
                break;
            }
            
            /* example */
            case 'e' :
            {
                /* set the type */
                memset(type, 0, sizeof(char) * 33);
                snprintf(type, 32, "e_%s", optarg);
                
                break;
            }
            
            /* test */
            case 't' :
            {
                /* set the type */
                memset(type, 0, sizeof(char) * 33);
                snprintf(type, 32, "t_%s", optarg);
                
                break;
            }
            
            /* address */
            case 1 :
            {
                /* address */
                addr = (uint8_t)atol(optarg);
                
                break;
            }
            
            /* blink */
            case 2 :
            {
                if (strcmp("OFF", optarg) == 0)
                {
                    blink = PCF8551A_BLINK_OFF;
                }
                else if (strcmp("0.5HZ", optarg) == 0)
                {
                    blink = PCF8551A_BLINK_0P5_HZ;
                }
                else if (strcmp("1HZ", optarg) == 0)
                {
                    blink = PCF8551A_BLINK_1_HZ;
                }
                else if (strcmp("2HZ", optarg) == 0)
                {
                    blink = PCF8551A_BLINK_2_HZ;
                }
                else
                {
                    return 5;
                }
                
                break;
            }
            
            /* number */
            case 3 :
            {
                char *p;
                uint16_t l;
                uint16_t i;
                uint64_t hex_data;

                /* set the data */
                l = strlen(optarg);

                /* check the header */
                if (l >= 2)
                {
                    if (strncmp(optarg, "0x", 2) == 0)
                    {
                        p = optarg + 2;
                        l -= 2;
                    }
                    else if (strncmp(optarg, "0X", 2) == 0)
                    {
                        p = optarg + 2;
                        l -= 2;
                    }
                    else
                    {
                        p = optarg;
                    }
                }
                else
                {
                    p = optarg;
                }
                
                /* init 0 */
                hex_data = 0;

                /* loop */
                for (i = 0; i < l; i++)
                {
                    if ((p[i] <= '9') && (p[i] >= '0'))
                    {
                        hex_data += (p[i] - '0') * (uint32_t)pow(16, l - i - 1);
                    }
                    else if ((p[i] <= 'F') && (p[i] >= 'A'))
                    {
                        hex_data += ((p[i] - 'A') + 10) * (uint32_t)pow(16, l - i - 1);
                    }
                    else if ((p[i] <= 'f') && (p[i] >= 'a'))
                    {
                        hex_data += ((p[i] - 'a') + 10) * (uint32_t)pow(16, l - i - 1);
                    }
                    else
                    {
                        return 5;
                    }
                }
                
                /* set the data */
                num = hex_data & 0xFF;
                
                break;
            }
            
            /* running times */
            case 4 :
            {
                /* set the times */
                times = (uint32_t)atol(optarg);
                
                break;
            } 
            
            /* the end */
            case -1 :
            {
                break;
            }
            
            /* others */
            default :
            {
                return 5;
            }
        }
    } while (c != -1);

    /* run the function */
    if (strcmp("t_reg", type) == 0)
    {
        /* run reg test */
        if (pcf8551a_register_test() != 0)
        {
            return 1;
        }
        
        return 0;
    }
    else if (strcmp("t_write", type) == 0)
    {
        /* run write test */
        if (pcf8551a_write_test(times) != 0)
        {
            return 1;
        }
        
        return 0;
    }
    else if (strcmp("e_write", type) == 0)
    {
        uint8_t res;
        
        /* basic init */
        res = pcf8551a_basic_init();
        if (res != 0)
        {
            return 1;
        }
        
        /* output */
        pcf8551a_interface_debug_print("pcf8551a: write address 0x%02X, data 0x%02X.\n", addr, num);
        
        /* write seg */
        res = pcf8551a_basic_write_seg(addr, &num, 1);
        if (res != 0)
        {
            return 1;
        }
        
        return 0;
    }
    else if (strcmp("e_blink", type) == 0)
    {
        uint8_t res;
        uint8_t data[20];
        
        /* basic init */
        res = pcf8551a_basic_init();
        if (res != 0)
        {
            return 1;
        }
        
        /* set 0xFF */
        memset(data, 0xFF, sizeof(uint8_t) * 20);
        
        /* write all ram */
        res = pcf8551a_basic_write_all_ram(data);
        if (res != 0)
        {
            return 1;
        }
        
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
        
        return 0;
    }
    else if (strcmp("h", type) == 0)
    {
        help:
        pcf8551a_interface_debug_print("Usage:\n");
        pcf8551a_interface_debug_print("  pcf8551a (-i | --information)\n");
        pcf8551a_interface_debug_print("  pcf8551a (-h | --help)\n");
        pcf8551a_interface_debug_print("  pcf8551a (-p | --port)\n");
        pcf8551a_interface_debug_print("  pcf8551a (-t reg | --test=reg)\n");
        pcf8551a_interface_debug_print("  pcf8551a (-t write | --test=write) [--times=<num>]\n");
        pcf8551a_interface_debug_print("  pcf8551a (-e write | --example=write) [--addr=<address>] [--num=<hex>]\n");
        pcf8551a_interface_debug_print("  pcf8551a (-e blink | --example=blink) [--blink=<OFF | 0.5HZ | 1HZ | 2HZ>]\n");
        pcf8551a_interface_debug_print("\n");
        pcf8551a_interface_debug_print("Options:\n");
        pcf8551a_interface_debug_print("      --addr=<address>                      Set the start address and the range is 0-35.([default: 0])\n");
        pcf8551a_interface_debug_print("      --blink=<OFF | 0.5HZ | 1HZ | 2HZ>     Set the blink frequency.([default: OFF])\n");
        pcf8551a_interface_debug_print("  -e <write | blink>, --example=<write | blink>\n");
        pcf8551a_interface_debug_print("                                            Run the driver example.\n");
        pcf8551a_interface_debug_print("  -h, --help                                Show the help.\n");
        pcf8551a_interface_debug_print("  -i, --information                         Show the chip information.\n");
        pcf8551a_interface_debug_print("  -p, --port                                Display the pin connections of the current board.\n");
        pcf8551a_interface_debug_print("      --num=<hex>                           Set display number.([default: 0x00])\n");
        pcf8551a_interface_debug_print("  -t <reg | write>, --test=<reg | write>    Run the driver test.\n");
        pcf8551a_interface_debug_print("      --times=<num>                         Set the running times.([default: 3])\n");
        
        return 0;
    }
    else if (strcmp("i", type) == 0)
    {
        pcf8551a_info_t info;
        
        /* print pcf8551a info */
        pcf8551a_info(&info);
        pcf8551a_interface_debug_print("pcf8551a: chip is %s.\n", info.chip_name);
        pcf8551a_interface_debug_print("pcf8551a: manufacturer is %s.\n", info.manufacturer_name);
        pcf8551a_interface_debug_print("pcf8551a: interface is %s.\n", info.interface);
        pcf8551a_interface_debug_print("pcf8551a: driver version is %d.%d.\n", info.driver_version / 1000, (info.driver_version % 1000) / 100);
        pcf8551a_interface_debug_print("pcf8551a: min supply voltage is %0.1fV.\n", info.supply_voltage_min_v);
        pcf8551a_interface_debug_print("pcf8551a: max supply voltage is %0.1fV.\n", info.supply_voltage_max_v);
        pcf8551a_interface_debug_print("pcf8551a: max current is %0.2fmA.\n", info.max_current_ma);
        pcf8551a_interface_debug_print("pcf8551a: max temperature is %0.1fC.\n", info.temperature_max);
        pcf8551a_interface_debug_print("pcf8551a: min temperature is %0.1fC.\n", info.temperature_min);
        
        return 0;
    }
    else if (strcmp("p", type) == 0)
    {
        /* print pin connection */
        pcf8551a_interface_debug_print("pcf8551a: SCL connected to GPIOB PIN8.\n");
        pcf8551a_interface_debug_print("pcf8551a: SDA connected to GPIOB PIN9.\n");
        
        return 0;
    }
    else
    {
        return 5;
    }
}

/**
 * @brief main function
 * @note  none
 */
int main(void)
{
    uint8_t res;
    
    /* stm32f407 clock init and hal init */
    clock_init();
    
    /* delay init */
    delay_init();
    
    /* uart init */
    uart_init(115200);
    
    /* shell init && register pcf8551a function */
    shell_init();
    shell_register("pcf8551a", pcf8551a);
    uart_print("pcf8551a: welcome to libdriver pcf8551a.\n");
    
    while (1)
    {
        /* read uart */
        g_len = uart_read(g_buf, 256);
        if (g_len != 0)
        {
            /* run shell */
            res = shell_parse((char *)g_buf, g_len);
            if (res == 0)
            {
                /* run success */
            }
            else if (res == 1)
            {
                uart_print("pcf8551a: run failed.\n");
            }
            else if (res == 2)
            {
                uart_print("pcf8551a: unknown command.\n");
            }
            else if (res == 3)
            {
                uart_print("pcf8551a: length is too long.\n");
            }
            else if (res == 4)
            {
                uart_print("pcf8551a: pretreat failed.\n");
            }
            else if (res == 5)
            {
                uart_print("pcf8551a: param is invalid.\n");
            }
            else
            {
                uart_print("pcf8551a: unknown status code.\n");
            }
            uart_flush();
        }
        delay_ms(100);
    }
}
