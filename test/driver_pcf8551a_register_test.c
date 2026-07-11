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
 * @file      driver_pcf8551a_register_test.c
 * @brief     driver pcf8551a register test source file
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

#include "driver_pcf8551a_register_test.h"
#include <stdlib.h>

static pcf8551a_handle_t gs_handle;        /**< pcf8551a handle */

/**
 * @brief  register test
 * @return status code
 *         - 0 success
 *         - 1 test failed
 * @note   none
 */
uint8_t pcf8551a_register_test(void)
{
    uint8_t res;
    pcf8551a_info_t info;
    pcf8551a_bool_t enable;
    pcf8551a_frame_freq_t freq;
    pcf8551a_mux_t mux;
    pcf8551a_bias_t bias;
    pcf8551a_blink_t blink;
    pcf8551a_inversion_t inversion;
    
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
    
    /* start register test */
    pcf8551a_interface_debug_print("pcf8551a: start register test.\n");
    
    /* init the pcf8551a */
    res = pcf8551a_init(&gs_handle);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: init failed.\n");
       
        return 1;
    }
    
    /* pcf8551a_set_internal_oscillator/pcf8551a_get_internal_oscillator test */
    pcf8551a_interface_debug_print("pcf8551a: pcf8551a_set_internal_oscillator/pcf8551a_get_internal_oscillator test.\n");
    
    /* disable internal oscillator */
    res = pcf8551a_set_internal_oscillator(&gs_handle, PCF8551A_BOOL_FALSE);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set internal oscillator failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: disable internal oscillator.\n");
    res = pcf8551a_get_internal_oscillator(&gs_handle, &enable);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: get internal oscillator failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: check internal oscillator %s.\n", (enable == PCF8551A_BOOL_FALSE) ? "ok" : "error");
    
    /* enable internal oscillator */
    res = pcf8551a_set_internal_oscillator(&gs_handle, PCF8551A_BOOL_TRUE);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set internal oscillator failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: enable internal oscillator.\n");
    res = pcf8551a_get_internal_oscillator(&gs_handle, &enable);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: get internal oscillator failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: check internal oscillator %s.\n", (enable == PCF8551A_BOOL_TRUE) ? "ok" : "error");
    
    /* pcf8551a_set_clock_output/pcf8551a_get_clock_output test */
    pcf8551a_interface_debug_print("pcf8551a: pcf8551a_set_clock_output/pcf8551a_get_clock_output test.\n");
    
    /* enable clock output */
    res = pcf8551a_set_clock_output(&gs_handle, PCF8551A_BOOL_TRUE);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set clock output failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: enable clock output.\n");
    res = pcf8551a_get_clock_output(&gs_handle, &enable);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: get clock output failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: check clock output %s.\n", (enable == PCF8551A_BOOL_TRUE) ? "ok" : "error");
    
    /* disable clock output */
    res = pcf8551a_set_clock_output(&gs_handle, PCF8551A_BOOL_FALSE);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set clock output failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: disable clock output.\n");
    res = pcf8551a_get_clock_output(&gs_handle, &enable);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: get clock output failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: check clock output %s.\n", (enable == PCF8551A_BOOL_FALSE) ? "ok" : "error");
    
    /* pcf8551a_set_frame_freq/pcf8551a_get_frame_freq test */
    pcf8551a_interface_debug_print("pcf8551a: pcf8551a_set_frame_freq/pcf8551a_get_frame_freq test.\n");
    
    /* set frame freq 32hz */
    res = pcf8551a_set_frame_freq(&gs_handle, PCF8551A_FRAME_FREQ_32HZ);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set frame freq failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: set frame freq 32hz.\n");
    res = pcf8551a_get_frame_freq(&gs_handle, &freq);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: get frame freq failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: check frame freq %s.\n", (freq == PCF8551A_FRAME_FREQ_32HZ) ? "ok" : "error");
    
    /* set frame freq 64hz */
    res = pcf8551a_set_frame_freq(&gs_handle, PCF8551A_FRAME_FREQ_64HZ);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set frame freq failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: set frame freq 64hz.\n");
    res = pcf8551a_get_frame_freq(&gs_handle, &freq);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: get frame freq failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: check frame freq %s.\n", (freq == PCF8551A_FRAME_FREQ_64HZ) ? "ok" : "error");
    
    /* set frame freq 96hz */
    res = pcf8551a_set_frame_freq(&gs_handle, PCF8551A_FRAME_FREQ_96HZ);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set frame freq failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: set frame freq 96hz.\n");
    res = pcf8551a_get_frame_freq(&gs_handle, &freq);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: get frame freq failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: check frame freq %s.\n", (freq == PCF8551A_FRAME_FREQ_96HZ) ? "ok" : "error");
    
    /* set frame freq 128hz */
    res = pcf8551a_set_frame_freq(&gs_handle, PCF8551A_FRAME_FREQ_128HZ);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set frame freq failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: set frame freq 128hz.\n");
    res = pcf8551a_get_frame_freq(&gs_handle, &freq);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: get frame freq failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: check frame freq %s.\n", (freq == PCF8551A_FRAME_FREQ_128HZ) ? "ok" : "error");
    
    /* pcf8551a_set_boost/pcf8551a_get_boost test */
    pcf8551a_interface_debug_print("pcf8551a: pcf8551a_set_boost/pcf8551a_get_boost test.\n");
    
    /* enable boost */
    res = pcf8551a_set_boost(&gs_handle, PCF8551A_BOOL_TRUE);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set boost failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: enable boost.\n");
    res = pcf8551a_get_boost(&gs_handle, &enable);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: get boost failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: check boost %s.\n", (enable == PCF8551A_BOOL_TRUE) ? "ok" : "error");
    
    /* disable boost */
    res = pcf8551a_set_boost(&gs_handle, PCF8551A_BOOL_FALSE);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set boost failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: disable boost.\n");
    res = pcf8551a_get_boost(&gs_handle, &enable);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: get boost failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: check boost %s.\n", (enable == PCF8551A_BOOL_FALSE) ? "ok" : "error");
    
    /* pcf8551a_set_mux/pcf8551a_get_mux test */
    pcf8551a_interface_debug_print("pcf8551a: pcf8551a_set_mux/pcf8551a_get_mux test.\n");
    
    /* set mux com0 - com3 */
    res = pcf8551a_set_mux(&gs_handle, PCF8551A_MUX_COM0_COM3);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set mux failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: set mux com0 - com3.\n");
    res = pcf8551a_get_mux(&gs_handle, &mux);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: get mux failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: check mux %s.\n", (mux == PCF8551A_MUX_COM0_COM3) ? "ok" : "error");
    
    /* set mux com0 - com2 */
    res = pcf8551a_set_mux(&gs_handle, PCF8551A_MUX_COM0_COM2);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set mux failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: set mux com0 - com2.\n");
    res = pcf8551a_get_mux(&gs_handle, &mux);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: get mux failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: check mux %s.\n", (mux == PCF8551A_MUX_COM0_COM2) ? "ok" : "error");
    
    /* set mux com0 - com1 */
    res = pcf8551a_set_mux(&gs_handle, PCF8551A_MUX_COM0_COM1);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set mux failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: set mux com0 - com1.\n");
    res = pcf8551a_get_mux(&gs_handle, &mux);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: get mux failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: check mux %s.\n", (mux == PCF8551A_MUX_COM0_COM1) ? "ok" : "error");
    
    /* set mux com0 */
    res = pcf8551a_set_mux(&gs_handle, PCF8551A_MUX_COM0);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set mux failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: set mux com0.\n");
    res = pcf8551a_get_mux(&gs_handle, &mux);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: get mux failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: check mux %s.\n", (mux == PCF8551A_MUX_COM0) ? "ok" : "error");
    
    /* pcf8551a_set_bias/pcf8551a_get_bias test */
    pcf8551a_interface_debug_print("pcf8551a: pcf8551a_set_bias/pcf8551a_get_bias test.\n");
    
    /* set 1/2 bias */
    res = pcf8551a_set_bias(&gs_handle, PCF8551A_BIAS_1_DIV_2);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set bias failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: set 1/2 bias.\n");
    res = pcf8551a_get_bias(&gs_handle, &bias);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: get bias failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: check bias %s.\n", (bias == PCF8551A_BIAS_1_DIV_2) ? "ok" : "error");
    
    /* set 1/3 bias */
    res = pcf8551a_set_bias(&gs_handle, PCF8551A_BIAS_1_DIV_3);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set bias failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: set 1/3 bias.\n");
    res = pcf8551a_get_bias(&gs_handle, &bias);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: get bias failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: check bias %s.\n", (bias == PCF8551A_BIAS_1_DIV_3) ? "ok" : "error");
    
    /* pcf8551a_set_display/pcf8551a_get_display test */
    pcf8551a_interface_debug_print("pcf8551a: pcf8551a_set_display/pcf8551a_get_display test.\n");
    
    /* enable display */
    res = pcf8551a_set_display(&gs_handle, PCF8551A_BOOL_TRUE);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set display failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: enable display.\n");
    res = pcf8551a_get_display(&gs_handle, &enable);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: get display failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: check display %s.\n", (enable == PCF8551A_BOOL_TRUE) ? "ok" : "error");
    
    /* disable display */
    res = pcf8551a_set_display(&gs_handle, PCF8551A_BOOL_FALSE);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set display failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: disable display.\n");
    res = pcf8551a_get_display(&gs_handle, &enable);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: get display failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: check display %s.\n", (enable == PCF8551A_BOOL_FALSE) ? "ok" : "error");
    
    /* pcf8551a_set_blink/pcf8551a_get_blink test */
    pcf8551a_interface_debug_print("pcf8551a: pcf8551a_set_blink/pcf8551a_get_blink test.\n");
    
    /* set blink 2hz */
    res = pcf8551a_set_blink(&gs_handle, PCF8551A_BLINK_2_HZ);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set blink failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: set blink 2hz.\n");
    res = pcf8551a_get_blink(&gs_handle, &blink);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: get blink failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: check blink %s.\n", (blink == PCF8551A_BLINK_2_HZ) ? "ok" : "error");
    
    /* set blink 1hz */
    res = pcf8551a_set_blink(&gs_handle, PCF8551A_BLINK_1_HZ);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set blink failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: set blink 1hz.\n");
    res = pcf8551a_get_blink(&gs_handle, &blink);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: get blink failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: check blink %s.\n", (blink == PCF8551A_BLINK_1_HZ) ? "ok" : "error");
    
    /* set blink 0.5hz */
    res = pcf8551a_set_blink(&gs_handle, PCF8551A_BLINK_0P5_HZ);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set blink failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: set blink 0.5hz.\n");
    res = pcf8551a_get_blink(&gs_handle, &blink);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: get blink failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: check blink %s.\n", (blink == PCF8551A_BLINK_0P5_HZ) ? "ok" : "error");
    
    /* set blink off */
    res = pcf8551a_set_blink(&gs_handle, PCF8551A_BLINK_OFF);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set blink failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: set blink off.\n");
    res = pcf8551a_get_blink(&gs_handle, &blink);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: get blink failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: check blink %s.\n", (blink == PCF8551A_BLINK_OFF) ? "ok" : "error");
    
    /* pcf8551a_set_inversion/pcf8551a_get_inversion test */
    pcf8551a_interface_debug_print("pcf8551a: pcf8551a_set_inversion/pcf8551a_get_inversion test.\n");
    
    /* set line inversion */
    res = pcf8551a_set_inversion(&gs_handle, PCF8551A_INVERSION_LINE);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set inversion failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: set line inversion.\n");
    res = pcf8551a_get_inversion(&gs_handle, &inversion);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: get inversion failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: check inversion %s.\n", (inversion == PCF8551A_INVERSION_LINE) ? "ok" : "error");
    
    /* set frame inversion */
    res = pcf8551a_set_inversion(&gs_handle, PCF8551A_INVERSION_FRAME);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set inversion failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: set frame inversion.\n");
    res = pcf8551a_get_inversion(&gs_handle, &inversion);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: get inversion failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: check inversion %s.\n", (inversion == PCF8551A_INVERSION_FRAME) ? "ok" : "error");
    
    /* pcf8551a_software_reset test */
    pcf8551a_interface_debug_print("pcf8551a: pcf8551a_software_reset test.\n");
    
    /* software reset */
    res = pcf8551a_software_reset(&gs_handle);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: software reset failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    pcf8551a_interface_debug_print("pcf8551a: software reset.\n");
    pcf8551a_interface_debug_print("pcf8551a: check software reset %s.\n", (res == 0) ? "ok" : "error");
    
    /* finish register test */
    pcf8551a_interface_debug_print("pcf8551a: finish register test.\n");
    (void)pcf8551a_deinit(&gs_handle);
    
    return 0;
}
