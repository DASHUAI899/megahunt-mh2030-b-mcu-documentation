/**
 * @file    main.c
 * @brief   COMP1/COMP2 window comparator with internal VREFINT example.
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
static void comp_config(void);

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

    bsp_log_info("COMP IntVrefWindow Test.\n");
    bsp_log_info("Comp1 Inp -> PB0\n");
    bsp_log_info("Comp1 Inm -> Vref/16\n");
    bsp_log_info("Comp1 Out -> PA0\n");
    bsp_log_info("Comp2 Inm -> Vref\n");
    bsp_log_info("Comp2 Out -> PA1\n");

    comp_config();
    nvic_irq_enable(ADC1_COMP_IRQn, 0U);

    while (1) {
    }
}

static void comp_config(void)
{
    gpio_cfg_t gpio;
    comp_cfg_t comp;
    exti_cfg_t exti;

    rcc_ahb_clock_enable(RCC_AHB_GPIOA | RCC_AHB_GPIOB);
    rcc_apb2_clock_enable(RCC_APB2_SYSCFG);

    gpio_af_set(GPIOA, GPIO_PIN_0 | GPIO_PIN_1, GPIO_AF_7);

    gpio_cfg_default(&gpio);
    gpio.pins = GPIO_PIN_0;
    gpio.mode = GPIO_MODE_ANALOG;
    gpio_init(GPIOB, &gpio);

    gpio.pins  = GPIO_PIN_0 | GPIO_PIN_1;
    gpio.mode  = GPIO_MODE_AF;
    gpio.otype = GPIO_OTYPE_PP;
    gpio.speed = GPIO_SPEED_HIGH;
    gpio_init(GPIOA, &gpio);

    comp_cfg_default(&comp);
    comp.inm        = COMP_INM_VREFINT;
    comp.inp        = COMP_INP_IO0;
    comp.hysteresis = COMP_HYST_HIGH;
    comp.mode       = COMP_MODE_MEDIUM_SPEED;
    comp.output     = COMP_OUT_NONE;
    comp.polarity   = COMP_POL_NON_INVERTED;
    comp_init(COMP_ID_2, &comp);

    comp.inm      = COMP_INM_1_16_VREFINT;
    comp.inp      = COMP_INP_IO3;
    comp.polarity = COMP_POL_INVERTED;
    comp_init(COMP_ID_1, &comp);

    comp_window_enable();

    exti_cfg_default(&exti);
    exti.lines   = EXTI_LINE_21 | EXTI_LINE_22;
    exti.mode    = EXTI_MODE_INTERRUPT;
    exti.trigger = EXTI_TRIG_FALLING;
    exti.enable  = true;
    exti_init(&exti);

    comp_enable(COMP_ID_1);
    comp_enable(COMP_ID_2);
}

void ADC1_COMP_IRQHandler(void)
{
    if (exti_flag_get(EXTI_LINE_21)) {
        bsp_log_info("EXTI_LINE_21 triggered\n");
        exti_flag_clear(EXTI_LINE_21);
    }
    if (exti_flag_get(EXTI_LINE_22)) {
        bsp_log_info("EXTI_LINE_22 triggered\n");
        exti_flag_clear(EXTI_LINE_22);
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
