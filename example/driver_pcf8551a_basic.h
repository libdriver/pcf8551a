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
 * @file      driver_pcf8551a_basic.h
 * @brief     driver pcf8551a basic header file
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

#ifndef DRIVER_PCF8551A_BASIC_H
#define DRIVER_PCF8551A_BASIC_H

#include "driver_pcf8551a_interface.h"

#ifdef __cplusplus
extern "C"{
#endif

/**
 * @defgroup pcf8551a_example_driver pcf8551a example driver function
 * @brief    pcf8551a example driver modules
 * @ingroup  pcf8551a_driver
 * @{
 */

/**
 * @brief pcf8551a basic example default definition
 */
#define PCF8551A_BASIC_DEFAULT_CLOCK_OUTPUT        PCF8551A_BOOL_FALSE              /**< disable clock output */
#define PCF8551A_BASIC_DEFAULT_FRAME_FREQ          PCF8551A_FRAME_FREQ_128HZ        /**< 128hz */
#define PCF8551A_BASIC_DEFAULT_BOOST               PCF8551A_BOOL_FALSE              /**< disable boost */
#define PCF8551A_BASIC_DEFAULT_MUX                 PCF8551A_MUX_COM0_COM3           /**< mux com0 - com3 */
#define PCF8551A_BASIC_DEFAULT_BIAS                PCF8551A_BIAS_1_DIV_3            /**< bias 1/3 */
#define PCF8551A_BASIC_DEFAULT_BLINK               PCF8551A_BLINK_OFF               /**< blink off */
#define PCF8551A_BASIC_DEFAULT_INVERSION           PCF8551A_INVERSION_LINE          /**< inversion line */

/**
 * @brief  basic example init
 * @return status code
 *         - 0 success
 *         - 1 init failed
 * @note   none
 */
uint8_t pcf8551a_basic_init(void);

/**
 * @brief  basic example deinit
 * @return status code
 *         - 0 success
 *         - 1 deinit failed
 * @note   none
 */
uint8_t pcf8551a_basic_deinit(void);

/**
 * @brief  basic example clear
 * @return status code
 *         - 0 success
 *         - 1 clear failed
 * @note   none
 */
uint8_t pcf8551a_basic_clear(void);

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
uint8_t pcf8551a_basic_write_seg(uint8_t addr, uint8_t *seg, uint8_t len);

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
uint8_t pcf8551a_basic_read_seg(uint8_t addr, uint8_t *seg, uint8_t len);

/**
 * @brief     basic example write all ram
 * @param[in] *data pointer to a data buffer
 * @return    status code
 *            - 0 success
 *            - 1 write all ram failed
 * @note      none
 */
uint8_t pcf8551a_basic_write_all_ram(uint8_t data[20]);

/**
 * @brief      basic example read all ram
 * @param[out] *data pointer to a data buffer
 * @return     status code
 *             - 0 success
 *             - 1 read all ram failed
 * @note       none
 */
uint8_t pcf8551a_basic_read_all_ram(uint8_t data[20]);

/**
 * @brief  basic example display on
 * @return status code
 *         - 0 success
 *         - 1 display on failed
 * @note   none
 */
uint8_t pcf8551a_basic_display_on(void);

/**
 * @brief  basic example display off
 * @return status code
 *         - 0 success
 *         - 1 display off failed
 * @note   none
 */
uint8_t pcf8551a_basic_display_off(void);

/**
 * @brief     basic example set blink
 * @param[in] blink blink param
 * @return    status code
 *            - 0 success
 *            - 1 set blink failed
 * @note      none
 */
uint8_t pcf8551a_basic_set_blink(pcf8551a_blink_t blink);

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#endif
