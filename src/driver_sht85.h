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
 * @file      driver_sht85.h
 * @brief     driver sht85 header file
 * @version   1.0.0
 * @author    Shifeng Li
 * @date      2025-11-03
 *
 * <h3>history</h3>
 * <table>
 * <tr><th>Date        <th>Version  <th>Author      <th>Description
 * <tr><td>2025/11/03  <td>1.0      <td>Shifeng Li  <td>first upload
 * </table>
 */

#ifndef DRIVER_SHT85_H
#define DRIVER_SHT85_H

#include <stdio.h>
#include <stdint.h>
#include <string.h>

#ifdef __cplusplus
extern "C"{
#endif

/**
 * @defgroup sht85_driver sht85 driver function
 * @brief    sht85 driver modules
 * @{
 */

/**
 * @addtogroup sht85_base_driver
 * @{
 */

/**
 * @brief sht85 bool enumeration definition
 */
typedef enum
{
    SHT85_BOOL_FALSE = 0x00,        /**< disable function */
    SHT85_BOOL_TRUE  = 0x01,        /**< enable function */
} sht85_bool_t;

/**
 * @brief sht85 rate enumeration definition
 */
typedef enum
{
    SHT85_RATE_0P5HZ = 0x20,        /**< 0.5Hz sample rate */
    SHT85_RATE_1HZ   = 0x21,        /**< 1Hz sample rate */
    SHT85_RATE_2HZ   = 0x22,        /**< 2Hz sample rate */
    SHT85_RATE_4HZ   = 0x23,        /**< 4Hz sample rate */
    SHT85_RATE_10HZ  = 0x27,        /**< 10Hz sample rate */
} sht85_rate_t;

/**
 * @brief sht85 repeatability enumeration definition
 */
typedef enum  
{
    SHT85_REPEATABILITY_HIGH   = 0x00,        /**< high repeatability */
    SHT85_REPEATABILITY_MEDIUM = 0x01,        /**< medium repeatability */
    SHT85_REPEATABILITY_LOW    = 0x02,        /**< low repeatability */
} sht85_repeatability_t;

/**
 * @brief sht85 status enumeration definition
 */
typedef enum  
{
    SHT85_STATUS_ALERT_PENDING_STATUS = (1 << 15),        /**< alert pending status */
    SHT85_STATUS_HEATER_ON            = (1 << 13),        /**< heater on */
    SHT85_STATUS_HUMIDITY_ALERT       = (1 << 11),        /**< humidity alert */
    SHT85_STATUS_TEMPERATURE_ALERT    = (1 << 10),        /**< temperature alert */
    SHT85_STATUS_SYSTEM_RESET         = (1 << 4),         /**< system reset */
    SHT85_STATUS_COMMAND_STATUS       = (1 << 1),         /**< command status */
    SHT85_STATUS_CHECKSUM_STATUS      = (1 << 0),         /**< checksum status */
} sht85_status_t;

/**
 * @brief sht85 handle structure definition
 */
typedef struct sht85_handle_s
{
    uint8_t (*iic_init)(void);                                                                     /**< point to an iic_init function address */
    uint8_t (*iic_deinit)(void);                                                                   /**< point to an iic_deinit function address */
    uint8_t (*iic_write_address16)(uint8_t addr, uint16_t reg, uint8_t *buf, uint16_t len);        /**< point to an iic_write_address16 function address */
    uint8_t (*iic_read_address16)(uint8_t addr, uint16_t reg, uint8_t *buf, uint16_t len);         /**< point to an iic_read_address16 function address */
    void (*receive_callback)(uint16_t type);                                                       /**< point to a receive_callback function address */
    void (*delay_ms)(uint32_t ms);                                                                 /**< point to a delay_ms function address */
    void (*debug_print)(const char *const fmt, ...);                                               /**< point to a debug_print function address */
    uint8_t repeatability;                                                                         /**< repeatability value */
    uint8_t inited;                                                                                /**< inited flag */
} sht85_handle_t;

/**
 * @brief sht85 information structure definition
 */
typedef struct sht85_info_s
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
} sht85_info_t;

/**
 * @}
 */

/**
 * @defgroup sht85_link_driver sht85 link driver function
 * @brief    sht85 link driver modules
 * @ingroup  sht85_driver
 * @{
 */

/**
 * @brief     initialize sht85_handle_t structure
 * @param[in] HANDLE pointer to a sht85 handle structure
 * @param[in] STRUCTURE sht85_handle_t
 * @note      none
 */
