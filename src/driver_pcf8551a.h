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
 * @file      driver_pcf8551a.h
 * @brief     driver pcf8551a header file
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

#ifndef DRIVER_PCF8551A_H
#define DRIVER_PCF8551A_H

#include <stdio.h>
#include <stdint.h>
#include <string.h>

#ifdef __cplusplus
extern "C"{
#endif

/**
 * @defgroup pcf8551a_driver pcf8551a driver function
 * @brief    pcf8551a driver modules
 * @{
 */

/**
 * @addtogroup pcf8551a_basic_driver
 * @{
 */

/**
 * @brief pcf8551a bool enumeration definition
 */
typedef enum
{
    PCF8551A_BOOL_FALSE = 0x00,        /**< false */
    PCF8551A_BOOL_TRUE  = 0x01,        /**< true */
} pcf8551a_bool_t;

/**
 * @brief pcf8551a frame freq enumeration definition
 */
typedef enum
{
    PCF8551A_FRAME_FREQ_32HZ  = 0x00,        /**< 32hz */
    PCF8551A_FRAME_FREQ_64HZ  = 0x01,        /**< 64hz */
    PCF8551A_FRAME_FREQ_96HZ  = 0x02,        /**< 96hz */
    PCF8551A_FRAME_FREQ_128HZ = 0x03,        /**< 128hz */
} pcf8551a_frame_freq_t;

/**
 * @brief pcf8551a mux enumeration definition
 */
typedef enum
{
    PCF8551A_MUX_COM0_COM3 = 0x00,        /**< 1:4 multiplex drive mode, com0 - com3 */
    PCF8551A_MUX_COM0_COM2 = 0x01,        /**< 1:3 multiplex drive mode, com0 - com2 */
    PCF8551A_MUX_COM0_COM1 = 0x02,        /**< 1:2 multiplex drive mode, com0 - com1 */
    PCF8551A_MUX_COM0      = 0x03,        /**< static drive mode, com0 */
} pcf8551a_mux_t;

/**
 * @brief pcf8551a bias enumeration definition
 */
typedef enum
{
    PCF8551A_BIAS_1_DIV_3 = 0x00,        /**< 1/3 bias */
    PCF8551A_BIAS_1_DIV_2 = 0x01,        /**< 1/2 bias */
} pcf8551a_bias_t;

/**
 * @brief pcf8551a blink enumeration definition
 */
typedef enum
{
    PCF8551A_BLINK_OFF    = 0x00,        /**< off */
    PCF8551A_BLINK_0P5_HZ = 0x01,        /**< 0.5hz */
    PCF8551A_BLINK_1_HZ   = 0x02,        /**< 1hz */
    PCF8551A_BLINK_2_HZ   = 0x03,        /**< 2hz */
} pcf8551a_blink_t;

/**
 * @brief pcf8551a inversion enumeration definition
 */
typedef enum
{
    PCF8551A_INVERSION_LINE  = 0x00,        /**< line inversion */
    PCF8551A_INVERSION_FRAME = 0x01,        /**< frame inversion */
} pcf8551a_inversion_t;

/**
 * @brief pcf8551a handle structure definition
 */
typedef struct pcf8551a_handle_s
{
    uint8_t (*iic_init)(void);                                                          /**< point to an iic_init function address */
    uint8_t (*iic_deinit)(void);                                                        /**< point to an iic_deinit function address */
    uint8_t (*iic_read)(uint8_t addr, uint8_t reg, uint8_t *buf, uint16_t len);         /**< point to an iic_read function address */
    uint8_t (*iic_write)(uint8_t addr, uint8_t reg, uint8_t *buf, uint16_t len);        /**< point to an iic_write function address */
    void (*delay_ms)(uint32_t ms);                                                      /**< point to a delay_ms function address */
    void (*debug_print)(const char *const fmt, ...);                                    /**< point to a debug_print function address */
    uint8_t inited;                                                                     /**< inited flag */
} pcf8551a_handle_t;

/**
 * @brief pcf8551a information structure definition
 */
typedef struct pcf8551a_info_s
{
    char chip_name[32];                /**< chip name */
    char manufacturer_name[32];        /**< manufacturer name */
    char interface[8];                 /**< chip interface name */
    float supply_voltage_min_v;        /**< chip min supply voltage */
    float supply_voltage_max_v;        /**< chip max supply voltage */
    float max_current_ma;              /**< chip max current */
    float temperature_min;             /**< chip min operating temperature */
    float temperature_max;             /**< chip max operating temperature */
    uint32_t driver_version;           /**< driver version */
} pcf8551a_info_t;

/**
 * @}
 */

/**
 * @defgroup pcf8551a_link_driver pcf8551a link driver function
 * @brief    pcf8551a link driver modules
 * @ingroup  pcf8551a_driver
 * @{
 */

/**
 * @brief     initialize pcf8551a_handle_t structure
 * @param[in] HANDLE pointer to a pcf8551a handle structure
 * @param[in] STRUCTURE pcf8551a_handle_t
 * @note      none
 */
#define DRIVER_PCF8551A_LINK_INIT(HANDLE, STRUCTURE)        memset(HANDLE, 0, sizeof(STRUCTURE))

/**
 * @brief     link iic_init function
 * @param[in] HANDLE pointer to a pcf8551a handle structure
 * @param[in] FUC pointer to an iic_init function address
 * @note      none
 */
#define DRIVER_PCF8551A_LINK_IIC_INIT(HANDLE, FUC)          (HANDLE)->iic_init = FUC

/**
 * @brief     link iic_deinit function
 * @param[in] HANDLE pointer to a pcf8551a handle structure
 * @param[in] FUC pointer to an iic_deinit function address
 * @note      none
 */
#define DRIVER_PCF8551A_LINK_IIC_DEINIT(HANDLE, FUC)        (HANDLE)->iic_deinit = FUC

/**
 * @brief     link iic_read function
 * @param[in] HANDLE pointer to a pcf8551a handle structure
 * @param[in] FUC pointer to an iic_read function address
 * @note      none
 */
#define DRIVER_PCF8551A_LINK_IIC_READ(HANDLE, FUC)          (HANDLE)->iic_read = FUC

/**
 * @brief     link iic_write function
 * @param[in] HANDLE pointer to a pcf8551a handle structure
 * @param[in] FUC pointer to an iic_write function address
 * @note      none
 */
#define DRIVER_PCF8551A_LINK_IIC_WRITE(HANDLE, FUC)         (HANDLE)->iic_write = FUC

/**
 * @brief     link delay_ms function
 * @param[in] HANDLE pointer to a pcf8551a handle structure
 * @param[in] FUC pointer to a delay_ms function address
 * @note      none
 */
#define DRIVER_PCF8551A_LINK_DELAY_MS(HANDLE, FUC)          (HANDLE)->delay_ms = FUC

/**
 * @brief     link debug_print function
 * @param[in] HANDLE pointer to a pcf8551a handle structure
 * @param[in] FUC pointer to a debug_print function address
 * @note      none
 */
#define DRIVER_PCF8551A_LINK_DEBUG_PRINT(HANDLE, FUC)       (HANDLE)->debug_print = FUC

/**
 * @}
 */

/**
 * @defgroup pcf8551a_basic_driver pcf8551a basic driver function
 * @brief    pcf8551a basic driver modules
 * @ingroup  pcf8551a_driver
 * @{
 */

/**
 * @brief      get chip's information
 * @param[out] *info pointer to a pcf8551a info structure
 * @return     status code
 *             - 0 success
 *             - 2 handle is NULL
 * @note       none
 */
uint8_t pcf8551a_info(pcf8551a_info_t *info);

/**
 * @brief     initialize the chip
 * @param[in] *handle pointer to a pcf8551a handle structure
 * @return    status code
 *            - 0 success
 *            - 1 iic initialization failed
 *            - 2 handle is NULL
 *            - 3 linked functions is NULL
 *            - 4 software reset failed
 * @note      none
 */
uint8_t pcf8551a_init(pcf8551a_handle_t *handle);

/**
 * @brief     close the chip
 * @param[in] *handle pointer to a pcf8551a handle structure
 * @return    status code
 *            - 0 success
 *            - 1 iic deinit failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 *            - 4 power down failed
 * @note      none
 */
uint8_t pcf8551a_deinit(pcf8551a_handle_t *handle);

/**
 * @brief     write seg
 * @param[in] *handle pointer to a pcf8551a handle structure
 * @param[in] addr segment address
 * @param[in] *seg pointer to a data buffer
 * @param[in] len segment length
 * @return    status code
 *            - 0 success
 *            - 1 write seg ram failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 *            - 4 addr + len > 36
 * @note      seg width is 4 bits and seg <= 0x0F
 */
uint8_t pcf8551a_write_seg(pcf8551a_handle_t *handle, uint8_t addr, uint8_t *seg, uint8_t len);

/**
 * @brief      read seg
 * @param[in]  *handle pointer to a pcf8551a handle structure
 * @param[in]  addr segment address
 * @param[out] *seg pointer to a data buffer
 * @param[in]  len segment length
 * @return     status code
 *             - 0 success
 *             - 1 read seg ram failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 addr + len > 36
 * @note       seg width is 4 bits and seg <= 0x0F
 */
uint8_t pcf8551a_read_seg(pcf8551a_handle_t *handle, uint8_t addr, uint8_t *seg, uint8_t len);

/**
 * @brief     clear
 * @param[in] *handle pointer to a pcf8551a handle structure
 * @return    status code
 *            - 0 success
 *            - 1 clear failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t pcf8551a_clear(pcf8551a_handle_t *handle);

/**
 * @brief     write all ram
 * @param[in] *handle pointer to a pcf8551a handle structure
 * @param[in] *data pointer to a data buffer
 * @return    status code
 *            - 0 success
 *            - 1 write all ram failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t pcf8551a_write_all_ram(pcf8551a_handle_t *handle, uint8_t data[20]);

/**
 * @brief      read all ram
 * @param[in]  *handle pointer to a pcf8551a handle structure
 * @param[out] *data pointer to a data buffer
 * @return     status code
 *             - 0 success
 *             - 1 read all ram failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t pcf8551a_read_all_ram(pcf8551a_handle_t *handle, uint8_t data[20]);

/**
 * @brief     software reset
 * @param[in] *handle pointer to a pcf8551a handle structure
 * @return    status code
 *            - 0 success
 *            - 1 software reset failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t pcf8551a_software_reset(pcf8551a_handle_t *handle);

/**
 * @brief     enable or disable internal oscillator
 * @param[in] *handle pointer to a pcf8551a handle structure
 * @param[in] enable bool value
 * @return    status code
 *            - 0 success
 *            - 1 set internal oscillator failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t pcf8551a_set_internal_oscillator(pcf8551a_handle_t *handle, pcf8551a_bool_t enable);

/**
 * @brief      get the internal oscillator status
 * @param[in]  *handle pointer to a pcf8551a handle structure
 * @param[out] *enable pointer to a bool value buffer
 * @return     status code
 *             - 0 success
 *             - 1 get internal oscillator failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t pcf8551a_get_internal_oscillator(pcf8551a_handle_t *handle, pcf8551a_bool_t *enable);

/**
 * @brief     enable or disable clock output
 * @param[in] *handle pointer to a pcf8551a handle structure
 * @param[in] enable bool value
 * @return    status code
 *            - 0 success
 *            - 1 set clock output failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t pcf8551a_set_clock_output(pcf8551a_handle_t *handle, pcf8551a_bool_t enable);

/**
 * @brief      get the clock output status
 * @param[in]  *handle pointer to a pcf8551a handle structure
 * @param[out] *enable pointer to a bool value buffer
 * @return     status code
 *             - 0 success
 *             - 1 get clock output failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t pcf8551a_get_clock_output(pcf8551a_handle_t *handle, pcf8551a_bool_t *enable);

/**
 * @brief     set frame freq
 * @param[in] *handle pointer to a pcf8551a handle structure
 * @param[in] freq frame freq
 * @return    status code
 *            - 0 success
 *            - 1 set frame freq failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t pcf8551a_set_frame_freq(pcf8551a_handle_t *handle, pcf8551a_frame_freq_t freq);

/**
 * @brief      get frame freq
 * @param[in]  *handle pointer to a pcf8551a handle structure
 * @param[out] *freq pointer to a frame freq buffer
 * @return     status code
 *             - 0 success
 *             - 1 get frame freq failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t pcf8551a_get_frame_freq(pcf8551a_handle_t *handle, pcf8551a_frame_freq_t *freq);

/**
 * @brief     enable or disable boost
 * @param[in] *handle pointer to a pcf8551a handle structure
 * @param[in] enable bool value
 * @return    status code
 *            - 0 success
 *            - 1 set boost failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t pcf8551a_set_boost(pcf8551a_handle_t *handle, pcf8551a_bool_t enable);

/**
 * @brief      get boost status
 * @param[in]  *handle pointer to a pcf8551a handle structure
 * @param[out] *enable pointer to a bool value buffer
 * @return     status code
 *             - 0 success
 *             - 1 get boost failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t pcf8551a_get_boost(pcf8551a_handle_t *handle, pcf8551a_bool_t *enable);

/**
 * @brief     set mux
 * @param[in] *handle pointer to a pcf8551a handle structure
 * @param[in] mux mux param
 * @return    status code
 *            - 0 success
 *            - 1 set mux failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t pcf8551a_set_mux(pcf8551a_handle_t *handle, pcf8551a_mux_t mux);

/**
 * @brief      get mux
 * @param[in]  *handle pointer to a pcf8551a handle structure
 * @param[out] *mux pointer to a mux param buffer
 * @return     status code
 *             - 0 success
 *             - 1 get mux failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t pcf8551a_get_mux(pcf8551a_handle_t *handle, pcf8551a_mux_t *mux);

/**
 * @brief     set bias
 * @param[in] *handle pointer to a pcf8551a handle structure
 * @param[in] bias bias param
 * @return    status code
 *            - 0 success
 *            - 1 set bias failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t pcf8551a_set_bias(pcf8551a_handle_t *handle, pcf8551a_bias_t bias);

/**
 * @brief      get bias
 * @param[in]  *handle pointer to a pcf8551a handle structure
 * @param[out] *bias pointer to a bias param buffer
 * @return     status code
 *             - 0 success
 *             - 1 get bias failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t pcf8551a_get_bias(pcf8551a_handle_t *handle, pcf8551a_bias_t *bias);

/**
 * @brief     enable or disable display
 * @param[in] *handle pointer to a pcf8551a handle structure
 * @param[in] enable bool value
 * @return    status code
 *            - 0 success
 *            - 1 set display failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t pcf8551a_set_display(pcf8551a_handle_t *handle, pcf8551a_bool_t enable);

/**
 * @brief      get display status
 * @param[in]  *handle pointer to a pcf8551a handle structure
 * @param[out] *enable pointer to a bool value buffer
 * @return     status code
 *             - 0 success
 *             - 1 get display failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t pcf8551a_get_display(pcf8551a_handle_t *handle, pcf8551a_bool_t *enable);

/**
 * @brief     set blink
 * @param[in] *handle pointer to a pcf8551a handle structure
 * @param[in] blink blink param
 * @return    status code
 *            - 0 success
 *            - 1 set blink failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t pcf8551a_set_blink(pcf8551a_handle_t *handle, pcf8551a_blink_t blink);

/**
 * @brief      get blink
 * @param[in]  *handle pointer to a pcf8551a handle structure
 * @param[out] *blink pointer to a blink param buffer
 * @return     status code
 *             - 0 success
 *             - 1 get blink failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t pcf8551a_get_blink(pcf8551a_handle_t *handle, pcf8551a_blink_t *blink);

/**
 * @brief     set inversion
 * @param[in] *handle pointer to a pcf8551a handle structure
 * @param[in] inversion inversion param
 * @return    status code
 *            - 0 success
 *            - 1 set inversion failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t pcf8551a_set_inversion(pcf8551a_handle_t *handle, pcf8551a_inversion_t inversion);

/**
 * @brief      get inversion
 * @param[in]  *handle pointer to a pcf8551a handle structure
 * @param[out] *inversion pointer to an inversion param buffer
 * @return     status code
 *             - 0 success
 *             - 1 get inversion failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t pcf8551a_get_inversion(pcf8551a_handle_t *handle, pcf8551a_inversion_t *inversion);

/**
 * @}
 */

/**
 * @defgroup pcf8551a_extern_driver pcf8551a extern driver function
 * @brief    pcf8551a extern driver modules
 * @ingroup  pcf8551a_driver
 * @{
 */

/**
 * @brief     set the chip register
 * @param[in] *handle pointer to a pcf8551a handle structure
 * @param[in] reg iic register address
 * @param[in] *buf pointer to a data buffer
 * @param[in] len data buffer length
 * @return    status code
 *            - 0 success
 *            - 1 write failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t pcf8551a_set_reg(pcf8551a_handle_t *handle, uint8_t reg, uint8_t *buf, uint16_t len);

/**
 * @brief      get the chip register
 * @param[in]  *handle pointer to a pcf8551a handle structure
 * @param[in]  reg iic register address
 * @param[out] *buf pointer to a data buffer
 * @param[in]  len data buffer length
 * @return     status code
 *             - 0 success
 *             - 1 read failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t pcf8551a_get_reg(pcf8551a_handle_t *handle, uint8_t reg, uint8_t *buf, uint16_t len);

/**
 * @}
 */

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#endif
