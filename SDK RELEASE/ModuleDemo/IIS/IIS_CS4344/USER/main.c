/**
 * @file    main.c
 * @brief   I2S1 DMA audio playback example for CS4344 DAC.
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

#include <stdio.h>
#include "audio.h"
#include "bsp_delay.h"
#include "bsp_log.h"
#include "mh2030b.h"

static volatile uint8_t s_dma_done = 0U;

static void rcc_clk_config(void);
static void uart_config(uint32_t baud);
static void i2s_config(void);
static void dma_config(void);
static void ctrl_gpio_config(void);

int main(void)
{
    rcc_clocks_t clocks;

    rcc_clk_config();
    delay_init();
    uart_config(115200UL);
    rcc_clocks_get(&clocks);

    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK: %3.1fMhz\n",
                 (float)clocks.sysclk / 1000000.0f,
                 (float)clocks.hclk / 1000000.0f,
                 (float)clocks.pclk / 1000000.0f);

    bsp_log_info("IIS CS4344 Test.\n");

    i2s_config();
    ctrl_gpio_config();
    dma_config();
    nvic_irq_enable(DMA1_Channel2_3_IRQn, 0U);

    dma_enable(DMA1_CH3);

    while (1) {
        if (s_dma_done != 0U) {
            bsp_log_info("IIS DMA Data Send Success\n");
            s_dma_done = 0U;
            dma_config();
            dma_enable(DMA1_CH3);
        }
    }
}

static void ctrl_gpio_config(void)
{
    gpio_cfg_t gpio;

    rcc_ahb_clock_enable(RCC_AHB_GPIOA);
    gpio_cfg_default(&gpio);
    gpio.pins  = GPIO_PIN_8;
    gpio.mode  = GPIO_MODE_OUTPUT;
    gpio.otype = GPIO_OTYPE_PP;
    gpio.speed = GPIO_SPEED_HIGH;
    gpio_init(GPIOA, &gpio);
    gpio_pin_set(GPIOA, GPIO_PIN_8);
}

static void i2s_config(void)
{
    gpio_cfg_t gpio;
    i2s_cfg_t  i2s;

    rcc_ahb_clock_enable(RCC_AHB_GPIOA);
    rcc_apb2_clock_enable(RCC_APB2_SPI1);

    gpio_af_set(GPIOA, GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7, GPIO_AF_0);

    gpio_cfg_default(&gpio);
    gpio.pins  = GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7;
    gpio.mode  = GPIO_MODE_AF;
    gpio.otype = GPIO_OTYPE_PP;
    gpio.speed = GPIO_SPEED_HIGH;
    gpio.pull  = GPIO_PULL_NONE;
    gpio_init(GPIOA, &gpio);

    spi_deinit(SPI1);
    i2s_cfg_default(&i2s);
    i2s.mode       = I2S_MODE_MASTER_TX;
    i2s.standard   = I2S_STD_PHILIPS;
    i2s.data_fmt   = I2S_FMT_16B;
    i2s.audio_freq = 4000UL;
    i2s.cpol       = SPI_CPOL_LOW;
    i2s.mclk_out   = true;
    i2s_init(SPI1, &i2s);

    spi_dma_enable(SPI1, SPI_DMA_TX);
    i2s_enable(SPI1);
}

static void dma_config(void)
{
    dma_cfg_t dma;

    rcc_ahb_clock_enable(RCC_AHB_DMA1);
    dma_deinit(DMA1_CH3);

    dma_cfg_default(&dma);
    dma.periph_addr = (uint32_t)(&SPI1->dr);
    dma.mem_addr    = (uint32_t)DATA;
    dma.dir         = DMA_DIR_MEM_TO_PERIPH;
    dma.count       = DATA_LEN;
    dma.periph_inc  = false;
    dma.mem_inc     = true;
    dma.periph_size = DMA_WIDTH_16BIT;
    dma.mem_size    = DMA_WIDTH_16BIT;
    dma.circular    = false;
    dma.priority    = DMA_PRIO_VERY_HIGH;
    dma_init(DMA1_CH3, &dma);

    dma_it_enable(DMA1_CH3, DMA_IT_TC);
    dma_remap_set(DMA1, 3U, DMA_REMAP_SPI1_TX_CH3);
    dma_disable(DMA1_CH3);
}

void DMA1_Channel2_3_IRQHandler(void)
{
    if (dma_flag_get(DMA1, DMA1_FLAG_TC3)) {
        dma_flag_clear(DMA1, DMA1_FLAG_TC3);
        dma_disable(DMA1_CH3);
        s_dma_done = 1U;
    }
}

static void rcc_clk_config(void)
{
    rcc_deinit();
    rcc_hse_enable();
    rcc_flag_wait(RCC_FLAG_HSERDY, true);

    rcc_pll_disable();
    rcc_pll_config(RCC_PLL_SRC_HSE, 9U);
    rcc_pll_enable();
    rcc_flag_wait(RCC_FLAG_PLLRDY, true);

    rcc_sysclk_source_set(RCC_SYSCLK_SRC_PLL);
    rcc_hclk_prescaler_set(RCC_HCLK_DIV1);
    rcc_pclk_prescaler_set(RCC_PCLK_DIV1);
}

static void uart_config(uint32_t baud)
{
    gpio_cfg_t  gpio;
    usart_cfg_t usart;

    rcc_apb2_clock_enable(RCC_APB2_USART1);
    rcc_ahb_clock_enable(RCC_AHB_GPIOA);

    gpio_af_set(GPIOA, GPIO_PIN_9 | GPIO_PIN_10, GPIO_AF_1);

    gpio_cfg_default(&gpio);
    gpio.pins  = GPIO_PIN_9;
    gpio.mode  = GPIO_MODE_AF;
    gpio.otype = GPIO_OTYPE_PP;
    gpio.speed = GPIO_SPEED_HIGH;
    gpio.pull  = GPIO_PULL_NONE;
    gpio_init(GPIOA, &gpio);

    gpio.pins = GPIO_PIN_10;
    gpio.pull = GPIO_PULL_UP;
    gpio_init(GPIOA, &gpio);

    usart_cfg_default(&usart);
    usart.baudrate = baud;
    usart_init(USART1, &usart);
    usart_enable(USART1);
}

static int ser_put_char(int ch)
{
    while (!usart_flag_get(USART1, USART_FLAG_TC)) {
    }
    usart_data_send(USART1, (uint8_t)ch);
    return ch;
}

int fputc(int c, FILE *f)
{
    (void)f;
    if (c == '\n') {
        ser_put_char('\r');
    }
    return ser_put_char(c);
}