#define DRIVER_SHT85_LINK_INIT(HANDLE, STRUCTURE)            memset(HANDLE, 0, sizeof(STRUCTURE))

/**
 * @brief     link iic_init function
 * @param[in] HANDLE pointer to a sht85 handle structure
 * @param[in] FUC pointer to an iic_init function address
 * @note      none
 */
#define DRIVER_SHT85_LINK_IIC_INIT(HANDLE, FUC)              (HANDLE)->iic_init = FUC

/**
 * @brief     link iic_deinit function
 * @param[in] HANDLE pointer to a sht85 handle structure
 * @param[in] FUC pointer to an iic_deinit function address
 * @note      none
 */
#define DRIVER_SHT85_LINK_IIC_DEINIT(HANDLE, FUC)            (HANDLE)->iic_deinit = FUC

/**
 * @brief     link iic_read_address16 function
 * @param[in] HANDLE pointer to a sht85 handle structure
 * @param[in] FUC pointer to an iic_read_address16 function address
 * @note      none
 */
#define DRIVER_SHT85_LINK_IIC_READ_ADDRESS16(HANDLE, FUC)    (HANDLE)->iic_read_address16 = FUC

/**
 * @brief     link iic_write_address16 function
 * @param[in] HANDLE pointer to a sht85 handle structure
 * @param[in] FUC pointer to an iic_write_address16 function address
 * @note      none
 */
#define DRIVER_SHT85_LINK_IIC_WRITE_ADDRESS16(HANDLE, FUC)   (HANDLE)->iic_write_address16 = FUC

/**
 * @brief     link delay_ms function
 * @param[in] HANDLE pointer to a sht85 handle structure
 * @param[in] FUC pointer to a delay_ms function address
 * @note      none
 */
#define DRIVER_SHT85_LINK_DELAY_MS(HANDLE, FUC)              (HANDLE)->delay_ms = FUC

/**
 * @brief     link debug_print function
 * @param[in] HANDLE pointer to a sht85 handle structure
 * @param[in] FUC pointer to a debug_print function address
 * @note      none
 */
#define DRIVER_SHT85_LINK_DEBUG_PRINT(HANDLE, FUC)           (HANDLE)->debug_print = FUC

/**
 * @brief     link receive_callback function
 * @param[in] HANDLE pointer to a sht85 handle structure
 * @param[in] FUC pointer to a receive_callback function address
 * @note      none
 */
#define DRIVER_SHT85_LINK_RECEIVE_CALLBACK(HANDLE, FUC)      (HANDLE)->receive_callback = FUC

/**
 * @}
 */

/**
 * @defgroup sht85_base_driver sht85 base driver function
 * @brief    sht85 base driver modules
 * @ingroup  sht85_driver
 * @{
 */

/**
 * @brief      get chip's information
 * @param[out] *info pointer to a sht85 info structure
 * @return     status code
 *             - 0 success
 *             - 2 handle is NULL
 * @note       none
 */
uint8_t sht85_info(sht85_info_t *info);

/**
 * @brief     initialize the chip
 * @param[in] *handle pointer to a sht85 handle structure
 * @return    status code
 *            - 0 success
 *            - 1 iic initialization failed
 *            - 2 handle is NULL
 *            - 3 linked functions is NULL
 * @note      none
 */
uint8_t sht85_init(sht85_handle_t *handle);

