/* SPDX-License-Identifier: MPL-2.0 */
#include "app.h"

#include "version.h"
#include "framework/encoder.h"
#include "framework/instrument.c"
#include "framework/lfo.h"
#include "framework/touch.h"

enum {
    LAB_SAMPLE_RATE_HZ = 44100u,
    LAB_SINE = 0u,
    LAB_TRIANGLE = 1u,
    LAB_SQUARE = 2u,
    LAB_WAVEFORM_COUNT = 3u,
    LAB_FREQUENCY_MIN_HZ = 20u,
    LAB_FREQUENCY_MAX_HZ = 10000u,
    LAB_DEFAULT_FREQUENCY_HZ = 440u,
    LAB_FINE_OFFSET_MIN_MILLIHZ = -1000,
    LAB_FINE_OFFSET_MAX_MILLIHZ = 1000,
    LAB_MILLIHZ_PER_HZ = 1000u
};

static uint32_t laboratory_phase;
static uint32_t laboratory_phase_increment;
static uint32_t laboratory_previous_buttons;
static uint32_t laboratory_output_peak;
static FmEncoderAcceleration laboratory_encoder_acceleration[NE];
static uint32_t laboratory_duty_point;
static uint32_t laboratory_triangle_rise_scale;
static uint32_t laboratory_triangle_fall_scale;
static uint32_t laboratory_sine_rise_scale;
static uint32_t laboratory_sine_fall_scale;
static uint8_t laboratory_waveform;
static uint8_t laboratory_running;
static uint8_t laboratory_duty_cycle;
static uint32_t laboratory_coarse_frequency_hz;
static int32_t laboratory_fine_offset_millihz;
static uint32_t laboratory_frequency_millihz;
static uint32_t laboratory_frequency_hz;

static const char *laboratory_waveform_name(uint8_t waveform)
{
    static const char *const names[LAB_WAVEFORM_COUNT] = {
        "SINE", "TRIANGLE", "SQUARE"
    };
    return waveform < LAB_WAVEFORM_COUNT ? names[waveform] : "?";
}

static int32_t laboratory_sine_q15(uint32_t phase);

/* The shared LFO helper is intentionally limited to 20 Hz.  The Laboratory
 * needs an audio-rate test oscillator, so calculate its Q0.32 increment with
 * bounded fixed-point refinement during configuration, never in the audio
 * callback. */
static uint32_t laboratory_phase_increment_for_frequency(
    uint32_t frequency_millihz)
{
    const uint32_t sample_rate_millihz =
        LAB_SAMPLE_RATE_HZ * LAB_MILLIHZ_PER_HZ;
    uint32_t remainder = frequency_millihz % sample_rate_millihz;
    uint32_t increment = frequency_millihz / sample_rate_millihz;

    for (uint32_t bit = 0u; bit < 32u; ++bit) {
        remainder <<= 1;
        increment <<= 1;
        if (remainder >= sample_rate_millihz) {
            remainder -= sample_rate_millihz;
            increment |= 1u;
        }
    }
    return increment;
}

static int32_t laboratory_waveform_q15(uint32_t phase, uint8_t waveform)
{
    switch (waveform) {
    case LAB_SINE:
        return laboratory_sine_q15(phase);
    case LAB_TRIANGLE:
    {
        uint32_t position = phase >> 16;
        uint32_t level;

        if (position < laboratory_duty_point) {
            level = (position * laboratory_triangle_rise_scale) >> 16;
            return (int32_t)level - 32768;
        }
        level = ((position - laboratory_duty_point) *
                 laboratory_triangle_fall_scale) >> 16;
        return 32767 - (int32_t)level;
    }
    case LAB_SQUARE:
        return phase < ((uint32_t)laboratory_duty_cycle << 25)
            ? 32767 : -32768;
    default:
        return 0;
    }
}

static int32_t laboratory_sine_q15(uint32_t phase)
{
    uint32_t position = phase >> 16;
    uint32_t shaped_phase;

    if (position < laboratory_duty_point) {
        shaped_phase = (position * laboratory_sine_rise_scale) >> 16;
    } else {
        shaped_phase = 32768u + ((position - laboratory_duty_point) *
                                 laboratory_sine_fall_scale >> 16);
    }
    return fm_lfo_sine_q15(shaped_phase << 16);
}

