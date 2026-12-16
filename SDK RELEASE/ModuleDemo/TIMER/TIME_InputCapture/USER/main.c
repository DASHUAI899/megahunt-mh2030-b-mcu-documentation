/**
 * @file    main.c
 * @brief   TIM3 CH2 (PA7) high-pulse input capture example.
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

static volatile uint8_t  s_capture_sta = 0U;
static volatile uint16_t s_capture_val = 0U;

static void rcc_clk_config(void);
static void uart_config(uint32_t baud);
static void tim3_ic_config(void);

int main(void)
{
    rcc_clocks_t clocks;
    uint32_t     pulse_us;

    rcc_clk_config();
    delay_init();
    uart_config(115200UL);
    rcc_clocks_get(&clocks);

    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK: %3.1fMhz\n",
                 (float)clocks.sysclk / 1000000.0f,
                 (float)clocks.hclk / 1000000.0f,
                 (float)clocks.pclk / 1000000.0f);

    bsp_log_info("TIM Input Capture Test, TIM3(PA7).\n");
    tim3_ic_config();

    while (1) {
        if ((s_capture_sta & 0x80U) != 0U) {
            pulse_us = (uint32_t)(s_capture_sta & 0x3FU) * 65536UL + (uint32_t)s_capture_val;
            bsp_log_info("HIGH: %u us\n", (unsigned int)pulse_us);
            s_capture_sta = 0U;
        }
    }
}

static void tim3_ic_config(void)
{
    gpio_cfg_t     gpio;
    tim_base_cfg_t base;
    tim_ic_cfg_t   ic;

    rcc_apb1_clock_enable(RCC_APB1_TIM3);
    rcc_ahb_clock_enable(RCC_AHB_GPIOA);

    gpio_af_set(GPIOA, GPIO_PIN_7, GPIO_AF_1);
    gpio_cfg_default(&gpio);
    gpio.pins  = GPIO_PIN_7;
    gpio.mode  = GPIO_MODE_AF;
    gpio.speed = GPIO_SPEED_HIGH;
    gpio.pull  = GPIO_PULL_DOWN;
    gpio_init(GPIOA, &gpio);

    tim_base_cfg_default(&base);
    base.period    = 0xFFFFUL;
    base.prescaler = 71U;
    base.clock_div = TIM_CKD_DIV1;
    base.mode      = TIM_COUNT_UP;
    tim_base_init(TIM3, &base);

    tim_ic_cfg_default(&ic);
    ic.polarity  = TIM_IC_POL_RISING;
    ic.selection = TIM_IC_SEL_DIRECT;
    ic.prescaler = TIM_IC_PSC_DIV1;
    ic.filter    = 0U;
    tim_ic_init(TIM3, TIM_CH_2, &ic);

    nvic_irq_enable(TIM3_IRQn, 1U);
    tim_it_enable(TIM3, TIM_IT_UPDATE | TIM_IT_CC2);
    tim_enable(TIM3);
}

void TIM3_IRQHandler(void)
{
    if ((s_capture_sta & 0x80U) == 0U) {
        if (tim_it_flag_get(TIM3, TIM_IT_UPDATE)) {
            if ((s_capture_sta & 0x40U) != 0U) {
                if ((s_capture_sta & 0x3FU) == 0x3FU) {
                    s_capture_sta |= 0x80U;
                    s_capture_val = 0xFFFFU;
                } else {
                    s_capture_sta++;
                }
            }
        }
        if (tim_it_flag_get(TIM3, TIM_IT_CC2)) {
            if ((s_capture_sta & 0x40U) != 0U) {
                s_capture_sta |= 0x80U;
                s_capture_val = (uint16_t)tim_ccr_get(TIM3, TIM_CH_2);
                tim_ic_polarity_set(TIM3, TIM_CH_2, TIM_IC_POL_RISING);
            } else {
                s_capture_sta = 0x40U;
                s_capture_val = 0U;
                tim_counter_set(TIM3, 0UL);
                tim_ic_polarity_set(TIM3, TIM_CH_2, TIM_IC_POL_FALLING);
            }
        }
    }
    tim_flag_clear(TIM3, TIM_FLAG_CC2 | TIM_FLAG_UPDATE);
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
