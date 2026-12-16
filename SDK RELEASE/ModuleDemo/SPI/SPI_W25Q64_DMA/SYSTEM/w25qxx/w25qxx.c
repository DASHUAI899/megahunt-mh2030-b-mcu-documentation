/**
 * @file    w25qxx.c
 * @brief   W25Qxx SPI NOR Flash driver implementation (DMA mode).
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

#include <stdlib.h>
#include "w25qxx.h"
#include "bsp_delay.h"

#define W25QXX_SPI          SPI1
#define W25QXX_CS_HIGH()    gpio_pin_set(GPIOA, GPIO_PIN_4)
#define W25QXX_CS_LOW()     gpio_pin_reset(GPIOA, GPIO_PIN_4)

uint16_t       g_w25qxx_type = W25Q64;
static uint8_t s_sector_buf[4096];

static uint8_t spi_rw_byte(uint8_t tx_data)
{
    while (!spi_flag_get(W25QXX_SPI, SPI_FLAG_TXE)) {
    }
    spi_data_send8(W25QXX_SPI, tx_data);

    while ((W25QXX_SPI->sr & SPI_SR_FRLVL_MASK) == 0UL) {
    }
    return spi_data_recv8(W25QXX_SPI);
}

static void dma_bus_init(void)
{
    dma_cfg_t dma;

    rcc_ahb_clock_enable(RCC_AHB_DMA1);

    /* DMA1 CH2: SPI1 RX */
    dma_deinit(DMA1_CH2);
    dma_cfg_default(&dma);
    dma.periph_addr = (uint32_t)(&W25QXX_SPI->dr);
    dma.mem_addr    = 0UL;
    dma.dir         = DMA_DIR_PERIPH_TO_MEM;
    dma.count       = 0UL;
    dma.periph_inc  = false;
    dma.mem_inc     = true;
    dma.periph_size = DMA_WIDTH_8BIT;
    dma.mem_size    = DMA_WIDTH_8BIT;
    dma.circular    = false;
    dma.priority    = DMA_PRIO_VERY_HIGH;
    dma_init(DMA1_CH2, &dma);
    spi_dma_disable(W25QXX_SPI, SPI_DMA_RX);
    dma_disable(DMA1_CH2);

    /* DMA1 CH3: SPI1 TX */
    dma_deinit(DMA1_CH3);
    dma.dir = DMA_DIR_MEM_TO_PERIPH;
    dma_init(DMA1_CH3, &dma);
    spi_dma_disable(W25QXX_SPI, SPI_DMA_TX);
    dma_disable(DMA1_CH3);
}

static void spi_bus_init(void)
{
    gpio_cfg_t gpio;
    spi_cfg_t  spi;

    rcc_apb2_clock_enable(RCC_APB2_SPI1);
    rcc_ahb_clock_enable(RCC_AHB_GPIOA);

    gpio_af_set(GPIOA, GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7, GPIO_AF_0);

    gpio_cfg_default(&gpio);
    gpio.pins  = GPIO_PIN_4;
    gpio.mode  = GPIO_MODE_OUTPUT;
    gpio.otype = GPIO_OTYPE_PP;
    gpio.speed = GPIO_SPEED_HIGH;
    gpio.pull  = GPIO_PULL_NONE;
    gpio_init(GPIOA, &gpio);
    W25QXX_CS_HIGH();

    gpio.pins = GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7;
    gpio.mode = GPIO_MODE_AF;
    gpio_init(GPIOA, &gpio);

    dma_bus_init();

    spi_cfg_default(&spi);
    spi.direction = SPI_DIR_2LINES_FULL_DUPLEX;
    spi.mode      = SPI_MODE_MASTER;
    spi.data_bits = 8U;
    spi.cpol      = SPI_CPOL_HIGH;
    spi.cpha      = SPI_CPHA_2EDGE;
    spi.nss       = SPI_NSS_SOFT;
    spi.prescaler = SPI_PRESCALER_128;
    spi.first_bit = SPI_FIRSTBIT_MSB;
    spi.crc_poly  = 7U;
    spi_init(W25QXX_SPI, &spi);
    spi_rx_fifo_threshold_set(W25QXX_SPI, SPI_RX_FIFO_QUARTER);
    spi_enable(W25QXX_SPI);
}

