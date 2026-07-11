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
 * @file      driver_pcf8551a.c
 * @brief     driver pcf8551a source file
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

#include "driver_pcf8551a.h"

/**
 * @brief chip information definition
 */
#define CHIP_NAME                 "NXP PCF8551A"        /**< chip name */
#define MANUFACTURER_NAME         "NXP"                 /**< manufacturer name */
#define SUPPLY_VOLTAGE_MIN        1.8f                  /**< chip min supply voltage */
#define SUPPLY_VOLTAGE_MAX        5.5f                  /**< chip max supply voltage */
#define MAX_CURRENT               50.0f                 /**< chip max current */
#define TEMPERATURE_MIN           -40.0f                /**< chip min operating temperature */
#define TEMPERATURE_MAX           85.0f                 /**< chip max operating temperature */
#define DRIVER_VERSION            1000                  /**< driver version */

/**
 * @brief iic address definition
 */
#define PCF8551A_ADDRESS        0x70        /**< iic address */

/**
 * @brief chip register definition
 */
#define PCF8551A_REG_SOFTWARE_RESET        0x00        /**< software reset register */
#define PCF8551A_REG_DEVICE_CTRL_0         0x01        /**< device ctrl 0 register */
#define PCF8551A_REG_DEVICE_CTRL_1         0x02        /**< device ctrl 1 register */
#define PCF8551A_REG_DEVICE_CTRL_2         0x03        /**< device ctrl 2 register */
#define PCF8551A_REG_COM0                  0x04        /**< com0 register */
#define PCF8551A_REG_COM1                  0x09        /**< com1 register */
#define PCF8551A_REG_COM2                  0x0E        /**< com2 register */
#define PCF8551A_REG_COM3                  0x13        /**< com3 register */

/**
 * @brief      read bytes
 * @param[in]  *handle pointer to a pcf8551a handle structure
 * @param[in]  reg iic register address
 * @param[out] *data pointer to a data buffer
 * @param[in]  len data length
 * @return     status code
 *             - 0 success
 *             - 1 read failed
 * @note       none
 */
static uint8_t a_pcf8551a_iic_read(pcf8551a_handle_t *handle, uint8_t reg, uint8_t *data, uint16_t len)
{
    if (handle->iic_read(PCF8551A_ADDRESS, reg, data, len) != 0)        /* read the register */
    {
        return 1;                                                       /* return error */
    }
    
    return 0;                                                           /* success return 0 */
}

/**
 * @brief     write bytes
 * @param[in] *handle pointer to a pcf8551a handle structure
 * @param[in] reg iic register address
 * @param[in] *data pointer to a data buffer
 * @param[in] len data length
 * @return    status code
 *            - 0 success
 *            - 1 write failed
 * @note      none
 */