static void laboratory_update_duty_shape(void)
{
    uint32_t rise = ((uint32_t)laboratory_duty_cycle * 65535u) / 127u;
    uint32_t fall = 65535u - rise;

    if (!rise)
        rise = 1u;
    if (!fall)
        fall = 1u;
    laboratory_duty_point = rise;
    laboratory_triangle_rise_scale = (65535u << 16) / rise;
    laboratory_triangle_fall_scale = (65535u << 16) / fall;
    laboratory_sine_rise_scale = (32768u << 16) / rise;
    laboratory_sine_fall_scale = (32768u << 16) / fall;
}

static void laboratory_update_frequency(void)
{
    int32_t frequency_millihz =
        (int32_t)(laboratory_coarse_frequency_hz * LAB_MILLIHZ_PER_HZ) +
        laboratory_fine_offset_millihz;
    const int32_t minimum =
        (int32_t)(LAB_FREQUENCY_MIN_HZ * LAB_MILLIHZ_PER_HZ);
    const int32_t maximum =
        (int32_t)(LAB_FREQUENCY_MAX_HZ * LAB_MILLIHZ_PER_HZ);

    if (frequency_millihz < minimum)
        frequency_millihz = minimum;
    if (frequency_millihz > maximum)
        frequency_millihz = maximum;
    laboratory_frequency_millihz = (uint32_t)frequency_millihz;
    laboratory_frequency_hz = laboratory_frequency_millihz /
        LAB_MILLIHZ_PER_HZ;
    laboratory_phase_increment = laboratory_phase_increment_for_frequency(
        laboratory_frequency_millihz);
}

void app_init(void)
{
    laboratory_phase = 0u;
    laboratory_previous_buttons = 0u;
    laboratory_output_peak = 0u;
    for (uint32_t index = 0u; index < NE; ++index)
        laboratory_encoder_acceleration[index] = (FmEncoderAcceleration){0};
    laboratory_waveform = LAB_SINE;
    laboratory_running = 0u;
    laboratory_duty_cycle = 64u;
    laboratory_coarse_frequency_hz = LAB_DEFAULT_FREQUENCY_HZ;
    laboratory_fine_offset_millihz = 0;
    laboratory_update_duty_shape();
    laboratory_update_frequency();
}

void app_render(int32_t *lr, uint32_t n, uint32_t master_q12)
{
    const uint32_t master = master_q12 > 4096u ? 4096u : master_q12;

    for (uint32_t index = 0u; index < n; ++index) {
        int32_t sample_q15 = laboratory_running
            ? laboratory_waveform_q15(laboratory_phase, laboratory_waveform)
            : 0;
        /* Q15 -> Q23, with master_q12 folded in before the final scale so
         * the callback never multiplies two large Q-format values. */
        int32_t output = (sample_q15 * (int32_t)master) / 16;
        uint32_t magnitude = output < 0
            ? (uint32_t)(-output) : (uint32_t)output;

        if (magnitude > laboratory_output_peak)
            laboratory_output_peak = magnitude;
        lr[2u * index] = output;
        lr[2u * index + 1u] = output;
        if (laboratory_running)
            laboratory_phase += laboratory_phase_increment;
    }
}

void app_panic(void)
{
    app_init();
}

void app_ui_init(void)
{
    fm_touch_enable();
    lcd_fill(0, 0, 240, 240, C_BLACK);
}

static void laboratory_update_lights(void)
{
    const uint32_t play = 1u << B_PLAY;

    plat_lights(laboratory_running ? play : 0u, 0u, 0u, 0u, 1u);
    plat_lights_mid(0u, 0u);
}

static void laboratory_int_text(int32_t value, char *out)
{
    char digits[12];
    int count = 0;
    uint32_t magnitude = (uint32_t)(value < 0 ? -value : value);

    do {
        digits[count++] = (char)('0' + magnitude % 10u);
        magnitude /= 10u;
    } while (magnitude && count < (int)sizeof(digits));
    if (value < 0)
        *out++ = '-';
    while (count)
        *out++ = digits[--count];
    *out = 0;
}

