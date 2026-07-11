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
 * @file      driver_pcf8551a_write_test.c
 * @brief     driver pcf8551a write test source file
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

#include "driver_pcf8551a_write_test.h"
#include <stdlib.h>

static pcf8551a_handle_t gs_handle;        /**< pcf8551a handle */

/**
 * @brief     write test
 * @param[in] times test times
 * @return    status code
 *            - 0 success
 *            - 1 test failed
 * @note      none
 */
uint8_t pcf8551a_write_test(uint32_t times)
{
    uint8_t res;
    uint8_t seg[36];
    uint8_t seg_check[36];
    uint32_t i;
    uint32_t j;
    pcf8551a_info_t info;
    
    /* link interface function */
    DRIVER_PCF8551A_LINK_INIT(&gs_handle, pcf8551a_handle_t);
    DRIVER_PCF8551A_LINK_IIC_INIT(&gs_handle, pcf8551a_interface_iic_init);
    DRIVER_PCF8551A_LINK_IIC_DEINIT(&gs_handle, pcf8551a_interface_iic_deinit);
    DRIVER_PCF8551A_LINK_IIC_READ(&gs_handle, pcf8551a_interface_iic_read);
    DRIVER_PCF8551A_LINK_IIC_WRITE(&gs_handle, pcf8551a_interface_iic_write);
    DRIVER_PCF8551A_LINK_DELAY_MS(&gs_handle, pcf8551a_interface_delay_ms);
    DRIVER_PCF8551A_LINK_DEBUG_PRINT(&gs_handle, pcf8551a_interface_debug_print);
    
    /* get information */
    res = pcf8551a_info(&info);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: get info failed.\n");
       
        return 1;
    }
    else
    {
        /* print chip info */
        pcf8551a_interface_debug_print("pcf8551a: chip is %s.\n", info.chip_name);
        pcf8551a_interface_debug_print("pcf8551a: manufacturer is %s.\n", info.manufacturer_name);
        pcf8551a_interface_debug_print("pcf8551a: interface is %s.\n", info.interface);
        pcf8551a_interface_debug_print("pcf8551a: driver version is %d.%d.\n", info.driver_version / 1000, (info.driver_version % 1000) / 100);
        pcf8551a_interface_debug_print("pcf8551a: min supply voltage is %0.1fV.\n", info.supply_voltage_min_v);
        pcf8551a_interface_debug_print("pcf8551a: max supply voltage is %0.1fV.\n", info.supply_voltage_max_v);
        pcf8551a_interface_debug_print("pcf8551a: max current is %0.2fmA.\n", info.max_current_ma);
        pcf8551a_interface_debug_print("pcf8551a: max temperature is %0.1fC.\n", info.temperature_max);
        pcf8551a_interface_debug_print("pcf8551a: min temperature is %0.1fC.\n", info.temperature_min);
    }
    
    /* start write test */
    pcf8551a_interface_debug_print("pcf8551a: start write test.\n");
    
    /* init the pcf8551a */
    res = pcf8551a_init(&gs_handle);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: init failed.\n");
       
        return 1;
    }
    
    /* enable internal oscillator */
    res = pcf8551a_set_internal_oscillator(&gs_handle, PCF8551A_BOOL_TRUE);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set internal oscillator failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    
    /* disable clock output */
    res = pcf8551a_set_clock_output(&gs_handle, PCF8551A_BOOL_FALSE);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set clock output failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    
    /* set frame freq 128hz */
    res = pcf8551a_set_frame_freq(&gs_handle, PCF8551A_FRAME_FREQ_128HZ);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set frame freq failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    
    /* disable boost */
    res = pcf8551a_set_boost(&gs_handle, PCF8551A_BOOL_FALSE);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set boost failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    
    /* set mux com0 - com3 */
    res = pcf8551a_set_mux(&gs_handle, PCF8551A_MUX_COM0_COM3);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set mux failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    
    /* set 1/3 bias */
    res = pcf8551a_set_bias(&gs_handle, PCF8551A_BIAS_1_DIV_3);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set bias failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    
    /* clear */
    res = pcf8551a_clear(&gs_handle);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: clear failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    
    /* enable display */
    res = pcf8551a_set_display(&gs_handle, PCF8551A_BOOL_TRUE);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set display failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    
    /* blink off */
    res = pcf8551a_set_blink(&gs_handle, PCF8551A_BLINK_OFF);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set blink failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    
    /* line inversion */
    res = pcf8551a_set_inversion(&gs_handle, PCF8551A_INVERSION_LINE);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set inversion failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    
    /* pcf8551a_write_seg/pcf8551a_read_seg test */
    pcf8551a_interface_debug_print("pcf8551a: pcf8551a_write_seg/pcf8551a_read_seg test.\n");
    
    for (i = 0; i < times; i++)
    {
        for (j = 0; j < 36; j++)
        {
            seg[j] = rand() & 0x0F;
        }
        res = pcf8551a_write_seg(&gs_handle, 0x00, seg, 36);
        if (res != 0)
        {
            pcf8551a_interface_debug_print("pcf8551a: write seg failed.\n");
            (void)pcf8551a_deinit(&gs_handle);
            
            return 1;
        }
        res = pcf8551a_read_seg(&gs_handle, 0x00, seg_check, 36);
        if (res != 0)
        {
            pcf8551a_interface_debug_print("pcf8551a: read seg failed.\n");
            (void)pcf8551a_deinit(&gs_handle);
            
            return 1;
        }
        
        for (j = 0; j < 36; j++)
        {
            if (seg[j] != seg_check[j])
            {
                pcf8551a_interface_debug_print("pcf8551a: data check failed.\n");
                (void)pcf8551a_deinit(&gs_handle);
                
                return 1;
            }
        }
    }
    
    /* output */
    pcf8551a_interface_debug_print("pcf8551a: reg test ok.\n");
    
    /* pcf8551a_write_all_ram/pcf8551a_read_all_ram test */
    pcf8551a_interface_debug_print("pcf8551a: pcf8551a_write_all_ram/pcf8551a_read_all_ram test.\n");
    
    for (i = 0; i < times; i++)
    {
        for (j = 0; j < 20; j++)
        {
            seg[j] = rand() & 0xFF;
        }
        
        res = pcf8551a_write_all_ram(&gs_handle, seg);
        if (res != 0)
        {
            pcf8551a_interface_debug_print("pcf8551a: write all ram failed.\n");
            (void)pcf8551a_deinit(&gs_handle);
            
            return 1;
        }
        res = pcf8551a_read_all_ram(&gs_handle, seg_check);
        if (res != 0)
        {
            pcf8551a_interface_debug_print("pcf8551a: read all ram failed.\n");
            (void)pcf8551a_deinit(&gs_handle);
            
            return 1;
        }
        
        for (j = 0; j < 20; j++)
        {
            if (seg[j] != seg_check[j])
            {
                pcf8551a_interface_debug_print("pcf8551a: data check failed.\n");
                (void)pcf8551a_deinit(&gs_handle);
                
                return 1;
            }
        }
    }
    
    /* output */
    pcf8551a_interface_debug_print("pcf8551a: ram test ok.\n");
    
    /* all set to 1 */
    for (j = 0; j < 20; j++)
    {
        seg[j] = 0xFF;
    }
    res = pcf8551a_write_all_ram(&gs_handle, seg);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: write all ram failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    
    /* blink test */
    pcf8551a_interface_debug_print("pcf8551a: blink test.\n");
    
    /* output */
    pcf8551a_interface_debug_print("pcf8551a: 0.5hz.\n");
    
    /* blink 0.5hz */
    res = pcf8551a_set_blink(&gs_handle, PCF8551A_BLINK_0P5_HZ);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set blink failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    
    /* delay 5s */
    pcf8551a_interface_delay_ms(5000);
    
    /* output */
    pcf8551a_interface_debug_print("pcf8551a: 1hz.\n");
    
    /* blink 1hz */
    res = pcf8551a_set_blink(&gs_handle, PCF8551A_BLINK_1_HZ);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set blink failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    
    /* delay 5s */
    pcf8551a_interface_delay_ms(5000);
    
    /* output */
    pcf8551a_interface_debug_print("pcf8551a: 2hz.\n");
    
    /* blink 2hz */
    res = pcf8551a_set_blink(&gs_handle, PCF8551A_BLINK_2_HZ);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set blink failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    
    /* delay 5s */
    pcf8551a_interface_delay_ms(5000);
    
    /* blink off */
    res = pcf8551a_set_blink(&gs_handle, PCF8551A_BLINK_OFF);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set blink failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    
    /* inversion test */
    pcf8551a_interface_debug_print("pcf8551a: inversion test.\n");
    
    /* output */
    pcf8551a_interface_debug_print("pcf8551a: line inversion.\n");
    
    /* line inversion */
    res = pcf8551a_set_inversion(&gs_handle, PCF8551A_INVERSION_LINE);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set inversion failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    
    /* delay 5s */
    pcf8551a_interface_delay_ms(5000);
    
    /* output */
    pcf8551a_interface_debug_print("pcf8551a: frame inversion.\n");
    
    /* frame inversion */
    res = pcf8551a_set_inversion(&gs_handle, PCF8551A_INVERSION_FRAME);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set inversion failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    
    /* delay 5s */
    pcf8551a_interface_delay_ms(5000);
    
    /* finish write test */
    pcf8551a_interface_debug_print("pcf8551a: finish write test.\n");
    (void)pcf8551a_deinit(&gs_handle);
    
    return 0;
}
