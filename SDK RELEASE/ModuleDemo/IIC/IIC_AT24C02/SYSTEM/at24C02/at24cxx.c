/**
 * @file    at24cxx.c
 * @brief   AT24Cxx I2C EEPROM driver implementation for MH2030B example.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 */

#include "at24cxx.h"

static uint8_t s_eeprom_addr = AT24CXX_HW_ADDR;

static uint32_t wait_flag(uint32_t flag)
{
    uint32_t timeout = AT24CXX_LONG_TIMEOUT;
    while (!i2c_flag_get(AT24CXX_I2C, flag)) {
        if (timeout-- == 0UL) {
            return AT24CXX_FAIL;
        }
    }
    return AT24CXX_OK;
}

void at24cxx_init(void)
{
    gpio_cfg_t gpio;
    i2c_cfg_t  i2c;

    i2c_deinit(AT24CXX_I2C);
    rcc_ahb_clock_enable(AT24CXX_GPIO_CLK);
    rcc_apb1_clock_enable(AT24CXX_I2C_CLK);

    gpio_af_set(AT24CXX_GPIO, AT24CXX_SCL_PIN | AT24CXX_SDA_PIN, AT24CXX_AF);

    gpio_cfg_default(&gpio);
    gpio.pins  = AT24CXX_SCL_PIN | AT24CXX_SDA_PIN;
    gpio.mode  = GPIO_MODE_AF;
    gpio.otype = GPIO_OTYPE_OD;
    gpio.speed = GPIO_SPEED_HIGH;
    gpio.pull  = GPIO_PULL_NONE;
    gpio_init(AT24CXX_GPIO, &gpio);

    i2c_cfg_default(&i2c);
    i2c.timing         = 0x30E32E44UL;
    i2c.analog_filter  = true;
    i2c.digital_filter = 0U;
    i2c.mode           = I2C_MODE_I2C;
    i2c.own_addr1      = 0U;
    i2c.addr_mode      = I2C_ADDR_7BIT;
    i2c.ack_enable     = true;
    i2c_init(AT24CXX_I2C, &i2c);

    rcc_i2c1_clock_source_set(RCC_I2C1_CLK_SYSCLK);
    i2c_enable(AT24CXX_I2C);
    s_eeprom_addr = AT24CXX_HW_ADDR;
}

static uint32_t at24cxx_wait_standby(void)
{
    uint32_t trials = 0UL;

    i2c_transfer_config(AT24CXX_I2C, s_eeprom_addr, 0U, I2C_END_AUTO, I2C_REQ_NONE);

    do {
        volatile uint32_t timeout = AT24CXX_FLAG_TIMEOUT;
        i2c_flag_clear(AT24CXX_I2C, I2C_FLAG_NACKF | I2C_FLAG_STOPF);
        i2c_start_generate(AT24CXX_I2C);
        while (timeout-- != 0UL) {
        }
        if (trials++ >= AT24CXX_MAX_TRIALS) {
            return AT24CXX_FAIL;
        }
    } while (i2c_flag_get(AT24CXX_I2C, I2C_FLAG_NACKF));

    i2c_flag_clear(AT24CXX_I2C, I2C_FLAG_STOPF);
    return AT24CXX_OK;
}

static uint32_t at24cxx_write_page(const uint8_t *buf, uint16_t write_addr, uint8_t len)
{
    uint8_t i;

    i2c_transfer_config(AT24CXX_I2C, s_eeprom_addr, 1U, I2C_END_RELOAD, I2C_REQ_START_WRITE);
    if (wait_flag(I2C_FLAG_TXIS) != AT24CXX_OK) {
        return AT24CXX_FAIL;
    }

    i2c_data_send(AT24CXX_I2C, (uint8_t)(write_addr & 0x00FFU));
    if (wait_flag(I2C_FLAG_TCR) != AT24CXX_OK) {
        return AT24CXX_FAIL;
    }

    i2c_transfer_config(AT24CXX_I2C, s_eeprom_addr, len, I2C_END_AUTO, I2C_REQ_NONE);
    for (i = 0U; i < len; i++) {
        if (wait_flag(I2C_FLAG_TXIS) != AT24CXX_OK) {
            return AT24CXX_FAIL;
        }
        i2c_data_send(AT24CXX_I2C, buf[i]);
    }

    if (wait_flag(I2C_FLAG_STOPF) != AT24CXX_OK) {
        return AT24CXX_FAIL;
    }
    i2c_flag_clear(AT24CXX_I2C, I2C_FLAG_STOPF);
    return AT24CXX_OK;
}

void at24cxx_write_buffer(const uint8_t *buf, uint16_t write_addr, uint16_t len)
{
    while (len > 0U) {
        uint16_t page_rem = (uint16_t)(AT24CXX_PAGESIZE - (write_addr % AT24CXX_PAGESIZE));
        uint8_t  chunk    = (uint8_t)((len < page_rem) ? len : page_rem);

        (void)at24cxx_write_page(buf, write_addr, chunk);
        (void)at24cxx_wait_standby();

        buf += chunk;
        write_addr = (uint16_t)(write_addr + chunk);
        len        = (uint16_t)(len - chunk);
    }
}

uint32_t at24cxx_read_buffer(uint8_t *buf, uint16_t read_addr, uint16_t *len)
{
    uint16_t remaining = *len;
    bool     first     = true;

    i2c_transfer_config(AT24CXX_I2C, s_eeprom_addr, 1U, I2C_END_SOFT, I2C_REQ_START_WRITE);
    if (wait_flag(I2C_FLAG_TXIS) != AT24CXX_OK) {
        return AT24CXX_FAIL;
    }

    i2c_data_send(AT24CXX_I2C, (uint8_t)(read_addr & 0x00FFU));
    if (wait_flag(I2C_FLAG_TC) != AT24CXX_OK) {
        return AT24CXX_FAIL;
    }

    while (remaining > 0U) {
        uint8_t        chunk    = (remaining > 255U) ? 255U : (uint8_t)remaining;
        i2c_end_mode_t end_mode = (remaining > 255U) ? I2C_END_RELOAD : I2C_END_AUTO;
        i2c_req_t      req      = first ? I2C_REQ_START_READ : I2C_REQ_NONE;
        uint8_t        i;

        if (!first) {
            if (wait_flag(I2C_FLAG_TCR) != AT24CXX_OK) {
                return AT24CXX_FAIL;
            }
        }

        i2c_transfer_config(AT24CXX_I2C, s_eeprom_addr, chunk, end_mode, req);
        first = false;

        for (i = 0U; i < chunk; i++) {
            if (wait_flag(I2C_FLAG_RXNE) != AT24CXX_OK) {
                return AT24CXX_FAIL;
            }
            *buf++ = i2c_data_recv(AT24CXX_I2C);
            remaining--;
            (*len)--;
        }
    }

    if (wait_flag(I2C_FLAG_STOPF) != AT24CXX_OK) {
        return AT24CXX_FAIL;
    }
    i2c_flag_clear(AT24CXX_I2C, I2C_FLAG_STOPF);
    return AT24CXX_OK;
}