static void laboratory_millihz_text(uint32_t value, char *out)
{
    laboratory_int_text((int32_t)(value / LAB_MILLIHZ_PER_HZ), out);
    while (*out)
        ++out;
    *out++ = '.';
    *out++ = (char)('0' + (value / 100u) % 10u);
    *out++ = (char)('0' + (value / 10u) % 10u);
    *out++ = (char)('0' + value % 10u);
    *out = 0;
}

static void laboratory_signed_millihz_text(int32_t value, char *out)
{
    if (value >= 0)
        *out++ = '+';
    else {
        *out++ = '-';
        value = -value;
    }
    laboratory_millihz_text((uint32_t)value, out);
}

static void laboratory_draw_ui(void)
{
    char peak[16];
    char duty[16];
    char frequency[16];
    char fine[16];

    laboratory_int_text((int32_t)laboratory_output_peak, peak);
    laboratory_int_text((int32_t)laboratory_duty_cycle, duty);
    laboratory_millihz_text(laboratory_frequency_millihz, frequency);
    laboratory_signed_millihz_text(laboratory_fine_offset_millihz, fine);

    cv_begin(240u, 240u, C_BLACK);
    cv_rect(9, 8, 222, 224, C_DIM);
    cv_rect(11, 10, 218, 220, C_BLACK);
    cv_text(20, 28, &FONT_B, "LABORATORY", C_HI);
    cv_text(20, 62, &FONT_XS, "WAVEFORM", C_GRAY);
    cv_text(20, 82, &FONT_M,
            laboratory_waveform_name(laboratory_waveform), C_HI);
    cv_text(20, 126, &FONT_XS, "FREQUENCY", C_GRAY);
    cv_text(20, 146, &FONT_B, frequency, C_HI);
    cv_text(100, 146, &FONT_XS, "Hz", C_GRAY);
    cv_text(148, 62, &FONT_XS, "FINE", C_GRAY);
    cv_text(148, 82, &FONT_B, fine, C_HI);
    cv_text(148, 126, &FONT_XS, "DUTY", C_GRAY);
    cv_text(148, 146, &FONT_B, duty, C_HI);
    cv_text(20, 180, &FONT_XS, "PEAK", C_GRAY);
    cv_text(20, 200, &FONT_B, peak, C_HI);
    cv_text(148, 180, &FONT_XS, "STATE", C_GRAY);
    cv_text(148, 200, &FONT_B,
            laboratory_running ? "RUN" : "STOP",
            laboratory_running ? C_HI : C_DIM);
    cv_text(20, 220, &FONT_XS, "K1 COARSE  K2 FINE", C_GRAY);
    cv_blit(0, 0);
}

static void laboratory_update_encoders(void)
{
    int32_t preset_delta = fm_encoder_accelerated_delta(
        &laboratory_encoder_acceleration[EN_PRESET], plat_enc(EN_PRESET));
    int32_t algorithm_delta = fm_encoder_accelerated_delta(
        &laboratory_encoder_acceleration[EN_ALGO], plat_enc(EN_ALGO));
    int32_t coarse_delta = fm_encoder_accelerated_delta(
        &laboratory_encoder_acceleration[EN_K1], plat_enc(EN_K1));
    int32_t fine_delta = fm_encoder_accelerated_delta(
        &laboratory_encoder_acceleration[EN_K2], plat_enc(EN_K2));

    if (preset_delta) {
        int32_t next = ((int32_t)laboratory_waveform + preset_delta) %
            (int32_t)LAB_WAVEFORM_COUNT;
        if (next < 0)
            next += (int32_t)LAB_WAVEFORM_COUNT;
        laboratory_waveform = (uint8_t)next;
    }
    if (algorithm_delta) {
        int32_t next = (int32_t)laboratory_duty_cycle + algorithm_delta;
        if (next < 1)
            next = 1;
        if (next > 127)
            next = 127;
        laboratory_duty_cycle = (uint8_t)next;
        laboratory_update_duty_shape();
    }
    if (coarse_delta || fine_delta) {
        int32_t coarse = (int32_t)laboratory_coarse_frequency_hz +
            coarse_delta * 10;
        int32_t fine = laboratory_fine_offset_millihz + fine_delta;

        if (coarse < (int32_t)LAB_FREQUENCY_MIN_HZ)
            coarse = LAB_FREQUENCY_MIN_HZ;
        if (coarse > (int32_t)LAB_FREQUENCY_MAX_HZ)
            coarse = LAB_FREQUENCY_MAX_HZ;
        if (fine < LAB_FINE_OFFSET_MIN_MILLIHZ)
            fine = LAB_FINE_OFFSET_MIN_MILLIHZ;
        if (fine > LAB_FINE_OFFSET_MAX_MILLIHZ)
            fine = LAB_FINE_OFFSET_MAX_MILLIHZ;
        laboratory_coarse_frequency_hz = (uint32_t)coarse;
        laboratory_fine_offset_millihz = fine;
        laboratory_update_frequency();
    }
}

