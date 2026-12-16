/**
 * @file    mh2030b_rtc.h
 * @brief   RTC peripheral driver interface for MH2030B series MCUs.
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

#ifndef MH2030B_RTC_H
#define MH2030B_RTC_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh2030b.h"

#define RTC_BKP_IDX_VALID(x)       ((x) < RTC_BKP_COUNT)
#define RTC_ASYNCH_PREDIV_VALID(x) ((x) <= 0x7FU)
#define RTC_SYNCH_PREDIV_VALID(x)  ((x) <= 0x7FFFU)

/* RTC interrupt enable bitmasks (CR bits + virtual tamper bit) */
#define RTC_IT_ALRA      RTC_CR_ALRAIE_MASK
#define RTC_IT_WUT       RTC_CR_WUTIE_MASK
#define RTC_IT_TS        RTC_CR_TSIE_MASK
#define RTC_IT_TAMPER    MH_BIT(31U)

/** @brief Bitwise OR of RTC_IT_* constants. */
typedef uint32_t rtc_it_mask_t;

#define RTC_IT_ALL_MASK  (RTC_IT_ALRA | RTC_IT_WUT | RTC_IT_TS | RTC_IT_TAMPER)

/* RTC status flags (ISR bits) */
#define RTC_FLAG_ALRAWF  RTC_ISR_ALRAWF_MASK
#define RTC_FLAG_WUTWF   RTC_ISR_WUTWF_MASK
#define RTC_FLAG_SHPF    RTC_ISR_SHPF_MASK
#define RTC_FLAG_INITS   RTC_ISR_INITS_MASK
#define RTC_FLAG_RSF     RTC_ISR_RSF_MASK
#define RTC_FLAG_INITF   RTC_ISR_INITF_MASK
#define RTC_FLAG_ALRAF   RTC_ISR_ALRAF_MASK
#define RTC_FLAG_WUTF    RTC_ISR_WUTF_MASK
#define RTC_FLAG_TSF     RTC_ISR_TSF_MASK
#define RTC_FLAG_TSOVF   RTC_ISR_TSOVF_MASK
#define RTC_FLAG_TAMP1F  RTC_ISR_TAMP1F_MASK
#define RTC_FLAG_TAMP2F  RTC_ISR_TAMP2F_MASK
#define RTC_FLAG_RECALPF RTC_ISR_RECALPF_MASK

/** @brief Bitwise OR of RTC_FLAG_* constants. */
typedef uint32_t rtc_flag_mask_t;

#define RTC_FLAG_ALL_MASK \
    (RTC_FLAG_ALRAWF | RTC_FLAG_WUTWF | RTC_FLAG_SHPF | RTC_FLAG_INITS | RTC_FLAG_RSF | \
     RTC_FLAG_INITF | RTC_FLAG_ALRAF | RTC_FLAG_WUTF | RTC_FLAG_TSF | RTC_FLAG_TSOVF | \
     RTC_FLAG_TAMP1F | RTC_FLAG_TAMP2F | RTC_FLAG_RECALPF)

/**
 * @brief RTC hour format.
 */
typedef enum {
    RTC_HOUR_FMT_24 = 0U,
    RTC_HOUR_FMT_12 = 1U
} rtc_hour_fmt_t;

#define RTC_HOUR_FMT_VALID(x) (((x) == RTC_HOUR_FMT_24) || ((x) == RTC_HOUR_FMT_12))

/**
 * @brief RTC AM/PM indicator for 12-hour format.
 */
typedef enum {
    RTC_AM = 0U,
    RTC_PM = 1U
} rtc_ampm_t;

#define RTC_AMPM_VALID(x) (((x) == RTC_AM) || ((x) == RTC_PM))

/**
 * @brief RTC wakeup clock selection.
 */
