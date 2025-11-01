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
 * @file      driver_sht85_register_test.c
 * @brief     driver sht85 register test source file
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
 
#include "driver_sht85_register_test.h"
#include <stdlib.h>

static sht85_handle_t gs_handle;        /**< sht85 handle */

/**
 * @brief  register test
 * @return status code
 *         - 0 success
 *         - 1 test failed
 * @note   none
 */
uint8_t sht85_register_test(void)
{
    uint8_t res;
    uint16_t status;
    uint8_t sn[4];
    sht85_info_t info;
    sht85_repeatability_t repeatability;
    
    /* link functions */
    DRIVER_SHT85_LINK_INIT(&gs_handle, sht85_handle_t);
    DRIVER_SHT85_LINK_IIC_INIT(&gs_handle, sht85_interface_iic_init);
    DRIVER_SHT85_LINK_IIC_DEINIT(&gs_handle, sht85_interface_iic_deinit);
    DRIVER_SHT85_LINK_IIC_READ_ADDRESS16(&gs_handle, sht85_interface_iic_read_address16);
    DRIVER_SHT85_LINK_IIC_WRITE_ADDRESS16(&gs_handle, sht85_interface_iic_write_address16);
    DRIVER_SHT85_LINK_DELAY_MS(&gs_handle, sht85_interface_delay_ms);
    DRIVER_SHT85_LINK_DEBUG_PRINT(&gs_handle, sht85_interface_debug_print);
    
    /* sht85 info */
    res = sht85_info(&info);
    if (res != 0)
    {
        sht85_interface_debug_print("sht85: get info failed.\n");
       
        return 1;
    }
    else
    {
        /* print chip information */
        sht85_interface_debug_print("sht85: chip is %s.\n", info.chip_name);
        sht85_interface_debug_print("sht85: manufacturer is %s.\n", info.manufacturer_name);
        sht85_interface_debug_print("sht85: interface is %s.\n", info.interface);
        sht85_interface_debug_print("sht85: driver version is %d.%d.\n", info.driver_version / 1000, (info.driver_version % 1000) / 100);
        sht85_interface_debug_print("sht85: min supply voltage is %0.1fV.\n", info.supply_voltage_min_v);
        sht85_interface_debug_print("sht85: max supply voltage is %0.1fV.\n", info.supply_voltage_max_v);
        sht85_interface_debug_print("sht85: max current is %0.2fmA.\n", info.max_current_ma);
        sht85_interface_debug_print("sht85: max temperature is %0.1fC.\n", info.temperature_max);
        sht85_interface_debug_print("sht85: min temperature is %0.1fC.\n", info.temperature_min);
    }
    
    /* start register test */
    sht85_interface_debug_print("sht85: start register test.\n");
    
    /* sht85 init */
    res = sht85_init(&gs_handle);
    if (res != 0)
    {
        sht85_interface_debug_print("sht85: init failed.\n");
       
        return 1;
    }
    
    /* wait 10 ms */
    sht85_interface_delay_ms(10);
    
    /* sht85_set_repeatability/sht85_get_repeatability test */
    sht85_interface_debug_print("sht85: sht85_set_repeatability/sht85_get_repeatability test.\n");
    
    /* set high */
    res = sht85_set_repeatability(&gs_handle, SHT85_REPEATABILITY_HIGH);
    if (res != 0)
    {
        sht85_interface_debug_print("sht85: set repeatability failed.\n");
        (void)sht85_deinit(&gs_handle);
       
        return 1;
    }
    sht85_interface_debug_print("sht85: set repeatability high.\n");
    res = sht85_get_repeatability(&gs_handle, &repeatability);
    if (res != 0)
    {
        sht85_interface_debug_print("sht85: get repeatability failed.\n");
        (void)sht85_deinit(&gs_handle);
       
        return 1;
    }
    sht85_interface_debug_print("sht85: check repeatability pin %s.\n", (SHT85_REPEATABILITY_HIGH == repeatability) ? "ok" : "error");
    
    /* set medium */
    res = sht85_set_repeatability(&gs_handle, SHT85_REPEATABILITY_MEDIUM);
    if (res != 0)
    {
        sht85_interface_debug_print("sht85: set repeatability failed.\n");
        (void)sht85_deinit(&gs_handle);
       
        return 1;
    }
    sht85_interface_debug_print("sht85: set repeatability medium.\n");
    res = sht85_get_repeatability(&gs_handle, &repeatability);
    if (res != 0)
    {
        sht85_interface_debug_print("sht85: get repeatability failed.\n");
        (void)sht85_deinit(&gs_handle);
       
        return 1;
    }
    sht85_interface_debug_print("sht85: check repeatability pin %s.\n", (SHT85_REPEATABILITY_MEDIUM == repeatability) ? "ok" : "error");
    
    /* set low */
    res = sht85_set_repeatability(&gs_handle, SHT85_REPEATABILITY_LOW);
    if (res != 0)
    {
        sht85_interface_debug_print("sht85: set repeatability failed.\n");
        (void)sht85_deinit(&gs_handle);
       
        return 1;
    }
    sht85_interface_debug_print("sht85: set repeatability low.\n");
    res = sht85_get_repeatability(&gs_handle, &repeatability);
    if (res != 0)
    {
        sht85_interface_debug_print("sht85: get repeatability failed.\n");
        (void)sht85_deinit(&gs_handle);
       
        return 1;
    }
    sht85_interface_debug_print("sht85: check repeatability pin %s.\n", (SHT85_REPEATABILITY_LOW == repeatability) ? "ok" : "error");
    
    /* set art test */
    sht85_interface_debug_print("sht85: set art test.\n");
    res = sht85_set_art(&gs_handle);
    if (res != 0)
    {
        sht85_interface_debug_print("sht85: set art failed.\n");
        (void)sht85_deinit(&gs_handle);
       
        return 1;
    }
    
    /* wait 10 ms */
    sht85_interface_delay_ms(10);
    sht85_interface_debug_print("sht85: check art %s.\n", (res == 0) ? "ok" : "error");
    
    /* sht85_set_heater test*/
    sht85_interface_debug_print("sht85: set heater test.\n");
    
    /* enable heater */
    res = sht85_set_heater(&gs_handle, SHT85_BOOL_TRUE);
    if (res != 0)
    {
        sht85_interface_debug_print("sht85: set heater failed.\n");
        (void)sht85_deinit(&gs_handle);
       
        return 1;
    }
    
    /* wait 10 ms */
    sht85_interface_delay_ms(10);
    sht85_interface_debug_print("sht85: enable heater.\n");
    sht85_interface_debug_print("sht85: check heater %s.\n", (res == 0) ? "ok" : "error");
    
    /* disable heater */
    res = sht85_set_heater(&gs_handle, SHT85_BOOL_FALSE);
    if (res != 0)
    {
        sht85_interface_debug_print("sht85: set heater failed.\n");
        (void)sht85_deinit(&gs_handle);
       
        return 1;
    }
    
    /* wait 10 ms */
    sht85_interface_delay_ms(10);
    sht85_interface_debug_print("sht85: disable heater.\n");
    sht85_interface_debug_print("sht85: check heater %s.\n", (res == 0) ? "ok" : "error");
    
    /* get_status test*/
    sht85_interface_debug_print("sht85: sht85_get_status test.\n");
    res = sht85_get_status(&gs_handle, (uint16_t *)&status);
    if (res != 0)
    {
        sht85_interface_debug_print("sht85: get status failed.\n");
        (void)sht85_deinit(&gs_handle);
       
        return 1;
    }
    
    /* wait 10 ms */
    sht85_interface_delay_ms(10);
    sht85_interface_debug_print("sht85: check status 0x%02X.\n", status);
    
    /* clear_status test*/
    sht85_interface_debug_print("sht85: sht85_clear_status test.\n");
    res = sht85_clear_status(&gs_handle);
    if (res != 0)
    {
        sht85_interface_debug_print("sht85: clear status failed.\n");
        (void)sht85_deinit(&gs_handle);
       
        return 1;
    }
    
    /* wait 10 ms */
    sht85_interface_delay_ms(10);
    sht85_interface_debug_print("sht85: check clear status %s.\n", (res == 0) ? "ok" : "error");
    
    /* sht85_get_serial_number test*/
    sht85_interface_debug_print("sht85: sht85_get_serial_number test.\n");
    
    /* get serial number */
    res = sht85_get_serial_number(&gs_handle, sn);
    if (res != 0)
    {
        sht85_interface_debug_print("sht85: get serial number failed.\n");
        (void)sht85_deinit(&gs_handle);
       
        return 1;
    }
    sht85_interface_debug_print("sht85: serial number is 0x%02X 0x%02X 0x%02X 0x%02X.\n", sn[0], sn[1], sn[2], sn[3]);
    
    /* finish register test */
    sht85_interface_debug_print("sht85: finish register test.\n");
    (void)sht85_deinit(&gs_handle);
    
    return 0;
}