void w25qxx_init(void)
{
    spi_bus_init();
    g_w25qxx_type = w25qxx_read_id();
}

uint8_t w25qxx_read_sr(void)
{
    uint8_t byte;

    W25QXX_CS_LOW();
    (void)spi_rw_byte(W25X_READ_STATUS_REG);
    byte = spi_rw_byte(0xFFU);
    W25QXX_CS_HIGH();
    return byte;
}

void w25qxx_write_sr(uint8_t sr)
{
    W25QXX_CS_LOW();
    (void)spi_rw_byte(W25X_WRITE_STATUS_REG);
    (void)spi_rw_byte(sr);
    W25QXX_CS_HIGH();
}

void w25qxx_write_enable(void)
{
    W25QXX_CS_LOW();
    (void)spi_rw_byte(W25X_WRITE_ENABLE);
    W25QXX_CS_HIGH();
}

void w25qxx_write_disable(void)
{
    W25QXX_CS_LOW();
    (void)spi_rw_byte(W25X_WRITE_DISABLE);
    W25QXX_CS_HIGH();
}

uint16_t w25qxx_read_id(void)
{
    uint16_t id = 0U;

    W25QXX_CS_LOW();
    (void)spi_rw_byte(W25X_MANUF_DEVICE_ID);
    (void)spi_rw_byte(0x00U);
    (void)spi_rw_byte(0x00U);
    (void)spi_rw_byte(0x00U);
    id |= (uint16_t)((uint16_t)spi_rw_byte(0xFFU) << 8U);
    id |= (uint16_t)spi_rw_byte(0xFFU);
    W25QXX_CS_HIGH();
    return id;
}

void w25qxx_read(uint8_t *buf, uint32_t addr, uint16_t len)
{
    uint8_t *dummy = (uint8_t *)malloc(len);

    if (dummy == NULL) {
        return;
    }

    W25QXX_CS_LOW();
    (void)spi_rw_byte(W25X_READ_DATA);
    (void)spi_rw_byte((uint8_t)(addr >> 16U));
    (void)spi_rw_byte((uint8_t)(addr >> 8U));
    (void)spi_rw_byte((uint8_t)addr);

    dma_count_set(DMA1_CH3, len);
    DMA1_CH3->cmar = (uint32_t)dummy;
    dma_count_set(DMA1_CH2, len);
    DMA1_CH2->cmar = (uint32_t)buf;

    spi_dma_enable(W25QXX_SPI, SPI_DMA_RX | SPI_DMA_TX);
    dma_enable(DMA1_CH2);
    dma_enable(DMA1_CH3);

    while (!dma_flag_get(DMA1, DMA1_FLAG_TC2)) {
    }
    dma_flag_clear(DMA1, DMA1_FLAG_TC2);
    while (spi_flag_get(W25QXX_SPI, SPI_FLAG_BSY)) {
    }

    dma_disable(DMA1_CH2);
    dma_disable(DMA1_CH3);
    spi_dma_disable(W25QXX_SPI, SPI_DMA_RX | SPI_DMA_TX);
    W25QXX_CS_HIGH();
    free(dummy);
}

