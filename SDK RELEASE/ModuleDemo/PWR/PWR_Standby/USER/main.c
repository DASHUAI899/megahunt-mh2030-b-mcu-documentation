/**
 * @file    main.c
 * @brief   PWR Standby mode with selectable wakeup pin example.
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
static void wakeup_config(void);

static uint8_t get_cmd(void)
{
    if (usart_flag_get(USART1, USART_FLAG_RXNE)) {
        return (uint8_t)usart_data_recv(USART1);
    }
    return 0U;
}

int main(void)
{
    rcc_clocks_t clocks;

    rcc_clk_config();
    rcc_apb1_clock_enable(RCC_APB1_PWR);
    rcc_apb2_clock_enable(RCC_APB2_SYSCFG);

    delay_init();
    uart_config(115200UL);
    rcc_clocks_get(&clocks);

    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK: %3.1fMhz\n",
                 (float)clocks.sysclk / 1000000.0f,
                 (float)clocks.hclk / 1000000.0f,
                 (float)clocks.pclk / 1000000.0f);
    bsp_log_info("PWR Standby Test.\n");
    bsp_log_info("1: Enable WakeUp1 Pin - PA0\n");
    bsp_log_info("2: Enable WakeUp4 Pin - PA2\n");
    bsp_log_info("3: Enable WakeUp8 Pin - PB2\n");
    bsp_log_info("4: Enable WakeUp6 Pin - PB5\n");
    bsp_log_info("5: Enable WakeUp7 Pin - PB15\n");

    wakeup_config();

    bsp_log_info("PWR->csr = 0x%lx\n", (unsigned long)PWR->csr);
    bsp_log_info("Please Input 's', Enter Standby Mode\n");
    while (get_cmd() != 's') {
    }
    pwr_standby_mode_enter();

    while (1) {
    }
}

static void wakeup_config(void)
{
    uint8_t cmd;

    pwr_wakeup_pin_disable(PWR_WAKEUP_PIN_1 | PWR_WAKEUP_PIN_4 |
                           PWR_WAKEUP_PIN_6 | PWR_WAKEUP_PIN_7 | PWR_WAKEUP_PIN_8);

    while (1) {
        cmd = get_cmd();
        switch (cmd) {
        case '1':
            pwr_wakeup_pin_enable(PWR_WAKEUP_PIN_1);
            bsp_log_info("Enable WakeUp1 Success\n");
            return;
        case '2':
            pwr_wakeup_pin_enable(PWR_WAKEUP_PIN_4);
            bsp_log_info("Enable WakeUp4 Success\n");
            return;
        case '3':
            pwr_wakeup_pin_enable(PWR_WAKEUP_PIN_8);
            bsp_log_info("Enable WakeUp8 Success\n");
            return;
        case '4':
            pwr_wakeup_pin_enable(PWR_WAKEUP_PIN_6);
            bsp_log_info("Enable WakeUp6 Success\n");
            return;
        case '5':
            pwr_wakeup_pin_enable(PWR_WAKEUP_PIN_7);
            bsp_log_info("Enable WakeUp7 Success\n");
            return;
        default:
            break;
        }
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
