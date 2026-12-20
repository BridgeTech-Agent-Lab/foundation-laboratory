/* SPDX-License-Identifier: MPL-2.0 */
#include "app.h"

#include "version.h"
#include "framework/instrument.c"
#include "framework/lfo.h"
#include "framework/touch.h"

enum {
    LAB_SAMPLE_RATE_HZ = 44100u,
    LAB_SINE = 0u,
    LAB_TRIANGLE = 1u,
    LAB_SAW_RISING = 2u,
    LAB_SQUARE = 3u,
    LAB_WAVEFORM_COUNT = 4u,
    LAB_DEFAULT_FREQUENCY_HZ = 440u,
    /* floor(440 * 2^32 / 44100), calculated off the audio callback */
    LAB_DEFAULT_PHASE_INCREMENT = 42852281u
};

static uint32_t laboratory_phase;
static uint32_t laboratory_phase_increment;
static uint32_t laboratory_previous_buttons;
static uint32_t laboratory_output_peak;
static uint8_t laboratory_waveform;
static uint8_t laboratory_running;

static const char *laboratory_waveform_name(uint8_t waveform)
{
    static const char *const names[LAB_WAVEFORM_COUNT] = {
        "SINE", "TRIANGLE", "SAW RISING", "SQUARE"
    };
    return waveform < LAB_WAVEFORM_COUNT ? names[waveform] : "?";
}

static int32_t laboratory_waveform_q15(uint32_t phase, uint8_t waveform)
{
    switch (waveform) {
    case LAB_SINE:
        return fm_lfo_sine_q15(phase);
    case LAB_TRIANGLE:
        if (phase < 0x80000000u)
            return (int32_t)(phase >> 15) - 32768;
        return 98303 - (int32_t)(phase >> 15);
    case LAB_SAW_RISING:
        return (int32_t)(phase >> 16) - 32768;
    case LAB_SQUARE:
        return phase < 0x80000000u ? 32767 : -32768;
    default:
        return 0;
    }
}

void app_init(void)
{
    laboratory_phase = 0u;
    laboratory_phase_increment = LAB_DEFAULT_PHASE_INCREMENT;
    laboratory_previous_buttons = 0u;
    laboratory_output_peak = 0u;
    laboratory_waveform = LAB_SINE;
    laboratory_running = 0u;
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
    const uint32_t select = 1u << B_SEL;

    plat_lights(laboratory_running ? play : 0u, 0u, select, 0u, 1u);
    plat_lights_mid(0u, 0u);
}

static void laboratory_draw_ui(void)
{
    char peak[16];
    int32_t value = (int32_t)laboratory_output_peak;
    char digits[12];
    int count = 0;

    do {
        digits[count++] = (char)('0' + (value % 10));
        value /= 10;
    } while (value && count < (int)sizeof(digits));
    for (int index = 0; index < count; ++index)
        peak[index] = digits[count - index - 1];
    peak[count] = 0;

    cv_begin(240u, 240u, C_BLACK);
    cv_rect(9, 8, 222, 224, C_DIM);
    cv_rect(11, 10, 218, 220, C_BLACK);
    cv_text(20, 28, &FONT_B, "LABORATORY", C_HI);
    cv_text(20, 62, &FONT_XS, "WAVEFORM", C_GRAY);
    cv_text(20, 82, &FONT_M,
            laboratory_waveform_name(laboratory_waveform), C_HI);
    cv_text(20, 126, &FONT_XS, "FREQUENCY", C_GRAY);
    cv_text(20, 146, &FONT_B, "440 Hz", C_HI);
    cv_text(20, 180, &FONT_XS, "PEAK", C_GRAY);
    cv_text(20, 200, &FONT_B, peak, C_HI);
    cv_text(148, 180, &FONT_XS, "STATE", C_GRAY);
    cv_text(148, 200, &FONT_B,
            laboratory_running ? "RUN" : "STOP",
            laboratory_running ? C_HI : C_DIM);
    cv_text(20, 220, &FONT_XS, "PLAY RUN  SEL WAVE", C_GRAY);
    cv_blit(0, 0);
}

void app_frame(void)
{
    uint32_t buttons;
    uint32_t pressed;

    fm_touch_poll();
    (void)fm_touch_keys();
    buttons = plat_buttons();
    pressed = buttons & ~laboratory_previous_buttons;
    if (pressed & (1u << B_PLAY))
        laboratory_running = laboratory_running ? 0u : 1u;
    if (pressed & (1u << B_SEL))
        laboratory_waveform =
            (uint8_t)((laboratory_waveform + 1u) % LAB_WAVEFORM_COUNT);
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
    if (what[0] == 'o' && what[1] == 'u' && what[2] == 't'
        && what[3] == 'p' && what[4] == 'u' && what[5] == 't'
        && what[6] == '_' && what[7] == 'p' && what[8] == 'e'
        && what[9] == 'a' && what[10] == 'k' && what[11] == 0) {
        *got = (int)laboratory_output_peak;
        return 1;
    }
    return 0;
}
