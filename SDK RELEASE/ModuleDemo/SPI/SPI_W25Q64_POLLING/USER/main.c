/**
 * @file    main.c
 * @brief   SPI1 W25Q64 NOR Flash polling read/write example.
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
#include "w25qxx.h"

static const uint8_t s_text_buf[] = "MEGAHUNT MH2030B SPI TEST";

static void rcc_clk_config(void);
static void uart_config(uint32_t baud);

int main(void)
{
    rcc_clocks_t clocks;
    uint32_t     flash_size = 16UL * 1024UL * 1024UL;
    uint8_t      read_buf[sizeof(s_text_buf)];

    rcc_clk_config();
    delay_init();
    uart_config(115200UL);
    rcc_clocks_get(&clocks);

    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK: %3.1fMhz\n",
                 (float)clocks.sysclk / 1000000.0f,
                 (float)clocks.hclk / 1000000.0f,
                 (float)clocks.pclk / 1000000.0f);

    bsp_log_info("SPI Hardware W25Q64 Polling Test.\n");

    w25qxx_init();
    while (w25qxx_read_id() != W25Q64) {
        bsp_log_err("W25Q64 Check Failed! Read ID: 0x%x\n", (unsigned int)w25qxx_read_id());
        delay_ms(2000U);
    }

    bsp_log_info("W25Q64 Ready!\n");

    while (1) {
        bsp_log_info("Start Write W25Q64...\n");
        w25qxx_write(s_text_buf, flash_size - 100UL, (uint16_t)sizeof(s_text_buf));
        bsp_log_info("W25Q64 Write Finished!\n");
        delay_ms(2000U);

        bsp_log_info("Start Read W25Q64...\n");
        w25qxx_read(read_buf, flash_size - 100UL, (uint16_t)sizeof(s_text_buf));
        bsp_log_info("The Data Read Is: %s\n", (const char *)read_buf);
        delay_ms(2000U);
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

    rcc_apb1_clock_enable(RCC_APB1_USART2);
    rcc_ahb_clock_enable(RCC_AHB_GPIOA);

    gpio_af_set(GPIOA, GPIO_PIN_11 | GPIO_PIN_12, GPIO_AF_4);

    gpio_cfg_default(&gpio);
    gpio.pins  = GPIO_PIN_11;
    gpio.mode  = GPIO_MODE_AF;
    gpio.otype = GPIO_OTYPE_PP;
    gpio.speed = GPIO_SPEED_HIGH;
    gpio.pull  = GPIO_PULL_NONE;
    gpio_init(GPIOA, &gpio);

    gpio.pins = GPIO_PIN_12;
    gpio.pull = GPIO_PULL_UP;
    gpio_init(GPIOA, &gpio);

    usart_cfg_default(&usart);
    usart.baudrate = baud;
    usart_init(USART2, &usart);
    usart_enable(USART2);
}

static int ser_put_char(int ch)
{
    while (!usart_flag_get(USART2, USART_FLAG_TC)) {
    }
    usart_data_send(USART2, (uint8_t)ch);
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
