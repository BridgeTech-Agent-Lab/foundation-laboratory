/* SPDX-License-Identifier: MPL-2.0 */
#pragma once

#include <stdint.h>

enum { FM_MEASUREMENT_WINDOW = 1024u };

typedef struct {
    uint32_t count;
    uint32_t peak_q15;
    uint32_t square_sum_q10;
    int32_t min_q15;
    int32_t max_q15;
    int32_t sum_q15;
    uint8_t clipped;
} FmMeasurement;

typedef struct {
    FmMeasurement left;
    FmMeasurement right;
} FmStereoMeasurement;

typedef struct {
    FmStereoMeasurement current;
    FmStereoMeasurement completed;
    uint8_t ready;
} FmMeasurementBank;

static inline void fm_measurement_clear(FmMeasurement *measurement)
{
    measurement->count = 0u;
    measurement->peak_q15 = 0u;
    measurement->square_sum_q10 = 0u;
    measurement->min_q15 = 0;
    measurement->max_q15 = 0;
    measurement->sum_q15 = 0;
    measurement->clipped = 0u;
}

static inline void fm_measurement_bank_init(FmMeasurementBank *bank)
{
    fm_measurement_clear(&bank->current.left);
    fm_measurement_clear(&bank->current.right);
    fm_measurement_clear(&bank->completed.left);
    fm_measurement_clear(&bank->completed.right);
    bank->ready = 0u;
}

static inline uint32_t fm_measurement_abs(int32_t value)
{
    return value < 0 ? (uint32_t)(-value) : (uint32_t)value;
}

static inline void fm_measurement_add(FmMeasurement *measurement,
                                      int32_t sample_q23)
{
    int32_t sample_q15 = sample_q23 / 256;
    int32_t sample_q10;
    uint32_t magnitude;

    if (sample_q15 < -32768)
        sample_q15 = -32768;
    if (sample_q15 > 32767)
        sample_q15 = 32767;
    sample_q10 = sample_q15 / 32;
    magnitude = fm_measurement_abs(sample_q15);
    if (!measurement->count) {
        measurement->min_q15 = sample_q15;
        measurement->max_q15 = sample_q15;
    } else {
        if (sample_q15 < measurement->min_q15)
            measurement->min_q15 = sample_q15;
        if (sample_q15 > measurement->max_q15)
            measurement->max_q15 = sample_q15;
    }
    if (magnitude > measurement->peak_q15)
        measurement->peak_q15 = magnitude;
    measurement->sum_q15 += sample_q15;
    measurement->square_sum_q10 +=
        (uint32_t)(sample_q10 * sample_q10);
    if (sample_q23 <= -8388608 || sample_q23 >= 8388607)
        measurement->clipped = 1u;
    measurement->count++;
}

static inline void fm_measurement_bank_add_stereo(FmMeasurementBank *bank,
                                                  int32_t left_q23,
                                                  int32_t right_q23)
{
    fm_measurement_add(&bank->current.left, left_q23);
    fm_measurement_add(&bank->current.right, right_q23);
    if (bank->current.left.count >= FM_MEASUREMENT_WINDOW) {
        bank->completed = bank->current;
        bank->ready = 1u;
        fm_measurement_clear(&bank->current.left);
        fm_measurement_clear(&bank->current.right);
    }
}

static inline void fm_measurement_bank_add(FmMeasurementBank *bank,
                                            int32_t sample_q23)
{
    fm_measurement_bank_add_stereo(bank, sample_q23, sample_q23);
}

static inline int32_t fm_measurement_isqrt(uint32_t value)
{
    uint32_t root = 0u;
    uint32_t bit = 1u << 30;

    while (bit > value)
        bit >>= 2;
    while (bit) {
        if (value >= root + bit) {
            value -= root + bit;
            root = (root >> 1) + bit;
        } else {
            root >>= 1;
        }
        bit >>= 2;
    }
    return (int32_t)root;
}

static inline int32_t fm_measurement_mean_q23(const FmMeasurement *measurement)
{
    if (!measurement->count)
        return 0;
    return (measurement->sum_q15 / (int32_t)measurement->count) * 256;
}

static inline int32_t fm_measurement_peak_q23(const FmMeasurement *measurement)
{
    return (int32_t)(measurement->peak_q15 * 256u);
}

static inline int32_t fm_measurement_peak_to_peak_q23(
    const FmMeasurement *measurement)
{
    if (!measurement->count)
        return 0;
    return (measurement->max_q15 - measurement->min_q15) * 256;
}

static inline int32_t fm_measurement_rms_q23(const FmMeasurement *measurement)
{
    uint32_t mean_square;

    if (!measurement->count)
        return 0;
    mean_square = measurement->square_sum_q10 / measurement->count;
    return fm_measurement_isqrt(mean_square) * 8192;
}