static uint8_t a_pcf8551a_iic_write(pcf8551a_handle_t *handle, uint8_t reg, uint8_t *data, uint16_t len)
{
    if (handle->iic_write(PCF8551A_ADDRESS, reg, data, len) != 0)        /* write the register */
    {
        return 1;                                                        /* return error */
    }
    
    return 0;                                                            /* success return 0 */
}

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
uint8_t pcf8551a_init(pcf8551a_handle_t *handle)
{
    uint8_t res;
    uint8_t prev;
    
    if (handle == NULL)                                                                          /* check handle */
    {
        return 2;                                                                                /* return error */
    }
    if (handle->debug_print == NULL)                                                             /* check debug_print */
    {
        return 3;                                                                                /* return error */
    }
    if (handle->iic_init == NULL)                                                                /* check iic_init */
    {
        handle->debug_print("pcf8551a: iic_init is null.\n");                                    /* iic_init is null */
        
        return 3;                                                                                /* return error */
    }
    if (handle->iic_deinit == NULL)                                                              /* check iic_deinit */
    {
        handle->debug_print("pcf8551a: iic_deinit is null.\n");                                  /* iic_deinit is null */
        
        return 3;                                                                                /* return error */
    }
    if (handle->iic_read == NULL)                                                                /* check iic_read */
    {
        handle->debug_print("pcf8551a: iic_read is null.\n");                                    /* iic_read is null */
        
        return 3;                                                                                /* return error */
    }
    if (handle->iic_write == NULL)                                                               /* check iic_write */
    {
        handle->debug_print("pcf8551a: iic_write is null.\n");                                   /* iic_write is null */
        
        return 3;                                                                                /* return error */
    }
    if (handle->delay_ms == NULL)                                                                /* check delay_ms */
    {
        handle->debug_print("pcf8551a: delay_ms is null.\n");                                    /* delay_ms is null */
        
        return 3;                                                                                /* return error */
    }
    
    if (handle->iic_init() != 0)                                                                 /* iic init */
    {
        handle->debug_print("pcf8551a: iic init failed.\n");                                     /* iic init failed */
        
        return 1;                                                                                /* return error */
    }

    prev = 0x2C;                                                                                 /* set param */
    res = a_pcf8551a_iic_write(handle, PCF8551A_REG_SOFTWARE_RESET, (uint8_t *)&prev, 1);        /* software reset */
    if (res != 0)                                                                                /* check result */
    {
        handle->debug_print("pcf8551a: software reset failed.\n");                               /* software reset failed */
        (void)handle->iic_deinit();                                                              /* iic deinit */
        
        return 4;                                                                                /* return error */
    }
    handle->delay_ms(10);                                                                        /* delay 10ms */
    
    handle->inited = 1;                                                                          /* flag inited */
    
    return 0;                                                                                    /* success return 0 */
}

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
uint8_t pcf8551a_deinit(pcf8551a_handle_t *handle)
{
    uint8_t res;
    uint8_t prev;
    
    if (handle == NULL)                                                                        /* check handle */
    {
        return 2;                                                                              /* return error */
    }
    if (handle->inited != 1)                                                                   /* check handle initialization */
    {
        return 3;                                                                              /* return error */
    }
    
    res = a_pcf8551a_iic_read(handle, PCF8551A_REG_DEVICE_CTRL_1, (uint8_t *)&prev, 1);        /* get device ctrl 1 */
    if (res != 0)                                                                              /* check result */
    {
        handle->debug_print("pcf8551a: get device ctrl 1 failed.\n");                          /* get device ctrl 1 failed */
       
        return 1;                                                                              /* return error */
    }
    prev &= ~(1 << 0);                                                                         /* clear settings */
    res = a_pcf8551a_iic_write(handle, PCF8551A_REG_DEVICE_CTRL_1, (uint8_t *)&prev, 1);       /* set device ctrl 1 */
    if (res != 0)                                                                              /* check result */
    {
        handle->debug_print("pcf8551a: set device ctrl 1 failed.\n");                          /* set device ctrl 1 failed */
       
        return 1;                                                                              /* return error */
    }
    
    res = a_pcf8551a_iic_read(handle, PCF8551A_REG_DEVICE_CTRL_0, (uint8_t *)&prev, 1);        /* get device ctrl 0 */
    if (res != 0)                                                                              /* check result */
    {
        handle->debug_print("pcf8551a: get device ctrl 0 failed.\n");                          /* get device ctrl 0 failed */
       
        return 1;                                                                              /* return error */
    }
    prev &= ~(1 << 1);                                                                         /* clear settings */
    res = a_pcf8551a_iic_write(handle, PCF8551A_REG_DEVICE_CTRL_0, (uint8_t *)&prev, 1);       /* set device ctrl 0 */
    if (res != 0)                                                                              /* check result */
    {
        handle->debug_print("pcf8551a: set device ctrl 0 failed.\n");                          /* set device ctrl 0 failed */
       
        return 4;                                                                              /* return error */
    }
    
    res = handle->iic_deinit();                                                                /* iic deinit */
    if (res != 0)                                                                              /* check the result */
    {
        handle->debug_print("pcf8551a: iic deinit failed.\n");                                 /* iic deinit failed */
        
        return 1;                                                                              /* return error */
    }
    
    handle->inited = 0;                                                                        /* flag closed */
    
    return 0;                                                                                  /* success return 0 */
}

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
uint8_t pcf8551a_set_internal_oscillator(pcf8551a_handle_t *handle, pcf8551a_bool_t enable)
{
    uint8_t res;
    uint8_t prev;
    
    if (handle == NULL)                                                                        /* check handle */
    {
        return 2;                                                                              /* return error */
    }
    if (handle->inited != 1)                                                                   /* check handle initialization */
    {
        return 3;                                                                              /* return error */
    }
    
    res = a_pcf8551a_iic_read(handle, PCF8551A_REG_DEVICE_CTRL_0, (uint8_t *)&prev, 1);        /* get device ctrl 0 */
    if (res != 0)                                                                              /* check result */
    {
        handle->debug_print("pcf8551a: get device ctrl 0 failed.\n");                          /* get device ctrl 0 failed */
       
        return 1;                                                                              /* return error */
    }
    prev &= ~(1 << 1);                                                                         /* clear settings */
    prev |= (!enable) << 1;                                                                    /* set bool */
    res = a_pcf8551a_iic_write(handle, PCF8551A_REG_DEVICE_CTRL_0, (uint8_t *)&prev, 1);       /* set device ctrl 0 */
    if (res != 0)                                                                              /* check result */
    {
        handle->debug_print("pcf8551a: set device ctrl 0 failed.\n");                          /* set device ctrl 0 failed */
       
        return 1;                                                                              /* return error */
    }
    
    return 0;                                                                                  /* success return 0 */
}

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
uint8_t pcf8551a_get_internal_oscillator(pcf8551a_handle_t *handle, pcf8551a_bool_t *enable)
{
    uint8_t res;
    uint8_t prev;
    
    if (handle == NULL)                                                                        /* check handle */
    {
        return 2;                                                                              /* return error */
    }
    if (handle->inited != 1)                                                                   /* check handle initialization */
    {
        return 3;                                                                              /* return error */
    }
    
    res = a_pcf8551a_iic_read(handle, PCF8551A_REG_DEVICE_CTRL_0, (uint8_t *)&prev, 1);        /* get device ctrl 0 */
    if (res != 0)                                                                              /* check result */
    {
        handle->debug_print("pcf8551a: get device ctrl 0 failed.\n");                          /* get device ctrl 0 failed */
       
        return 1;                                                                              /* return error */
    }
    *enable = (pcf8551a_bool_t)(!((prev >> 1) & 0x01));                                        /* set the bool */
    
    return 0;                                                                                  /* success return 0 */
}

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
uint8_t pcf8551a_set_clock_output(pcf8551a_handle_t *handle, pcf8551a_bool_t enable)
{
    uint8_t res;
    uint8_t prev;
    
    if (handle == NULL)                                                                        /* check handle */
    {
        return 2;                                                                              /* return error */
    }
    if (handle->inited != 1)                                                                   /* check handle initialization */
    {
        return 3;                                                                              /* return error */
    }
    
    res = a_pcf8551a_iic_read(handle, PCF8551A_REG_DEVICE_CTRL_0, (uint8_t *)&prev, 1);        /* get device ctrl 0 */
    if (res != 0)                                                                              /* check result */
    {
        handle->debug_print("pcf8551a: get device ctrl 0 failed.\n");                          /* get device ctrl 0 failed */
       
        return 1;                                                                              /* return error */
    }
    prev &= ~(1 << 0);                                                                         /* clear settings */
    prev |= enable << 0;                                                                       /* set bool */
    res = a_pcf8551a_iic_write(handle, PCF8551A_REG_DEVICE_CTRL_0, (uint8_t *)&prev, 1);       /* set device ctrl 0 */
    if (res != 0)                                                                              /* check result */
    {
        handle->debug_print("pcf8551a: set device ctrl 0 failed.\n");                          /* set device ctrl 0 failed */
       
        return 1;                                                                              /* return error */
    }
    
    return 0;                                                                                  /* success return 0 */
}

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
uint8_t pcf8551a_get_clock_output(pcf8551a_handle_t *handle, pcf8551a_bool_t *enable)
{
    uint8_t res;
    uint8_t prev;
    
    if (handle == NULL)                                                                        /* check handle */
    {
        return 2;                                                                              /* return error */
    }
    if (handle->inited != 1)                                                                   /* check handle initialization */
    {
        return 3;                                                                              /* return error */
    }
    
    res = a_pcf8551a_iic_read(handle, PCF8551A_REG_DEVICE_CTRL_0, (uint8_t *)&prev, 1);        /* get device ctrl 0 */
    if (res != 0)                                                                              /* check result */
    {
        handle->debug_print("pcf8551a: get device ctrl 0 failed.\n");                          /* get device ctrl 0 failed */
       
        return 1;                                                                              /* return error */
    }
    *enable = (pcf8551a_bool_t)((prev >> 0) & 0x01);                                           /* set bool */
    
    return 0;                                                                                  /* success return 0 */
}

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
uint8_t pcf8551a_set_frame_freq(pcf8551a_handle_t *handle, pcf8551a_frame_freq_t freq)
{
    uint8_t res;
    uint8_t prev;
    
    if (handle == NULL)                                                                        /* check handle */
    {
        return 2;                                                                              /* return error */
    }
    if (handle->inited != 1)                                                                   /* check handle initialization */
    {
        return 3;                                                                              /* return error */
    }
    
    res = a_pcf8551a_iic_read(handle, PCF8551A_REG_DEVICE_CTRL_0, (uint8_t *)&prev, 1);        /* get device ctrl 0 */
    if (res != 0)                                                                              /* check result */
    {
        handle->debug_print("pcf8551a: get device ctrl 0 failed.\n");                          /* get device ctrl 0 failed */
       
        return 1;                                                                              /* return error */
    }
    prev &= ~(3 << 2);                                                                         /* clear settings */
    prev |= freq << 2;                                                                         /* set freq */
    res = a_pcf8551a_iic_write(handle, PCF8551A_REG_DEVICE_CTRL_0, (uint8_t *)&prev, 1);       /* set device ctrl 0 */
    if (res != 0)                                                                              /* check result */
    {
        handle->debug_print("pcf8551a: set device ctrl 0 failed.\n");                          /* set device ctrl 0 failed */
       
        return 1;                                                                              /* return error */
    }
    
    return 0;                                                                                  /* success return 0 */
}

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
uint8_t pcf8551a_get_frame_freq(pcf8551a_handle_t *handle, pcf8551a_frame_freq_t *freq)
{
    uint8_t res;
    uint8_t prev;
    
    if (handle == NULL)                                                                        /* check handle */
    {
        return 2;                                                                              /* return error */
    }
    if (handle->inited != 1)                                                                   /* check handle initialization */
    {
        return 3;                                                                              /* return error */
    }
    
    res = a_pcf8551a_iic_read(handle, PCF8551A_REG_DEVICE_CTRL_0, (uint8_t *)&prev, 1);        /* get device ctrl 0 */
    if (res != 0)                                                                              /* check result */
    {
        handle->debug_print("pcf8551a: get device ctrl 0 failed.\n");                          /* get device ctrl 0 failed */
       
        return 1;                                                                              /* return error */
    }
    *freq = (pcf8551a_frame_freq_t)((prev >> 2) & 0x03);                                       /* set freq */
    
    return 0;                                                                                  /* success return 0 */
}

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
uint8_t pcf8551a_software_reset(pcf8551a_handle_t *handle)
{
    uint8_t res;
    uint8_t prev;
    
    if (handle == NULL)                                                                          /* check handle */
    {
        return 2;                                                                                /* return error */
    }
    if (handle->inited != 1)                                                                     /* check handle initialization */
    {
        return 3;                                                                                /* return error */
    }
    
    prev = 0x2C;                                                                                 /* set param */
    res = a_pcf8551a_iic_write(handle, PCF8551A_REG_SOFTWARE_RESET, (uint8_t *)&prev, 1);        /* software reset */
    if (res != 0)                                                                                /* check result */
    {
        handle->debug_print("pcf8551a: software reset failed.\n");                               /* software reset failed */
       
        return 1;                                                                                /* return error */
    }
    handle->delay_ms(10);                                                                        /* delay 10ms */
    
    return 0;                                                                                    /* success return 0 */
}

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
uint8_t pcf8551a_set_boost(pcf8551a_handle_t *handle, pcf8551a_bool_t enable)
{
    uint8_t res;
    uint8_t prev;
    
    if (handle == NULL)                                                                        /* check handle */
    {
        return 2;                                                                              /* return error */
    }
    if (handle->inited != 1)                                                                   /* check handle initialization */
    {
        return 3;                                                                              /* return error */
    }
    
    res = a_pcf8551a_iic_read(handle, PCF8551A_REG_DEVICE_CTRL_1, (uint8_t *)&prev, 1);        /* get device ctrl 1 */
    if (res != 0)                                                                              /* check result */
    {
        handle->debug_print("pcf8551a: get device ctrl 1 failed.\n");                          /* get device ctrl 1 failed */
       
        return 1;                                                                              /* return error */
    }
    prev &= ~(1 << 4);                                                                         /* clear settings */
    prev |= enable << 4;                                                                       /* set bool */
    res = a_pcf8551a_iic_write(handle, PCF8551A_REG_DEVICE_CTRL_1, (uint8_t *)&prev, 1);       /* set device ctrl 1 */
    if (res != 0)                                                                              /* check result */
    {
        handle->debug_print("pcf8551a: set device ctrl 1 failed.\n");                          /* set device ctrl 1 failed */
       
        return 1;                                                                              /* return error */
    }
    
    return 0;                                                                                  /* success return 0 */
}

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
uint8_t pcf8551a_get_boost(pcf8551a_handle_t *handle, pcf8551a_bool_t *enable)
{
    uint8_t res;
    uint8_t prev;
    
    if (handle == NULL)                                                                        /* check handle */
    {
        return 2;                                                                              /* return error */
    }
    if (handle->inited != 1)                                                                   /* check handle initialization */
    {
        return 3;                                                                              /* return error */
    }
    
    res = a_pcf8551a_iic_read(handle, PCF8551A_REG_DEVICE_CTRL_1, (uint8_t *)&prev, 1);        /* get device ctrl 1 */
    if (res != 0)                                                                              /* check result */
    {
        handle->debug_print("pcf8551a: get device ctrl 1 failed.\n");                          /* get device ctrl 1 failed */
       
        return 1;                                                                              /* return error */
    }
    *enable = (pcf8551a_bool_t)((prev >> 4) & 0x01);                                           /* set bool */
    
    return 0;                                                                                  /* success return 0 */
}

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
uint8_t pcf8551a_set_mux(pcf8551a_handle_t *handle, pcf8551a_mux_t mux)
{
    uint8_t res;
    uint8_t prev;
    
    if (handle == NULL)                                                                        /* check handle */
    {
        return 2;                                                                              /* return error */
    }
    if (handle->inited != 1)                                                                   /* check handle initialization */
    {
        return 3;                                                                              /* return error */
    }
    
    res = a_pcf8551a_iic_read(handle, PCF8551A_REG_DEVICE_CTRL_1, (uint8_t *)&prev, 1);        /* get device ctrl 1 */
    if (res != 0)                                                                              /* check result */
    {
        handle->debug_print("pcf8551a: get device ctrl 1 failed.\n");                          /* get device ctrl 1 failed */
       
        return 1;                                                                              /* return error */
    }
    prev &= ~(3 << 2);                                                                         /* clear settings */
    prev |= mux << 2;                                                                          /* set mux */
    res = a_pcf8551a_iic_write(handle, PCF8551A_REG_DEVICE_CTRL_1, (uint8_t *)&prev, 1);       /* set device ctrl 1 */
    if (res != 0)                                                                              /* check result */
    {
        handle->debug_print("pcf8551a: set device ctrl 1 failed.\n");                          /* set device ctrl 1 failed */
       
        return 1;                                                                              /* return error */
    }
    
    return 0;                                                                                  /* success return 0 */
}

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
uint8_t pcf8551a_get_mux(pcf8551a_handle_t *handle, pcf8551a_mux_t *mux)
{
    uint8_t res;
    uint8_t prev;
    
    if (handle == NULL)                                                                        /* check handle */
    {
        return 2;                                                                              /* return error */
    }
    if (handle->inited != 1)                                                                   /* check handle initialization */
    {
        return 3;                                                                              /* return error */
    }
    
    res = a_pcf8551a_iic_read(handle, PCF8551A_REG_DEVICE_CTRL_1, (uint8_t *)&prev, 1);        /* get device ctrl 1 */
    if (res != 0)                                                                              /* check result */
    {
        handle->debug_print("pcf8551a: get device ctrl 1 failed.\n");                          /* get device ctrl 1 failed */
       
        return 1;                                                                              /* return error */
    }
    *mux = (pcf8551a_mux_t)((prev >> 2) & 0x03);                                               /* set mux */
    
    return 0;                                                                                  /* success return 0 */
}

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
uint8_t pcf8551a_set_bias(pcf8551a_handle_t *handle, pcf8551a_bias_t bias)
{
    uint8_t res;
    uint8_t prev;
    
    if (handle == NULL)                                                                        /* check handle */
    {
        return 2;                                                                              /* return error */
    }
    if (handle->inited != 1)                                                                   /* check handle initialization */
    {
        return 3;                                                                              /* return error */
    }
    
    res = a_pcf8551a_iic_read(handle, PCF8551A_REG_DEVICE_CTRL_1, (uint8_t *)&prev, 1);        /* get device ctrl 1 */
    if (res != 0)                                                                              /* check result */
    {
        handle->debug_print("pcf8551a: get device ctrl 1 failed.\n");                          /* get device ctrl 1 failed */
       
        return 1;                                                                              /* return error */
    }
    prev &= ~(1 << 1);                                                                         /* clear settings */
    prev |= bias << 1;                                                                         /* set bias */
    res = a_pcf8551a_iic_write(handle, PCF8551A_REG_DEVICE_CTRL_1, (uint8_t *)&prev, 1);       /* set device ctrl 1 */
    if (res != 0)                                                                              /* check result */
    {
        handle->debug_print("pcf8551a: set device ctrl 1 failed.\n");                          /* set device ctrl 1 failed */
       
        return 1;                                                                              /* return error */
    }
    
    return 0;                                                                                  /* success return 0 */
}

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
uint8_t pcf8551a_get_bias(pcf8551a_handle_t *handle, pcf8551a_bias_t *bias)
{
    uint8_t res;
    uint8_t prev;
    
    if (handle == NULL)                                                                        /* check handle */
    {
        return 2;                                                                              /* return error */
    }
    if (handle->inited != 1)                                                                   /* check handle initialization */
    {
        return 3;                                                                              /* return error */
    }
    
    res = a_pcf8551a_iic_read(handle, PCF8551A_REG_DEVICE_CTRL_1, (uint8_t *)&prev, 1);        /* get device ctrl 1 */
    if (res != 0)                                                                              /* check result */
    {
        handle->debug_print("pcf8551a: get device ctrl 1 failed.\n");                          /* get device ctrl 1 failed */
       
        return 1;                                                                              /* return error */
    }
    *bias = (pcf8551a_bias_t)((prev >> 1) & 0x01);                                             /* set bias */
    
    return 0;                                                                                  /* success return 0 */
}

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
uint8_t pcf8551a_set_display(pcf8551a_handle_t *handle, pcf8551a_bool_t enable)
{
    uint8_t res;
    uint8_t prev;
    
    if (handle == NULL)                                                                        /* check handle */
    {
        return 2;                                                                              /* return error */
    }
    if (handle->inited != 1)                                                                   /* check handle initialization */
    {
        return 3;                                                                              /* return error */
    }
    
    res = a_pcf8551a_iic_read(handle, PCF8551A_REG_DEVICE_CTRL_1, (uint8_t *)&prev, 1);        /* get device ctrl 1 */
    if (res != 0)                                                                              /* check result */
    {
        handle->debug_print("pcf8551a: get device ctrl 1 failed.\n");                          /* get device ctrl 1 failed */
       
        return 1;                                                                              /* return error */
    }
    prev &= ~(1 << 0);                                                                         /* clear settings */
    prev |= enable << 0;                                                                       /* set bool */
    res = a_pcf8551a_iic_write(handle, PCF8551A_REG_DEVICE_CTRL_1, (uint8_t *)&prev, 1);       /* set device ctrl 1 */
    if (res != 0)                                                                              /* check result */
    {
        handle->debug_print("pcf8551a: set device ctrl 1 failed.\n");                          /* set device ctrl 1 failed */
       
        return 1;                                                                              /* return error */
    }
    
    return 0;                                                                                  /* success return 0 */
}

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
uint8_t pcf8551a_get_display(pcf8551a_handle_t *handle, pcf8551a_bool_t *enable)
{
    uint8_t res;
    uint8_t prev;
    
    if (handle == NULL)                                                                        /* check handle */
    {
        return 2;                                                                              /* return error */
    }
    if (handle->inited != 1)                                                                   /* check handle initialization */
    {
        return 3;                                                                              /* return error */
    }
    
    res = a_pcf8551a_iic_read(handle, PCF8551A_REG_DEVICE_CTRL_1, (uint8_t *)&prev, 1);        /* get device ctrl 1 */
    if (res != 0)                                                                              /* check result */
    {
        handle->debug_print("pcf8551a: get device ctrl 1 failed.\n");                          /* get device ctrl 1 failed */
       
        return 1;                                                                              /* return error */
    }
    *enable = (pcf8551a_bool_t)((prev >> 0) & 0x01);                                           /* set bool */
    
    return 0;                                                                                  /* success return 0 */
}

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
uint8_t pcf8551a_set_blink(pcf8551a_handle_t *handle, pcf8551a_blink_t blink)
{
    uint8_t res;
    uint8_t prev;
    
    if (handle == NULL)                                                                        /* check handle */
    {
        return 2;                                                                              /* return error */
    }
    if (handle->inited != 1)                                                                   /* check handle initialization */
    {
        return 3;                                                                              /* return error */
    }
    
    res = a_pcf8551a_iic_read(handle, PCF8551A_REG_DEVICE_CTRL_2, (uint8_t *)&prev, 1);        /* get device ctrl 2 */
    if (res != 0)                                                                              /* check result */
    {
        handle->debug_print("pcf8551a: get device ctrl 2 failed.\n");                          /* get device ctrl 2 failed */
       
        return 1;                                                                              /* return error */
    }
    prev &= ~(3 << 1);                                                                         /* clear settings */
    prev |= blink << 1;                                                                        /* set blink */
    res = a_pcf8551a_iic_write(handle, PCF8551A_REG_DEVICE_CTRL_2, (uint8_t *)&prev, 1);       /* set device ctrl 2 */
    if (res != 0)                                                                              /* check result */
    {
        handle->debug_print("pcf8551a: set device ctrl 2 failed.\n");                          /* set device ctrl 2 failed */
       
        return 1;                                                                              /* return error */
    }
    
    return 0;                                                                                  /* success return 0 */
}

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
uint8_t pcf8551a_get_blink(pcf8551a_handle_t *handle, pcf8551a_blink_t *blink)
{
    uint8_t res;
    uint8_t prev;
    
    if (handle == NULL)                                                                        /* check handle */
    {
        return 2;                                                                              /* return error */
    }
    if (handle->inited != 1)                                                                   /* check handle initialization */
    {
        return 3;                                                                              /* return error */
    }
    
    res = a_pcf8551a_iic_read(handle, PCF8551A_REG_DEVICE_CTRL_2, (uint8_t *)&prev, 1);        /* get device ctrl 2 */
    if (res != 0)                                                                              /* check result */
    {
        handle->debug_print("pcf8551a: get device ctrl 2 failed.\n");                          /* get device ctrl 2 failed */
       
        return 1;                                                                              /* return error */
    }
    *blink = (pcf8551a_blink_t)((prev >> 1) & 0x03);                                           /* set blink */
    
    return 0;                                                                                  /* success return 0 */
}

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
uint8_t pcf8551a_set_inversion(pcf8551a_handle_t *handle, pcf8551a_inversion_t inversion)
{
    uint8_t res;
    uint8_t prev;
    
    if (handle == NULL)                                                                        /* check handle */
    {
        return 2;                                                                              /* return error */
    }
    if (handle->inited != 1)                                                                   /* check handle initialization */
    {
        return 3;                                                                              /* return error */
    }
    
    res = a_pcf8551a_iic_read(handle, PCF8551A_REG_DEVICE_CTRL_2, (uint8_t *)&prev, 1);        /* get device ctrl 2 */
    if (res != 0)                                                                              /* check result */
    {
        handle->debug_print("pcf8551a: get device ctrl 2 failed.\n");                          /* get device ctrl 2 failed */
       
        return 1;                                                                              /* return error */
    }
    prev &= ~(1 << 0);                                                                         /* clear settings */
    prev |= inversion << 0;                                                                    /* set inversion */
    res = a_pcf8551a_iic_write(handle, PCF8551A_REG_DEVICE_CTRL_2, (uint8_t *)&prev, 1);       /* set device ctrl 2 */
    if (res != 0)                                                                              /* check result */
    {
        handle->debug_print("pcf8551a: set device ctrl 2 failed.\n");                          /* set device ctrl 2 failed */
       
        return 1;                                                                              /* return error */
    }
    
    return 0;                                                                                  /* success return 0 */
}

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
uint8_t pcf8551a_get_inversion(pcf8551a_handle_t *handle, pcf8551a_inversion_t *inversion)
{
    uint8_t res;
    uint8_t prev;
    
    if (handle == NULL)                                                                        /* check handle */
    {
        return 2;                                                                              /* return error */
    }
    if (handle->inited != 1)                                                                   /* check handle initialization */
    {
        return 3;                                                                              /* return error */
    }
    
    res = a_pcf8551a_iic_read(handle, PCF8551A_REG_DEVICE_CTRL_2, (uint8_t *)&prev, 1);        /* get device ctrl 2 */
    if (res != 0)                                                                              /* check result */
    {
        handle->debug_print("pcf8551a: get device ctrl 2 failed.\n");                          /* get device ctrl 2 failed */
       
        return 1;                                                                              /* return error */
    }
    *inversion = (pcf8551a_inversion_t)((prev >> 0) & 0x01);                                   /* set inversion */
    
    return 0;                                                                                  /* success return 0 */
}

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
uint8_t pcf8551a_write_seg(pcf8551a_handle_t *handle, uint8_t addr, uint8_t *seg, uint8_t len)
{
    uint8_t res;
    uint8_t prev;
    uint8_t i;
    
    if (handle == NULL)                                                                                  /* check handle */
    {
        return 2;                                                                                        /* return error */
    }
    if (handle->inited != 1)                                                                             /* check handle initialization */
    {
        return 3;                                                                                        /* return error */
    }
    if (addr + len > 36)                                                                                 /* check param */
    {
        handle->debug_print("pcf8551a: addr + len > 36.\n");                                             /* addr + len > 36 */
       
        return 4;                                                                                        /* return error */
    }
    
    for (i = 0; i < len; i++)                                                                            /* write all */
    {
        uint8_t addr_offset;
        uint8_t index_offset;
        
        addr_offset = (addr + i) / 8;                                                                    /* set address offset */
        index_offset = (addr + i) % 8;                                                                   /* set index offset */
        
        res = a_pcf8551a_iic_read(handle, PCF8551A_REG_COM0 + addr_offset, (uint8_t *)&prev, 1);         /* read com */
        if (res != 0)                                                                                    /* check result */
        {
            handle->debug_print("pcf8551a: read com failed.\n");                                         /* read com failed */
           
            return 1;                                                                                    /* return error */
        }
        prev &= ~(1 << index_offset);                                                                    /* clear data */
        prev |= ((seg[i] >> 0) & 0x01) << index_offset;                                                  /* set data */
        res = a_pcf8551a_iic_write(handle, PCF8551A_REG_COM0 + addr_offset, (uint8_t *)&prev, 1);        /* write com */
        if (res != 0)                                                                                    /* check result */
        {
            handle->debug_print("pcf8551a: write com failed.\n");                                        /* write com failed */
           
            return 1;                                                                                    /* return error */
        }
        
        res = a_pcf8551a_iic_read(handle, PCF8551A_REG_COM1 + addr_offset, (uint8_t *)&prev, 1);         /* read com */
        if (res != 0)                                                                                    /* check result */
        {
            handle->debug_print("pcf8551a: read com failed.\n");                                         /* read com failed */
           
            return 1;                                                                                    /* return error */
        }
        prev &= ~(1 << index_offset);                                                                    /* clear data */
        prev |= ((seg[i] >> 1) & 0x01) << index_offset;                                                  /* set data */
        res = a_pcf8551a_iic_write(handle, PCF8551A_REG_COM1 + addr_offset, (uint8_t *)&prev, 1);        /* write com */
        if (res != 0)                                                                                    /* check result */
        {
            handle->debug_print("pcf8551a: write com failed.\n");                                        /* write com failed */
           
            return 1;                                                                                    /* return error */
        }
        
        res = a_pcf8551a_iic_read(handle, PCF8551A_REG_COM2 + addr_offset, (uint8_t *)&prev, 1);         /* read com */
        if (res != 0)                                                                                    /* check result */
        {
            handle->debug_print("pcf8551a: read com failed.\n");                                         /* read com failed */
           
            return 1;                                                                                    /* return error */
        }
        prev &= ~(1 << index_offset);                                                                    /* clear data */
        prev |= ((seg[i] >> 2) & 0x01) << index_offset;                                                  /* set data */
        res = a_pcf8551a_iic_write(handle, PCF8551A_REG_COM2 + addr_offset, (uint8_t *)&prev, 1);        /* write com */
        if (res != 0)                                                                                    /* check result */
        {
            handle->debug_print("pcf8551a: write com failed.\n");                                        /* write com failed */
           
            return 1;                                                                                    /* return error */
        }
        
        res = a_pcf8551a_iic_read(handle, PCF8551A_REG_COM3 + addr_offset, (uint8_t *)&prev, 1);         /* read com */
        if (res != 0)                                                                                    /* check result */
        {
            handle->debug_print("pcf8551a: read com failed.\n");                                         /* read com failed */
           
            return 1;                                                                                    /* return error */
        }
        prev &= ~(1 << index_offset);                                                                    /* clear data */
        prev |= ((seg[i] >> 3) & 0x01) << index_offset;                                                  /* set data */
        res = a_pcf8551a_iic_write(handle, PCF8551A_REG_COM3 + addr_offset, (uint8_t *)&prev, 1);        /* write com */
        if (res != 0)                                                                                    /* check result */
        {
            handle->debug_print("pcf8551a: write com failed.\n");                                        /* write com failed */
           
            return 1;                                                                                    /* return error */
        }
    }
    
    return 0;                                                                                            /* success return 0 */
}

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
uint8_t pcf8551a_read_seg(pcf8551a_handle_t *handle, uint8_t addr, uint8_t *seg, uint8_t len)
{
    uint8_t res;
    uint8_t prev;
    uint8_t i;
    
    if (handle == NULL)                                                                                  /* check handle */
    {
        return 2;                                                                                        /* return error */
    }
    if (handle->inited != 1)                                                                             /* check handle initialization */
    {
        return 3;                                                                                        /* return error */
    }
    if (addr + len > 36)                                                                                 /* check param */
    {
        handle->debug_print("pcf8551a: addr + len > 36.\n");                                             /* addr + len > 36 */
       
        return 4;                                                                                        /* return error */
    }
    
    memset(seg, 0, sizeof(uint8_t) * len);                                                               /* init all 0 */
    for (i = 0; i < len; i++)                                                                            /* read all */
    {
        uint8_t addr_offset;
        uint8_t index_offset;
        
        addr_offset = (addr + i) / 8;                                                                    /* set address offset */
        index_offset = (addr + i) % 8;                                                                   /* set index offset */
        
        res = a_pcf8551a_iic_read(handle, PCF8551A_REG_COM0 + addr_offset, (uint8_t *)&prev, 1);         /* read com */
        if (res != 0)                                                                                    /* check result */
        {
            handle->debug_print("pcf8551a: read com failed.\n");                                         /* read com failed */
           
            return 1;                                                                                    /* return error */
        }
        seg[i] |= ((prev >> index_offset) & 0x01) << 0;                                                  /* set data */

        res = a_pcf8551a_iic_read(handle, PCF8551A_REG_COM1 + addr_offset, (uint8_t *)&prev, 1);         /* read com */
        if (res != 0)                                                                                    /* check result */
        {
            handle->debug_print("pcf8551a: read com failed.\n");                                         /* read com failed */
           
            return 1;                                                                                    /* return error */
        }
        seg[i] |= ((prev >> index_offset) & 0x01) << 1;                                                  /* set data */
        
        res = a_pcf8551a_iic_read(handle, PCF8551A_REG_COM2 + addr_offset, (uint8_t *)&prev, 1);         /* read com */
        if (res != 0)                                                                                    /* check result */
        {
            handle->debug_print("pcf8551a: read com failed.\n");                                         /* read com failed */
           
            return 1;                                                                                    /* return error */
        }
        seg[i] |= ((prev >> index_offset) & 0x01) << 2;                                                  /* set data */
        
        res = a_pcf8551a_iic_read(handle, PCF8551A_REG_COM3 + addr_offset, (uint8_t *)&prev, 1);         /* read com */
        if (res != 0)                                                                                    /* check result */
        {
            handle->debug_print("pcf8551a: read com failed.\n");                                         /* read com failed */
           
            return 1;                                                                                    /* return error */
        }
        seg[i] |= ((prev >> index_offset) & 0x01) << 3;                                                  /* set data */
    }
    
    return 0;                                                                                            /* success return 0 */
}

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
uint8_t pcf8551a_clear(pcf8551a_handle_t *handle)
{
    uint8_t res;
    uint8_t data[20];
    
    if (handle == NULL)                                                     /* check handle */
    {
        return 2;                                                           /* return error */
    }
    if (handle->inited != 1)                                                /* check handle initialization */
    {
        return 3;                                                           /* return error */
    }
    
    memset(data, 0, sizeof(uint8_t) * 20);                                  /* clear all */
    res = a_pcf8551a_iic_write(handle, PCF8551A_REG_COM0, data, 20);        /* write com */
    if (res != 0)                                                           /* check result */
    {
        handle->debug_print("pcf8551a: write com failed.\n");               /* write com failed */
       
        return 1;                                                           /* return error */
    }
    
    return 0;                                                               /* success return 0 */
}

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
uint8_t pcf8551a_write_all_ram(pcf8551a_handle_t *handle, uint8_t data[20])
{
    uint8_t res;
    
    if (handle == NULL)                                                     /* check handle */
    {
        return 2;                                                           /* return error */
    }
    if (handle->inited != 1)                                                /* check handle initialization */
    {
        return 3;                                                           /* return error */
    }
    
    res = a_pcf8551a_iic_write(handle, PCF8551A_REG_COM0, data, 20);        /* write com */
    if (res != 0)                                                           /* check result */
    {
        handle->debug_print("pcf8551a: write com failed.\n");               /* write com failed */
       
        return 1;                                                           /* return error */
    }
    
    return 0;                                                               /* success return 0 */
}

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
uint8_t pcf8551a_read_all_ram(pcf8551a_handle_t *handle, uint8_t data[20])
{
    uint8_t res;
    
    if (handle == NULL)                                                    /* check handle */
    {
        return 2;                                                          /* return error */
    }
    if (handle->inited != 1)                                               /* check handle initialization */
    {
        return 3;                                                          /* return error */
    }
    
    res = a_pcf8551a_iic_read(handle, PCF8551A_REG_COM0, data, 20);        /* read com */
    if (res != 0)                                                          /* check result */
    {
        handle->debug_print("pcf8551a: read com failed.\n");               /* read com failed */
       
        return 1;                                                          /* return error */
    }
    
    return 0;                                                              /* success return 0 */
}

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
uint8_t pcf8551a_set_reg(pcf8551a_handle_t *handle, uint8_t reg, uint8_t *buf, uint16_t len)
{
    if (handle == NULL)                                          /* check handle */
    {
        return 2;                                                /* return error */
    }
    if (handle->inited != 1)                                     /* check handle initialization */
    {
        return 3;                                                /* return error */
    }
    
    if (a_pcf8551a_iic_write(handle, reg, buf, len) != 0)        /* write data */
    {
        return 1;                                                /* return error */
    }
    
    return 0;                                                    /* success return 0 */
}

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
uint8_t pcf8551a_get_reg(pcf8551a_handle_t *handle, uint8_t reg, uint8_t *buf, uint16_t len)
{
    if (handle == NULL)                                         /* check handle */
    {
        return 2;                                               /* return error */
    }
    if (handle->inited != 1)                                    /* check handle initialization */
    {
        return 3;                                               /* return error */
    }
    
    if (a_pcf8551a_iic_read(handle, reg, buf, len) != 0)        /* read data */
    {
        return 1;                                               /* return error */
    }
    
    return 0;                                                   /* success return 0 */
}

