/**
 * @file    main.c
 * @brief   RTC calendar set/get and backup domain reset example.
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

static const char *const s_weekdays[8] = {
    "", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"
};

static void rcc_clk_config(void);
static void uart_config(uint32_t baud);
static void rtc_config(void);
static void rtc_reset_bkp(void);
static void rtc_update_time(uint8_t hours, uint8_t minutes, uint8_t seconds);

int main(void)
{
    rcc_clocks_t clocks;
    rtc_time_t   cur_time;
    rtc_date_t   cur_date;

    rcc_clk_config();
    delay_init();
    uart_config(115200UL);
    rcc_clocks_get(&clocks);

    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK: %3.1fMhz\n",
                 (float)clocks.sysclk / 1000000.0f,
                 (float)clocks.hclk / 1000000.0f,
                 (float)clocks.pclk / 1000000.0f);

    bsp_log_info("RTC_SET_GET_TIM\n");
    bsp_log_info("Send '0' to update time to 12:15:07\n");
    bsp_log_info("Send '1' to reset backup domain\n");

    rtc_config();

    while (1) {
        delay_ms(500U);
        delay_ms(500U);

        rtc_time_get(&cur_time);
        rtc_date_get(&cur_date);
        bsp_log_info("20%02u-%02u-%02u %02u:%02u:%02u %s\n",
                     (unsigned int)cur_date.year,
                     (unsigned int)cur_date.month,
                     (unsigned int)cur_date.day,
                     (unsigned int)cur_time.hours,
                     (unsigned int)cur_time.minutes,
                     (unsigned int)cur_time.seconds,
                     s_weekdays[cur_date.weekday & 0x7U]);

        if (usart_flag_get(USART1, USART_FLAG_RXNE)) {
            uint8_t cmd = (uint8_t)usart_data_recv(USART1);
            if (cmd == '0') {
                bsp_log_info("Update RTC time to 12:15:07\n");
                rtc_update_time(12U, 15U, 7U);
            } else if (cmd == '1') {
                bsp_log_info("Reset backup domain and reconfigure RTC to 03:04:05\n");
                rtc_reset_bkp();
                rtc_config();
            }
        }
    }
}

static void rtc_reset_bkp(void)
{
    rcc_apb1_clock_enable(RCC_APB1_PWR);
    pwr_backup_access_enable();
    rcc_backup_reset_enable();
    rcc_backup_reset_disable();
    pwr_backup_access_enable();
}

static void rtc_update_time(uint8_t hours, uint8_t minutes, uint8_t seconds)
{
    rtc_time_t time;
    rtc_date_t date;

    rcc_apb1_clock_enable(RCC_APB1_PWR);
    pwr_backup_access_enable();

    time.ampm    = RTC_AM;
    time.hours   = hours;
    time.minutes = minutes;
    time.seconds = seconds;
    (void)rtc_time_set(&time);

    date.weekday = 2U;
    date.day     = 1U;
    date.month   = 10U;
    date.year    = 24U;
    (void)rtc_date_set(&date);
}

static void rtc_config(void)
{
    rtc_cfg_t  cfg;
    rtc_time_t time;
    rtc_date_t date;

    rtc_reset_bkp();

    rcc_lse_enable();
    rcc_flag_wait(RCC_FLAG_LSERDY, true);
    rcc_rtc_clock_source_set(RCC_RTC_SRC_LSE);
    rcc_rtc_clock_enable();
    (void)rtc_synchro_wait();

    rtc_cfg_default(&cfg);
    cfg.asynch_prediv = 127U;
    cfg.synch_prediv  = 255U;
    cfg.hour_fmt      = RTC_HOUR_FMT_24;
    (void)rtc_init(&cfg);

    time.ampm    = RTC_AM;
    time.hours   = 3U;
    time.minutes = 4U;
    time.seconds = 5U;
    (void)rtc_time_set(&time);

    date.weekday = 6U;
    date.day     = 15U;
    date.month   = 1U;
    date.year    = 22U;
    (void)rtc_date_set(&date);

    rtc_backup_write(0U, 0xA5A5A5A5UL);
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