static void w25qxx_write_page(const uint8_t *buf, uint32_t addr, uint16_t len)
{
    uint8_t *dummy = (uint8_t *)malloc(len);

    if (dummy == NULL) {
        return;
    }

    w25qxx_write_enable();
    W25QXX_CS_LOW();
    (void)spi_rw_byte(W25X_PAGE_PROGRAM);
    (void)spi_rw_byte((uint8_t)(addr >> 16U));
    (void)spi_rw_byte((uint8_t)(addr >> 8U));
    (void)spi_rw_byte((uint8_t)addr);

    dma_count_set(DMA1_CH3, len);
    DMA1_CH3->cmar = (uint32_t)buf;
    dma_count_set(DMA1_CH2, len);
    DMA1_CH2->cmar = (uint32_t)dummy;

    spi_dma_enable(W25QXX_SPI, SPI_DMA_RX | SPI_DMA_TX);
    dma_enable(DMA1_CH2);
    dma_enable(DMA1_CH3);

    while (!dma_flag_get(DMA1, DMA1_FLAG_TC3)) {
    }
    dma_flag_clear(DMA1, DMA1_FLAG_TC3);
    while (spi_flag_get(W25QXX_SPI, SPI_FLAG_BSY)) {
    }

    dma_disable(DMA1_CH2);
    dma_disable(DMA1_CH3);
    spi_dma_disable(W25QXX_SPI, SPI_DMA_RX | SPI_DMA_TX);
    W25QXX_CS_HIGH();
    w25qxx_wait_busy();
    free(dummy);
}

static void w25qxx_write_no_check(const uint8_t *buf, uint32_t addr, uint16_t len)
{
    while (len > 0U) {
        uint16_t page_rem = (uint16_t)(256U - (addr % 256UL));
        uint16_t chunk    = (len <= page_rem) ? len : page_rem;

        w25qxx_write_page(buf, addr, chunk);
        buf += chunk;
        addr += chunk;
        len = (uint16_t)(len - chunk);
    }
}

void w25qxx_write(const uint8_t *buf, uint32_t addr, uint16_t len)
{
    uint32_t sec_pos = addr / 4096UL;
    uint16_t sec_off = (uint16_t)(addr % 4096UL);

    while (len > 0U) {
        uint16_t sec_rem = (uint16_t)(4096U - sec_off);
        uint16_t chunk   = (len <= sec_rem) ? len : sec_rem;
        uint16_t i;

        w25qxx_read(s_sector_buf, sec_pos * 4096UL, 4096U);
        for (i = 0U; i < chunk; i++) {
            if (s_sector_buf[sec_off + i] != 0xFFU) {
                break;
            }
        }

        if (i < chunk) {
            w25qxx_erase_sector(sec_pos);
            for (i = 0U; i < chunk; i++) {
                s_sector_buf[sec_off + i] = buf[i];
            }
            w25qxx_write_no_check(s_sector_buf, sec_pos * 4096UL, 4096U);
        } else {
            w25qxx_write_no_check(buf, addr, chunk);
        }

        buf += chunk;
        addr += chunk;
        len = (uint16_t)(len - chunk);
        sec_pos++;
        sec_off = 0U;
    }
}

void w25qxx_erase_chip(void)
{
    w25qxx_write_enable();
    w25qxx_wait_busy();
    W25QXX_CS_LOW();
    (void)spi_rw_byte(W25X_CHIP_ERASE);
    W25QXX_CS_HIGH();
    w25qxx_wait_busy();
}

void w25qxx_erase_sector(uint32_t sector_idx)
{
    uint32_t addr = sector_idx * 4096UL;

    w25qxx_write_enable();
    w25qxx_wait_busy();
    W25QXX_CS_LOW();
    (void)spi_rw_byte(W25X_SECTOR_ERASE);
    (void)spi_rw_byte((uint8_t)(addr >> 16U));
    (void)spi_rw_byte((uint8_t)(addr >> 8U));
    (void)spi_rw_byte((uint8_t)addr);
    W25QXX_CS_HIGH();
    w25qxx_wait_busy();
}

void w25qxx_wait_busy(void)
{
    while ((w25qxx_read_sr() & 0x01U) != 0U) {
    }
}

void w25qxx_power_down(void)
{
    W25QXX_CS_LOW();
    (void)spi_rw_byte(W25X_POWER_DOWN);
    W25QXX_CS_HIGH();
    delay_us(3UL);
}

void w25qxx_wakeup(void)
{
    W25QXX_CS_LOW();
    (void)spi_rw_byte(W25X_RELEASE_POWER_DOWN);
    W25QXX_CS_HIGH();
    delay_us(3UL);
}