typedef enum {
    RTC_WUT_CLK_RTCCLK_DIV16 = 0U,
    RTC_WUT_CLK_RTCCLK_DIV8  = 1U,
    RTC_WUT_CLK_RTCCLK_DIV4  = 2U,
    RTC_WUT_CLK_RTCCLK_DIV2  = 3U,
    RTC_WUT_CLK_CK_SPRE      = 4U,
    RTC_WUT_CLK_CK_SPRE_EXT  = 6U
} rtc_wut_clk_t;

#define RTC_WUT_CLK_VALID(x) \
    (((x) == RTC_WUT_CLK_RTCCLK_DIV16) || ((x) == RTC_WUT_CLK_RTCCLK_DIV8) || \
     ((x) == RTC_WUT_CLK_RTCCLK_DIV4) || ((x) == RTC_WUT_CLK_RTCCLK_DIV2) || \
     ((x) == RTC_WUT_CLK_CK_SPRE) || ((x) == RTC_WUT_CLK_CK_SPRE_EXT))

/**
 * @brief RTC prescaler and format configuration.
 */
typedef struct {
    rtc_hour_fmt_t hour_fmt;      /*!< 12-hour or 24-hour format */
    uint8_t        asynch_prediv; /*!< Asynchronous prescaler (0..127) */
    uint16_t       synch_prediv;  /*!< Synchronous prescaler (0..32767) */
} rtc_cfg_t;

/**
 * @brief RTC time structure (binary values).
 */
typedef struct {
    uint8_t    hours;   /*!< 0..23 (24h) or 1..12 (12h) */
    uint8_t    minutes; /*!< 0..59 */
    uint8_t    seconds; /*!< 0..59 */
    rtc_ampm_t ampm;    /*!< AM/PM indicator (12h mode) */
} rtc_time_t;

/**
 * @brief RTC date structure (binary values).
 */
typedef struct {
    uint8_t weekday; /*!< 1 = Monday .. 7 = Sunday */
    uint8_t month;   /*!< 1..12 */
    uint8_t day;     /*!< 1..31 */
    uint8_t year;    /*!< 0..99 */
} rtc_date_t;

/**
 * @brief Unlock RTC register write protection via the WPR key sequence.
 */
void rtc_write_protect_disable(void);

/**
 * @brief Re-enable RTC register write protection.
 */
void rtc_write_protect_enable(void);

/**
 * @brief Enter RTC initialization mode and wait for INITF to assert.
 * @retval MH_OK           Initialization mode active.
 * @retval MH_ERR_TIMEOUT  Timed out waiting for INITF.
 */
mh_status_t rtc_init_mode_enter(void);

/**
 * @brief Exit RTC initialization mode so the calendar resumes counting.
 */
void rtc_init_mode_exit(void);

/**
 * @brief Wait for RTC calendar shadow registers to synchronize with APB.
 * @retval MH_OK           Shadow registers synchronized.
 * @retval MH_ERR_TIMEOUT  Timed out waiting for RSF.
 */
mh_status_t rtc_synchro_wait(void);

/**
 * @brief Fill an rtc_cfg_t structure with default 24-hour 32.768 kHz prescalers.
 * @param cfg  Pointer to RTC configuration structure.
 */
void rtc_cfg_default(rtc_cfg_t *cfg);

/**
 * @brief Initialize RTC hour format and prescalers.
 * @param cfg  Pointer to RTC configuration structure.
 * @retval MH_OK           Initialization succeeded.
 * @retval MH_ERR_PARAM    @p cfg is NULL.
 * @retval MH_ERR_TIMEOUT  Timed out entering initialization mode.
 */
mh_status_t rtc_init(const rtc_cfg_t *cfg);

/**
 * @brief Set the RTC calendar time.
 * @param time  Pointer to binary time structure.
 * @retval MH_OK           Time updated and synchronized.
 * @retval MH_ERR_PARAM    @p time is NULL.
 * @retval MH_ERR_TIMEOUT  Timed out entering init mode or syncing.
 */
mh_status_t rtc_time_set(const rtc_time_t *time);

/**
 * @brief Read the current RTC calendar time.
 * @param time  Pointer to binary time structure to populate.
 */