/**
 * @brief     close the chip
 * @param[in] *handle pointer to a sht85 handle structure
 * @return    status code
 *            - 0 success
 *            - 1 iic deinit failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t sht85_deinit(sht85_handle_t *handle);

/**
 * @brief      read data once
 * @param[in]  *handle pointer to a sht85 handle structure
 * @param[out] *temperature_raw pointer to a raw temperature buffer
 * @param[out] *temperature_s pointer to a converted temperature buffer
 * @param[out] *humidity_raw pointer to a raw humidity buffer
 * @param[out] *humidity_s pointer to a converted humidity buffer
 * @return     status code
 *             - 0 success
 *             - 1 single read failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t sht85_single_read(sht85_handle_t *handle,
                          uint16_t *temperature_raw, float *temperature_s,
                          uint16_t *humidity_raw, float *humidity_s);

/**
 * @brief     start reading
 * @param[in] *handle pointer to a sht85 handle structure
 * @param[in] rate sample rate
 * @return    status code
 *            - 0 success
 *            - 1 start continuous read failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t sht85_start_continuous_read(sht85_handle_t *handle, sht85_rate_t rate);

/**
 * @brief     stop reading
 * @param[in] *handle pointer to a sht85 handle structure
 * @return    status code
 *            - 0 success
 *            - 1 stop continuous read failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t sht85_stop_continuous_read(sht85_handle_t *handle);

/**
 * @brief      read data continuously
 * @param[in]  *handle pointer to a sht85 handle structure
 * @param[out] *temperature_raw pointer to a raw temperature buffer
 * @param[out] *temperature_s pointer to a converted temperature buffer
 * @param[out] *humidity_raw pointer to a raw humidity buffer
 * @param[out] *humidity_s pointer to a converted humidity buffer
 * @return     status code
 *             - 0 success
 *             - 1 continuous read failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t sht85_continuous_read(sht85_handle_t *handle, 
                              uint16_t *temperature_raw, float *temperature_s, 
                              uint16_t *humidity_raw, float *humidity_s);

/**
 * @brief      get the current status
 * @param[in]  *handle pointer to a sht85 handle structure
 * @param[out] *status pointer to a status buffer
 * @return     status code
 *             - 0 success
 *             - 1 get status failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t sht85_get_status(sht85_handle_t *handle, uint16_t *status);

/**
 * @brief     clear the current status
 * @param[in] *handle pointer to a sht85 handle structure
 * @return    status code
 *            - 0 success
 *            - 1 clear status failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t sht85_clear_status(sht85_handle_t *handle);

/**
 * @brief     set the measurement repeatability
 * @param[in] *handle pointer to a sht85 handle structure
 * @param[in] repeatability measurement repeatability
 * @return    status code
 *            - 0 success
 *            - 1 set repeatability failed
 *            - 2 handle is NULL
 * @note      none
 */
uint8_t sht85_set_repeatability(sht85_handle_t *handle, sht85_repeatability_t repeatability);

/**
 * @brief      get the measurement repeatability
 * @param[in]  *handle pointer to a sht85 handle structure
 * @param[out] *repeatability pointer to a measurement repeatability buffer
 * @return     status code
 *             - 0 success
 *             - 1 get repeatability failed
 *             - 2 handle is NULL
 * @note       none
 */
uint8_t sht85_get_repeatability(sht85_handle_t *handle, sht85_repeatability_t *repeatability);

/**
 * @brief     set the chip art
 * @param[in] *handle pointer to a sht85 handle structure
 * @return    status code
 *            - 0 success
 *            - 1 set art failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t sht85_set_art(sht85_handle_t *handle);

/**
 * @brief     soft reset the chip
 * @param[in] *handle pointer to a sht85 handle structure
 * @return    status code
 *            - 0 success
 *            - 1 soft reset failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t sht85_soft_reset(sht85_handle_t *handle);

/**
 * @brief     enable or disable the chip heater
 * @param[in] *handle pointer to a sht85 handle structure
 * @param[in] enable bool value
 * @return    status code
 *            - 0 success
 *            - 1 set heater failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t sht85_set_heater(sht85_handle_t *handle, sht85_bool_t enable);

/**
 * @brief      get serial number
 * @param[in]  *handle pointer to a sht85 handle structure
 * @param[out] *sn pointer to a serial number buffer
 * @return     status code
 *             - 0 success
 *             - 1 get serial number failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t sht85_get_serial_number(sht85_handle_t *handle, uint8_t sn[4]);

/**
 * @}
 */

/**
 * @defgroup sht85_extend_driver sht85 extend driver function
 * @brief    sht85 extend driver modules
 * @ingroup  sht85_driver
 * @{
 */

/**
 * @brief     set the chip register
 * @param[in] *handle pointer to a sht85 handle structure
 * @param[in] command chip command
 * @return    status code
 *            - 0 success
 *            - 1 write failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t sht85_set_reg(sht85_handle_t *handle, uint16_t command);

/**
 * @brief      get the chip register
 * @param[in]  *handle pointer to a sht85 handle structure
 * @param[in]  command chip command
 * @param[out] *buf pointer to data buffer
 * @param[in]  len data length
 * @return     status code
 *             - 0 success
 *             - 1 read failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t sht85_get_reg(sht85_handle_t *handle, uint16_t command, uint8_t *buf, uint16_t len);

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