/**
 * @brief      get chip's information
 * @param[out] *info pointer to a pcf8551a info structure
 * @return     status code
 *             - 0 success
 *             - 2 handle is NULL
 * @note       none
 */
uint8_t pcf8551a_info(pcf8551a_info_t *info)
{
    if (info == NULL)                                               /* check handle */
    {
        return 2;                                                   /* return error */
    }
    
    memset(info, 0, sizeof(pcf8551a_info_t));                       /* initialize pcf8551a info structure */
    strncpy(info->chip_name, CHIP_NAME, 32);                        /* copy chip name */
    strncpy(info->manufacturer_name, MANUFACTURER_NAME, 32);        /* copy manufacturer name */
    strncpy(info->interface, "IIC", 8);                             /* copy interface name */
    info->supply_voltage_min_v = SUPPLY_VOLTAGE_MIN;                /* set minimal supply voltage */
    info->supply_voltage_max_v = SUPPLY_VOLTAGE_MAX;                /* set maximum supply voltage */
    info->max_current_ma = MAX_CURRENT;                             /* set maximum current */
    info->temperature_max = TEMPERATURE_MAX;                        /* set minimal temperature */
    info->temperature_min = TEMPERATURE_MIN;                        /* set maximum temperature */
    info->driver_version = DRIVER_VERSION;                          /* set driver version */
    
    return 0;                                                       /* success return 0 */
}