void rtc_time_get(rtc_time_t *time);

/**
 * @brief Set the RTC calendar date.
 * @param date  Pointer to binary date structure.
 * @retval MH_OK           Date updated and synchronized.
 * @retval MH_ERR_PARAM    @p date is NULL.
 * @retval MH_ERR_TIMEOUT  Timed out entering init mode or syncing.
 */
mh_status_t rtc_date_set(const rtc_date_t *date);

/**
 * @brief Read the current RTC calendar date.
 * @param date  Pointer to binary date structure to populate.
 */
void rtc_date_get(rtc_date_t *date);

/**
 * @brief Enable the RTC wakeup timer.
 * @retval MH_OK  Wakeup timer enabled.
 */
mh_status_t rtc_wakeup_enable(void);

/**
 * @brief Disable the RTC wakeup timer and wait for WUTWF.
 * @retval MH_OK           Wakeup timer disabled.
 * @retval MH_ERR_TIMEOUT  Timed out waiting for WUTWF.
 */
mh_status_t rtc_wakeup_disable(void);

/**
 * @brief Write a 32-bit value to an RTC backup register.
 * @param reg_idx  Backup register index (0..4).
 * @param data     32-bit value to store.
 */
void rtc_backup_write(uint8_t reg_idx, uint32_t data);

/**
 * @brief Read a 32-bit value from an RTC backup register.
 * @param reg_idx  Backup register index (0..4).
 * @retval Stored 32-bit value (or 0 if index is out of range).
 */
uint32_t rtc_backup_read(uint8_t reg_idx);

/**
 * @brief Enable RTC interrupt sources.
 * @param it_mask  Bitmask of RTC_IT_* sources to enable.
 */
void rtc_it_enable(rtc_it_mask_t it_mask);

/**
 * @brief Disable RTC interrupt sources.
 * @param it_mask  Bitmask of RTC_IT_* sources to disable.
 */
void rtc_it_disable(rtc_it_mask_t it_mask);

/**
 * @brief Check whether an RTC status flag in ISR is set.
 * @param flag  RTC_FLAG_* flag to test.
 * @retval true   Flag is set.
 * @retval false  Flag is clear.
 */
bool rtc_flag_get(rtc_flag_mask_t flag);

/**
 * @brief Clear RTC status flags, including Alarm A and wakeup timer pending flags.
 * @param flags  Status mask, e.g. RTC_FLAG_ALRAF or RTC_FLAG_WUTF for pending interrupts.
 */
void rtc_flag_clear(rtc_flag_mask_t flags);

#define RTC_ALARM_MASK_NONE       (0UL)
#define RTC_ALARM_MASK_DATEWEEK   MH_BIT(31U)
#define RTC_ALARM_MASK_HOURS      MH_BIT(23U)
#define RTC_ALARM_MASK_MINUTES    MH_BIT(15U)
#define RTC_ALARM_MASK_SECONDS    MH_BIT(7U)
#define RTC_ALARM_MASK_ALL        (RTC_ALARM_MASK_DATEWEEK | RTC_ALARM_MASK_HOURS | \
                                   RTC_ALARM_MASK_MINUTES | RTC_ALARM_MASK_SECONDS)
typedef uint32_t rtc_alarm_mask_t;

typedef struct {
    rtc_time_t       time;
    rtc_alarm_mask_t mask;
    bool             weekday_sel;
    uint8_t          date_weekday;
} rtc_alarm_cfg_t;

/** @brief Fill an Alarm A configuration with midnight and all calendar fields masked. */
void rtc_alarm_cfg_default(rtc_alarm_cfg_t *alarm);

/** @brief Configure Alarm A with binary calendar fields while the alarm is disabled. */
mh_status_t rtc_alarm_set(const rtc_alarm_cfg_t *alarm);

/** @brief Read the programmed Alarm A configuration as binary calendar fields. */
void rtc_alarm_get(rtc_alarm_cfg_t *alarm);

