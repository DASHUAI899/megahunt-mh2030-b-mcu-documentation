/**
 * @file    main.c
 * @brief   RTC periodic wakeup timer from Stop mode example.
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
static void gpio_lowpower_config(void);
static void rtc_wut_config(void);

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
    bsp_log_info("RTC Wakeup Test.\n");
    bsp_log_info("Please Input 's', Enter Stop Mode\n");

    rtc_wut_config();

    while (get_cmd() != 's') {
    }

    while (1) {
        gpio_lowpower_config();
        pwr_stop_mode_enter(PWR_REGULATOR_LOWPOWER, PWR_ENTRY_WFI);
        SystemInit();
        rcc_clk_config();
        uart_config(115200UL);
        bsp_log_info("WakeUp Success\n");
    }
}

static void gpio_lowpower_config(void)
{
    gpio_cfg_t gpio;

    rcc_ahb_clock_enable(RCC_AHB_GPIOA | RCC_AHB_GPIOB | RCC_AHB_GPIOF);
    gpio_cfg_default(&gpio);
    gpio.pins = GPIO_PIN_ALL;
    gpio.mode = GPIO_MODE_ANALOG;
    gpio_init(GPIOA, &gpio);
    gpio_init(GPIOB, &gpio);
    gpio_init(GPIOF, &gpio);
}

static void rtc_wut_config(void)
{
    rtc_cfg_t  cfg;
    exti_cfg_t exti;

    rcc_apb1_clock_enable(RCC_APB1_PWR);
    pwr_backup_access_enable();

    rcc_backup_reset_enable();
    rcc_backup_reset_disable();

    rcc_lsi_enable();
    rcc_flag_wait(RCC_FLAG_LSIRDY, true);
    rcc_rtc_clock_source_set(RCC_RTC_SRC_LSI);
    rcc_rtc_clock_enable();
    (void)rtc_synchro_wait();

    rtc_cfg_default(&cfg);
    cfg.asynch_prediv = 39U;
    cfg.synch_prediv  = 999U;
    cfg.hour_fmt      = RTC_HOUR_FMT_24;
    (void)rtc_init(&cfg);

    nvic_irq_enable(RTC_IRQn, 0U);

    (void)rtc_wakeup_disable();
    (void)rtc_wakeup_config(RTC_WUT_CLK_CK_SPRE, 2U);
    rtc_flag_clear(RTC_FLAG_WUTF);
    rtc_it_enable(RTC_IT_WUT);
    (void)rtc_wakeup_enable();

    exti_flag_clear(EXTI_LINE_20);
    exti_cfg_default(&exti);
    exti.lines   = EXTI_LINE_20;
    exti.mode    = EXTI_MODE_INTERRUPT;
    exti.trigger = EXTI_TRIG_RISING;
    exti.enable  = true;
    exti_init(&exti);
}

void RTC_IRQHandler(void)
{
    rtc_flag_clear(RTC_FLAG_WUTF);
    exti_flag_clear(EXTI_LINE_20);
}

static void rcc_clk_config(void)
{
    rcc_deinit();
    rcc_hse_enable();
    rcc_flag_wait(RCC_FLAG_HSERDY, true);

    rcc_pll_disable();

    flash_unlock();
    flash_latency_set(FLASH_LATENCY_2WS);
    flash_lock();

    rcc_pll_config(RCC_PLL_SRC_HSE, 6U);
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
