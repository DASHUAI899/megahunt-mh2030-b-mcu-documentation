/**
 * @file    main.c
 * @brief   TIM3 CH2 (PA7) PWM output example.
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

static rcc_clocks_t s_clocks;

static void rcc_clk_config(void);
static void uart_config(uint32_t baud);
static void tim3_pwm_config(void);

int main(void)
{
    rcc_clk_config();
    delay_init();
    uart_config(115200UL);
    rcc_clocks_get(&s_clocks);

    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK: %3.1fMhz\n",
                 (float)s_clocks.sysclk / 1000000.0f,
                 (float)s_clocks.hclk / 1000000.0f,
                 (float)s_clocks.pclk / 1000000.0f);

    bsp_log_info("TIME OUT Test, TIM3(PA7).\n");
    tim3_pwm_config();

    while (1) {
    }
}

static void tim3_pwm_config(void)
{
    gpio_cfg_t     gpio;
    tim_base_cfg_t base;
    tim_oc_cfg_t   oc;

    rcc_apb1_clock_enable(RCC_APB1_TIM3);
    rcc_ahb_clock_enable(RCC_AHB_GPIOA);

    gpio_af_set(GPIOA, GPIO_PIN_7, GPIO_AF_1);
    gpio_cfg_default(&gpio);
    gpio.pins  = GPIO_PIN_7;
    gpio.mode  = GPIO_MODE_AF;
    gpio.otype = GPIO_OTYPE_PP;
    gpio.speed = GPIO_SPEED_HIGH;
    gpio.pull  = GPIO_PULL_DOWN;
    gpio_init(GPIOA, &gpio);

    tim_base_cfg_default(&base);
    base.period    = 99UL;
    base.prescaler = (uint16_t)((s_clocks.pclk / 1000000UL) - 1UL);
    base.clock_div = TIM_CKD_DIV1;
    base.mode      = TIM_COUNT_UP;
    tim_base_init(TIM3, &base);

    tim_oc_cfg_default(&oc);
    oc.mode          = TIM_OC_PWM2;
    oc.output_enable = true;
    oc.pulse         = 99UL / 2UL;
    oc.polarity      = TIM_POL_LOW;
    tim_oc_init(TIM3, TIM_CH_2, &oc);

    tim_oc_preload_enable(TIM3, TIM_CH_2);
    tim_arr_preload_enable(TIM3);
    tim_enable(TIM3);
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
