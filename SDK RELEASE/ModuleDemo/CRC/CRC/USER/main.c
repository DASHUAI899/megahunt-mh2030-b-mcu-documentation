/**
 * @file    main.c
 * @brief   Hardware CRC-32 calculation example.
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
#include "bsp_delay.h"
#include "bsp_log.h"
#include "mh2030b.h"

static void rcc_clk_config(void);
static void uart_config(uint32_t baud);
static void crc_test_run(void);

static const uint32_t s_crc_buf32[] = {
    0x00001021UL, 0x20423063UL, 0x408450A5UL, 0x60C670E7UL,
    0x9129A14AUL, 0xB16BC18CUL, 0xD1ADE1CEUL, 0xF1EF1231UL,
    0x32732252UL, 0x52B54294UL, 0x72F762D6UL, 0x93398318UL
};

static const uint32_t s_expected_crc = 0x6124095DUL;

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

    bsp_log_info("CRC Test.\n");
    crc_test_run();

    while (1) {
    }
}

static void crc_test_run(void)
{
    uint32_t result;

    bsp_log_info("Polynomial: 0x04C11DB7, Width: 32-bit, Init: 0x00000000\n");

    rcc_ahb_clock_enable(RCC_AHB_CRC);
    crc_deinit();
    crc_init_value_set(0UL);
    crc_poly_size_set(CRC_POLY_SIZE_32);
    crc_poly_set(0x04C11DB7UL);
    crc_reverse_output_disable();
    crc_reverse_input_set(CRC_REV_IN_WORD);
    crc_reset();

    result = crc_calc_block(s_crc_buf32, (uint32_t)(sizeof(s_crc_buf32) / sizeof(s_crc_buf32[0])));
    if (result == s_expected_crc) {
        bsp_log_info("CRC Test Success\n");
    } else {
        bsp_log_err("CRC Test Fail, Actual Value is 0x%lx\n", (unsigned long)result);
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