/** @brief Enable Alarm A. */
mh_status_t rtc_alarm_enable(void);

/** @brief Disable Alarm A. */
mh_status_t rtc_alarm_disable(void);

/** @brief Set the Alarm A subsecond value and number of compared bits with Alarm A disabled. */
mh_status_t rtc_alarm_subsecond_config(uint16_t subsecond, uint8_t compare_bits);

/** @brief Read the Alarm A subsecond comparison value. */
uint16_t rtc_alarm_subsecond_get(void);

/** @brief Read the live subsecond counter and release the calendar shadow lock. */
uint16_t rtc_subsecond_get(void);

/** @brief Read the programmed wakeup timer reload value. */
uint16_t rtc_wakeup_counter_get(void);

/** @brief Configure the wakeup clock and reload while preserving the timer enable state. */
mh_status_t rtc_wakeup_config(rtc_wut_clk_t clk_src, uint16_t counter);

/** @brief Return whether an enabled selected RTC interrupt is pending. */
bool rtc_it_flag_get(rtc_it_mask_t interrupts);

/** @brief Clear pending status flags corresponding to the specified RTC interrupts. */
void rtc_it_flag_clear(rtc_it_mask_t it_flags);

/** @brief Reset RTC configuration and calendar while preserving backup data and the clock source. */
mh_status_t rtc_deinit(void);

typedef uint32_t rtc_tamper_mask_t;
#define RTC_TAMPER_1       RTC_TAFCR_TAMP1E_MASK
#define RTC_TAMPER_2       RTC_TAFCR_TAMP2E_MASK
#define RTC_TAMPER_ALL     (RTC_TAMPER_1 | RTC_TAMPER_2)
#define RTC_TAMPER_VALID(x) (((x) != 0UL) && (((x) & ~RTC_TAMPER_ALL) == 0UL))

typedef enum {
    RTC_EDGE_RISING  = 0U,
    RTC_EDGE_FALLING = 1U
} rtc_edge_t;

#define RTC_EDGE_VALID(x) (((x) == RTC_EDGE_RISING) || ((x) == RTC_EDGE_FALLING))

typedef enum {
    RTC_TAMPER_NO_FILTER = 0U,
    RTC_TAMPER_FILTER_2  = 1U,
    RTC_TAMPER_FILTER_4  = 2U,
    RTC_TAMPER_FILTER_8  = 3U
} rtc_tamper_filter_t;

#define RTC_TAMPER_FILTER_VALID(x) ((uint32_t)(x) <= (uint32_t)RTC_TAMPER_FILTER_8)

typedef enum {
    RTC_TAMPER_SAMPLE_DIV32768 = 0U,
    RTC_TAMPER_SAMPLE_DIV16384 = 1U,
    RTC_TAMPER_SAMPLE_DIV8192  = 2U,
    RTC_TAMPER_SAMPLE_DIV4096  = 3U,
    RTC_TAMPER_SAMPLE_DIV2048  = 4U,
    RTC_TAMPER_SAMPLE_DIV1024  = 5U,
    RTC_TAMPER_SAMPLE_DIV512   = 6U,
    RTC_TAMPER_SAMPLE_DIV256   = 7U
} rtc_tamper_sample_t;

#define RTC_TAMPER_SAMPLE_VALID(x) ((uint32_t)(x) <= (uint32_t)RTC_TAMPER_SAMPLE_DIV256)

typedef enum {
    RTC_TAMPER_PRECHARGE_1 = 0U,
    RTC_TAMPER_PRECHARGE_2 = 1U,
    RTC_TAMPER_PRECHARGE_4 = 2U,
    RTC_TAMPER_PRECHARGE_8 = 3U
} rtc_tamper_precharge_t;

#define RTC_TAMPER_PRECHARGE_VALID(x) ((uint32_t)(x) <= (uint32_t)RTC_TAMPER_PRECHARGE_8)

typedef struct {
    rtc_time_t time;
    uint8_t    weekday;
    uint8_t    month;
    uint8_t    day;
    uint16_t   subsecond;
} rtc_timestamp_t;

