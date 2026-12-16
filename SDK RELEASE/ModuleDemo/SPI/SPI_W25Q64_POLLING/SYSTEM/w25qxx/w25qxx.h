/**
 * @file    w25qxx.h
 * @brief   W25Qxx SPI NOR Flash driver interface (polling mode).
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

#ifndef W25QXX_H
#define W25QXX_H

#include "mh2030b.h"

#define W25Q80                   (0xEF13U)
#define W25Q16                   (0xEF14U)
#define W25Q32                   (0xEF15U)
#define W25Q64                   (0xEF16U)
#define W25Q128                  (0xEF17U)

#define W25X_WRITE_ENABLE        (0x06U)
#define W25X_WRITE_DISABLE       (0x04U)
#define W25X_READ_STATUS_REG     (0x05U)
#define W25X_WRITE_STATUS_REG    (0x01U)
#define W25X_READ_DATA           (0x03U)
#define W25X_PAGE_PROGRAM        (0x02U)
#define W25X_SECTOR_ERASE        (0x20U)
#define W25X_CHIP_ERASE          (0xC7U)
#define W25X_POWER_DOWN          (0xB9U)
#define W25X_RELEASE_POWER_DOWN  (0xABU)
#define W25X_MANUF_DEVICE_ID     (0x90U)

extern uint16_t g_w25qxx_type;

void w25qxx_init(void);
uint16_t w25qxx_read_id(void);
uint8_t w25qxx_read_sr(void);
void w25qxx_write_sr(uint8_t sr);
void w25qxx_write_enable(void);
void w25qxx_write_disable(void);
void w25qxx_read(uint8_t *buf, uint32_t addr, uint16_t len);
void w25qxx_write(const uint8_t *buf, uint32_t addr, uint16_t len);
void w25qxx_erase_chip(void);
void w25qxx_erase_sector(uint32_t sector_idx);
void w25qxx_wait_busy(void);
void w25qxx_power_down(void);
void w25qxx_wakeup(void);

#endif /* W25QXX_H */
