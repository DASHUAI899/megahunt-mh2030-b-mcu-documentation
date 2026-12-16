/**
 * @file    at24cxx.h
 * @brief   AT24Cxx I2C EEPROM driver interface for MH2030B example.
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

#ifndef AT24CXX_H
#define AT24CXX_H

#include "mh2030b.h"

#define AT24CXX_FLAG_TIMEOUT   (0x2000UL)
#define AT24CXX_LONG_TIMEOUT   (10UL * AT24CXX_FLAG_TIMEOUT)
#define AT24CXX_MAX_TRIALS     (300U)

#define AT24CXX_OK             (0UL)
#define AT24CXX_FAIL           (1UL)

#define AT24CXX_I2C            I2C2
#define AT24CXX_I2C_CLK        RCC_APB1_I2C2
#define AT24CXX_GPIO           GPIOB
#define AT24CXX_GPIO_CLK       RCC_AHB_GPIOB
#define AT24CXX_SCL_PIN        GPIO_PIN_4
#define AT24CXX_SDA_PIN        GPIO_PIN_5
#define AT24CXX_AF             GPIO_AF_8

#define AT24CXX_PAGESIZE       (8U)
#define AT24CXX_HW_ADDR        (0xA2U)

void at24cxx_init(void);
void at24cxx_write_buffer(const uint8_t *buf, uint16_t write_addr, uint16_t len);
uint32_t at24cxx_read_buffer(uint8_t *buf, uint16_t read_addr, uint16_t *len);

#endif /* AT24CXX_H */