typedef enum {
    RTC_OUTPUT_OFF     = 0U,
    RTC_OUTPUT_ALARM_A = 1U,
    RTC_OUTPUT_WAKEUP  = 3U
} rtc_output_t;

#define RTC_OUTPUT_VALID(x) \
    (((x) == RTC_OUTPUT_OFF) || ((x) == RTC_OUTPUT_ALARM_A) || ((x) == RTC_OUTPUT_WAKEUP))

typedef enum {
    RTC_CALIBRATION_OUTPUT_512HZ = 0U,
    RTC_CALIBRATION_OUTPUT_1HZ   = 1U
} rtc_calibration_output_t;

typedef enum {
    RTC_CALIBRATION_PERIOD_32S = 0U,
    RTC_CALIBRATION_PERIOD_16S = 1U,
    RTC_CALIBRATION_PERIOD_8S  = 2U
} rtc_calibration_period_t;

/** @brief Populate an rtc_time_t structure with default values (00:00:00, AM). */
void rtc_time_default(rtc_time_t *time);

/** @brief Populate an rtc_date_t structure with default values (Monday, Jan 1, 2000). */
void rtc_date_default(rtc_date_t *date);

/** @brief Select the wakeup timer clock source independently (requires wakeup disabled). */
void rtc_wakeup_clock_set(rtc_wut_clk_t clk_src);

/** @brief Set the 16-bit wakeup timer auto-reload value independently (requires wakeup disabled). */
void rtc_wakeup_counter_set(uint16_t counter);

/** @brief Configure the timestamp input edge and enable or disable timestamp capture. */
void rtc_timestamp_config(rtc_edge_t edge, bool enable);

/** @brief Read the latched timestamp. Clear TSF after consuming the result. */
void rtc_timestamp_get(rtc_timestamp_t *timestamp);

/** @brief Read the latched timestamp subsecond counter. */
uint16_t rtc_timestamp_subsecond_get(void);

/** @brief Enable or disable the selected tamper inputs. */
void rtc_tamper_enable_set(rtc_tamper_mask_t inputs, bool enable);

/** @brief Select rising/falling edge without filtering, or active low/high level with filtering. */
void rtc_tamper_trigger_set(rtc_tamper_mask_t inputs, bool falling_or_high);

/** @brief Configure the common tamper filter, sample divider, precharge time and pull-up. */
void rtc_tamper_sampling_config(rtc_tamper_filter_t filter, rtc_tamper_sample_t sample,
                                rtc_tamper_precharge_t precharge, bool pullup);

/** @brief Enable or disable timestamp capture from tamper events. */
void rtc_tamper_timestamp_set(bool enable);

/** @brief Set or clear the daylight saving store flag and request a one-hour adjustment. */
void rtc_daylight_saving_adjust(bool add_hour, bool store);

/** @brief Read the daylight saving store flag. */
bool rtc_daylight_saving_stored_get(void);

/** @brief Select the RTC output source, active polarity and output driver. */
void rtc_output_config(rtc_output_t source, bool active_low, bool push_pull);

/** @brief Configure the calibration output frequency and enable state. */
void rtc_calibration_output_config(rtc_calibration_output_t frequency, bool enable);

/** @brief Apply smooth calibration outside initialization mode. */
mh_status_t rtc_smooth_calibration_config(rtc_calibration_period_t period, bool add_pulses,
                                          uint16_t subtract_pulses);

/** @brief Shift the RTC calendar by a fraction of a second. */
mh_status_t rtc_shift(bool add_second, uint16_t subtract_subseconds);

/** @brief Configure use of the RTC shadow registers. */
mh_status_t rtc_shadow_bypass_set(bool enable);

/** @brief Configure the external reference clock detector with the default RTC prescalers. */
mh_status_t rtc_reference_clock_set(bool enable);

#ifdef __cplusplus
}
#endif

#endif /* MH2030B_RTC_H */
