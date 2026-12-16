/**
 * @file    main.c
 * @brief   ADC multi-channel DMA conversion example (PA5/CH5, PA6/CH6).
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
#include <string.h>
#include "bsp_delay.h"
#include "bsp_log.h"
#include "mh2030b.h"

static uint16_t s_adc_buf[2];

static void rcc_clk_config(void);
static void uart_config(uint32_t baud);
static void adc_config(void);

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

    bsp_log_info("ADC DMA Test\n");
    adc_config();

    while (1) {
        adc_start(ADC1);
        delay_ms(1000U);
        bsp_log_info("Conv Channel 5 = %u\n", (unsigned int)s_adc_buf[0]);
        bsp_log_info("Conv Channel 6 = %u\n", (unsigned int)s_adc_buf[1]);
        memset(s_adc_buf, 0, sizeof(s_adc_buf));
    }
}

static void adc_config(void)
{
    gpio_cfg_t gpio;
    dma_cfg_t  dma;
    adc_cfg_t  adc;

    adc_deinit(ADC1);

    rcc_ahb_clock_enable(RCC_AHB_GPIOA | RCC_AHB_DMA1);
    rcc_apb2_clock_enable(RCC_APB2_ADC1);

    gpio_cfg_default(&gpio);
    gpio.pins = GPIO_PIN_5 | GPIO_PIN_6;
    gpio.mode = GPIO_MODE_ANALOG;
    gpio.pull = GPIO_PULL_NONE;
    gpio_init(GPIOA, &gpio);

    dma_cfg_default(&dma);
    dma.periph_addr = (uint32_t)(&ADC1->dr);
    dma.mem_addr    = (uint32_t)s_adc_buf;
    dma.dir         = DMA_DIR_PERIPH_TO_MEM;
    dma.count       = 2UL;
    dma.periph_inc  = false;
    dma.mem_inc     = true;
    dma.periph_size = DMA_WIDTH_16BIT;
    dma.mem_size    = DMA_WIDTH_16BIT;
    dma.circular    = true;
    dma.priority    = DMA_PRIO_MEDIUM;
    dma_init(DMA1_CH1, &dma);
    dma_enable(DMA1_CH1);

    (void)adc_dma_mode_set(ADC1, ADC_DMA_ONE_SHOT);

    adc_cfg_default(&adc);
    adc.resolution = ADC_RES_12BIT;
    adc.continuous = true;
    adc.trig_edge  = ADC_TRIG_EDGE_NONE;
    adc.align      = ADC_ALIGN_RIGHT;
    adc.scan_dir   = ADC_SCAN_UPWARD;
    adc_init(ADC1, &adc);

    adc_channel_config(ADC1, ADC_CH_5 | ADC_CH_6, ADC_SAMPLE_55_5);
    (void)adc_calibrate(ADC1);
    adc_dma_enable(ADC1, false);

    adc_enable(ADC1);
    while (!adc_flag_get(ADC1, ADC_FLAG_ADRDY)) {
    }
    adc_start(ADC1);
}

static void rcc_clk_config(void)
{
    rcc_deinit();
    rcc_hsi_enable();
    rcc_flag_wait(RCC_FLAG_HSIRDY, true);

    rcc_pll_disable();
    rcc_pll_config(RCC_PLL_SRC_HSI_DIV2, 18U);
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
