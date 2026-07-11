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
 * @file      driver_pcf8551a_basic.c
 * @brief     driver pcf8551a basic source file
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

static pcf8551a_handle_t gs_handle;        /**< pcf8551a handle */

/**
 * @brief  basic example init
 * @return status code
 *         - 0 success
 *         - 1 init failed
 * @note   none
 */
uint8_t pcf8551a_basic_init(void)
{
    uint8_t res;
    
    /* link interface function */
    DRIVER_PCF8551A_LINK_INIT(&gs_handle, pcf8551a_handle_t);
    DRIVER_PCF8551A_LINK_IIC_INIT(&gs_handle, pcf8551a_interface_iic_init);
    DRIVER_PCF8551A_LINK_IIC_DEINIT(&gs_handle, pcf8551a_interface_iic_deinit);
    DRIVER_PCF8551A_LINK_IIC_READ(&gs_handle, pcf8551a_interface_iic_read);
    DRIVER_PCF8551A_LINK_IIC_WRITE(&gs_handle, pcf8551a_interface_iic_write);
    DRIVER_PCF8551A_LINK_DELAY_MS(&gs_handle, pcf8551a_interface_delay_ms);
    DRIVER_PCF8551A_LINK_DEBUG_PRINT(&gs_handle, pcf8551a_interface_debug_print);
    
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
    
    /* set default clock output */
    res = pcf8551a_set_clock_output(&gs_handle, PCF8551A_BASIC_DEFAULT_CLOCK_OUTPUT);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set clock output failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    
    /* set default frame freq */
    res = pcf8551a_set_frame_freq(&gs_handle, PCF8551A_BASIC_DEFAULT_FRAME_FREQ);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set frame freq failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    
    /* set default boost */
    res = pcf8551a_set_boost(&gs_handle, PCF8551A_BASIC_DEFAULT_BOOST);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set boost failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    
    /* set default mux */
    res = pcf8551a_set_mux(&gs_handle, PCF8551A_BASIC_DEFAULT_MUX);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set mux failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    
    /* set default bias */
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
    
    /* set default blink */
    res = pcf8551a_set_blink(&gs_handle, PCF8551A_BASIC_DEFAULT_BLINK);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set blink failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    
    /* set default inversion */
    res = pcf8551a_set_inversion(&gs_handle, PCF8551A_BASIC_DEFAULT_INVERSION);
    if (res != 0)
    {
        pcf8551a_interface_debug_print("pcf8551a: set inversion failed.\n");
        (void)pcf8551a_deinit(&gs_handle);
        
        return 1;
    }
    
    return 0;
}

/**
 * @brief  basic example deinit
 * @return status code
 *         - 0 success
 *         - 1 deinit failed
 * @note   none
 */
uint8_t pcf8551a_basic_deinit(void)
{
    if (pcf8551a_deinit(&gs_handle) != 0)
    {
        return 1;
    }
    
    return 0;
}

/**
 * @brief  basic example display on
 * @return status code
 *         - 0 success
 *         - 1 display on failed
 * @note   none
 */
uint8_t pcf8551a_basic_display_on(void)
{
    uint8_t res;
    
    /* enable display */
    res = pcf8551a_set_display(&gs_handle, PCF8551A_BOOL_TRUE);
    if (res != 0)
    {
        return 1;
    }
    
    return 0;
}

/**
 * @brief  basic example display off
 * @return status code
 *         - 0 success
 *         - 1 display off failed
 * @note   none
 */
uint8_t pcf8551a_basic_display_off(void)
{
    uint8_t res;
    
    /* disable display */
    res = pcf8551a_set_display(&gs_handle, PCF8551A_BOOL_FALSE);
    if (res != 0)
    {
        return 1;
    }
    
    return 0;
}

/**
 * @brief  basic example clear
 * @return status code
 *         - 0 success
 *         - 1 clear failed
 * @note   none
 */
uint8_t pcf8551a_basic_clear(void)
{
    uint8_t res;
    
    /* clear */
    res = pcf8551a_clear(&gs_handle);
    if (res != 0)
    {
        return 1;
    }
    
    return 0;
}

/**
 * @brief     basic example write seg
 * @param[in] addr segment address
 * @param[in] *seg pointer to a data buffer
 * @param[in] len segment length
 * @return    status code
 *            - 0 success
 *            - 1 write seg failed
 * @note      none
 */
uint8_t pcf8551a_basic_write_seg(uint8_t addr, uint8_t *seg, uint8_t len)
{
    uint8_t res;
    
    /* write seg */
    res = pcf8551a_write_seg(&gs_handle, addr, seg, len);
    if (res != 0)
    {
        return 1;
    }
    
    return 0;
}

/**
 * @brief      basic example read seg
 * @param[in]  addr segment address
 * @param[out] *seg pointer to a data buffer
 * @param[in]  len segment length
 * @return     status code
 *             - 0 success
 *             - 1 read seg failed
 * @note       none
 */
uint8_t pcf8551a_basic_read_seg(uint8_t addr, uint8_t *seg, uint8_t len)
{
    uint8_t res;
    
    /* read seg */
    res = pcf8551a_read_seg(&gs_handle, addr, seg, len);
    if (res != 0)
    {
        return 1;
    }
    
    return 0;
}

/**
 * @brief     basic example write all ram
 * @param[in] *data pointer to a data buffer
 * @return    status code
 *            - 0 success
 *            - 1 write all ram failed
 * @note      none
 */
uint8_t pcf8551a_basic_write_all_ram(uint8_t data[20])
{
    uint8_t res;
    
    /* write all ram */
    res = pcf8551a_write_all_ram(&gs_handle, data);
    if (res != 0)
    {
        return 1;
    }
    
    return 0;
}

/**
 * @brief      basic example read all ram
 * @param[out] *data pointer to a data buffer
 * @return     status code
 *             - 0 success
 *             - 1 read all ram failed
 * @note       none
 */
uint8_t pcf8551a_basic_read_all_ram(uint8_t data[20])
{
    uint8_t res;
    
    /* read all ram */
    res = pcf8551a_read_all_ram(&gs_handle, data);
    if (res != 0)
    {
        return 1;
    }
    
    return 0;
}

/**
 * @brief     basic example set blink
 * @param[in] blink blink param
 * @return    status code
 *            - 0 success
 *            - 1 set blink failed
 * @note      none
 */
uint8_t pcf8551a_basic_set_blink(pcf8551a_blink_t blink)
{
    uint8_t res;
    
    /* set blink */
    res = pcf8551a_set_blink(&gs_handle, blink);
    if (res != 0)
    {
        return 1;
    }
    
    return 0;
}