void app_frame(void)
{
    uint32_t buttons;
    uint32_t pressed;

    fm_touch_poll();
    (void)fm_touch_keys();
    laboratory_update_encoders();
    buttons = plat_buttons();
    pressed = buttons & ~laboratory_previous_buttons;
    if (pressed & (1u << B_PLAY))
        laboratory_running = laboratory_running ? 0u : 1u;
    laboratory_previous_buttons = buttons;
    laboratory_update_lights();
    laboratory_draw_ui();
}

void app_input_only(void) {}
void app_say(const char *a, const char *b) { (void)a; (void)b; }

int app_expect(const char *what, int *got)
{
    if (!what || !got)
        return 0;
    if (what[0] == 'a' && what[1] == 'p' && what[2] == 'p'
        && what[3] == '_' && what[4] == 'n' && what[5] == 'a'
        && what[6] == 'm' && what[7] == 'e' && what[8] == 0) {
        *got = 10;
        return 1;
    }
    if (what[0] == 'n' && what[1] == 'o' && what[2] == 't'
        && what[3] == 'e' && what[4] == 0) {
        *got = -1;
        return 1;
    }
    if (what[0] == 'r' && what[1] == 'u' && what[2] == 'n'
        && what[3] == 'n' && what[4] == 'i' && what[5] == 'n'
        && what[6] == 'g' && what[7] == 0) {
        *got = laboratory_running;
        return 1;
    }
    if (what[0] == 'w' && what[1] == 'a' && what[2] == 'v'
        && what[3] == 'e' && what[4] == 'f' && what[5] == 'o'
        && what[6] == 'r' && what[7] == 'm' && what[8] == 0) {
        *got = laboratory_waveform;
        return 1;
    }
    if (what[0] == 'd' && what[1] == 'u' && what[2] == 't'
        && what[3] == 'y' && what[4] == '_' && what[5] == 'c'
        && what[6] == 'y' && what[7] == 'c' && what[8] == 'l'
        && what[9] == 'e' && what[10] == 0) {
        *got = laboratory_duty_cycle;
        return 1;
    }
    if (what[0] == 'f' && what[1] == 'r' && what[2] == 'e'
        && what[3] == 'q' && what[4] == 'u' && what[5] == 'e'
        && what[6] == 'n' && what[7] == 'c' && what[8] == 'y'
        && what[9] == 0) {
        *got = (int)laboratory_frequency_hz;
        return 1;
    }
    if (what[0] == 'f' && what[1] == 'i' && what[2] == 'n'
        && what[3] == 'e' && what[4] == 0) {
        *got = laboratory_fine_offset_millihz;
        return 1;
    }
    if (what[0] == 'f' && what[1] == 'r' && what[2] == 'e'
        && what[3] == 'q' && what[4] == 'u' && what[5] == 'e'
        && what[6] == 'n' && what[7] == 'c' && what[8] == 'y'
        && what[9] == '_' && what[10] == 'm' && what[11] == 'i'
        && what[12] == 'l' && what[13] == 'l' && what[14] == 'i'
        && what[15] == 'h' && what[16] == 'z' && what[17] == 0) {
        *got = (int)laboratory_frequency_millihz;
        return 1;
    }
    if (what[0] == 'o' && what[1] == 'u' && what[2] == 't'
        && what[3] == 'p' && what[4] == 'u' && what[5] == 't'
        && what[6] == '_' && what[7] == 'p' && what[8] == 'e'
        && what[9] == 'a' && what[10] == 'k' && what[11] == 0) {
        *got = (int)laboratory_output_peak;
        return 1;
    }
    return 0;
}
