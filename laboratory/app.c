/* SPDX-License-Identifier: MPL-2.0 */
#include "app.h"

#include "build_id.h"
#include "version.h"
#include "identity.h"
#include "framework/credits.h"
#include "framework/display.h"
#include "framework/encoder.h"
#include "framework/gesture.h"
#include "framework/instrument.c"
#include "framework/led.h"
#include "framework/lfo.h"
#include "framework/measurement.h"
#include "framework/output.h"
#include "framework/page.h"
#include "framework/render.h"
#include "framework/touch.h"
#include "foundation_library/bitcrusher.h"
#include "foundation_library/germanium_od.h"
#include "foundation_library/killer_bee_filter.h"
#include "foundation_library/rad_bone.h"
#include "foundation_library/tremolo.h"
#include "ui/laboratory_generator_assets.h"
#include "ui/laboratory_microscope_assets.h"
#include "ui/laboratory_scope_graph_assets.h"
#include "ui/laboratory_splash_assets.h"
#include "ui/laboratory_easter_assets.h"

enum {
    LAB_SAMPLE_RATE_HZ = 44100u,
    LAB_SINE = 0u,
    LAB_TRIANGLE = 1u,
    LAB_SQUARE = 2u,
    LAB_WAVEFORM_COUNT = 3u,
    LAB_FREQUENCY_MIN_HZ = 10u,
    LAB_ALL_WAVE_FREQUENCY_MAX_HZ = 6000u,
    LAB_SINE_FREQUENCY_MAX_HZ = 18000u,
    LAB_DEFAULT_FREQUENCY_HZ = 440u,
    LAB_CENTIHZ_PER_HZ = 100u,
    LAB_FREQUENCY_DIGIT_COUNT = 7u,
    LAB_MEASUREMENT_METRIC_COUNT = 5u,
    LAB_MEASUREMENT_PEAK = 0u,
    LAB_MEASUREMENT_RMS = 1u,
    LAB_MEASUREMENT_MEAN = 2u,
    LAB_MEASUREMENT_PEAK_TO_PEAK = 3u,
    LAB_MEASUREMENT_CLIPPED = 4u,
    LAB_SCOPE_DISPLAY_POINTS = 96u,
    LAB_SCOPE_HISTORY_POINTS = 384u,
    LAB_XY_DISPLAY_POINTS = 192u,
    LAB_XY_HISTORY_POINTS = 384u,
    LAB_SCOPE_TIME_DIV_COUNT = 7u,
    LAB_SCOPE_TIME_DIV_DEFAULT = 0u,
    LAB_SCOPE_TARGET_Q15 = 20480u,
    LAB_SCOPE_GAIN_Q8_ONE = 256u,
    LAB_SCOPE_GAIN_Q8_MAX = 4096u,
    LAB_SCOPE_DISPLAY_GAIN_Q8_MAX = 7168u,
    LAB_SCOPE_TRIGGER_HYSTERESIS_Q15 = 512u,
    LAB_SCOPE_TRIGGER_LOCK_RADIUS = 24u,
    LAB_SCOPE_TRIGGER_MISS_LIMIT = 4u,
    LAB_SCOPE_ZOOM_MIN_Q8 = 64u,
    LAB_SCOPE_ZOOM_DEFAULT_Q8 = 256u,
    LAB_SCOPE_ZOOM_MAX_Q8 = 1024u,
    LAB_SCOPE_SCALE_MIN_Q8 = 64u,
    LAB_SCOPE_SCALE_DEFAULT_Q8 = 256u,
    LAB_SCOPE_SCALE_MAX_Q8 = 448u,
    LAB_MAIN_DB_MIN = FM_MAIN_OUTPUT_DB_MIN,
    LAB_MAIN_DB_DEFAULT = FM_MAIN_OUTPUT_DB_DEFAULT,
    LAB_MAIN_DB_MAX = FM_MAIN_OUTPUT_DB_MAX,
    LAB_AMPLITUDE_Q12_MIN = 0u,
    LAB_AMPLITUDE_Q12_DEFAULT = 2703u,
    LAB_AMPLITUDE_Q12_MAX = 4096u,
    LAB_SCOPE_X_OFFSET_LIMIT = 192,
    LAB_SCOPE_Y_OFFSET_LIMIT = 60,
    LAB_SCOPE_VIEW_TOP = 24,
    LAB_SCOPE_VIEW_BOTTOM = 218,
    LAB_SCOPE_SCALE_DOWN_KEY = 8u,
    LAB_SCOPE_SCALE_UP_KEY = 10u,
    LAB_SCOPE_TIME_DOWN_KEY = 20u,
    LAB_SCOPE_TIME_UP_KEY = 22u,
    LAB_SPLASH_ROW_BYTES = 120u,
    LAB_SCOPE_GRAPH_ROW_BYTES = 120u,
    LAB_GENERATOR_ROW_BYTES = 120u,
    LAB_GENERATOR_PREVIEW_PHASE_STEP = 53024287u,
    LAB_MICROSCOPE_ROW_BYTES = 24u,
    LAB_PLAY_HOLD_FRAMES = 90u,
    LAB_EASTER_FRAME_MS = 120u,
    LAB_EASTER_INITIAL_HOLD_MS = 4000u,
    LAB_EASTER_PEAK_HOLD_MS = 4000u,
    LAB_EASTER_BASE_HOLD_MS = 20000u,
    LAB_EFFECT_BANK_SHIFT_KEY = 0u, /* hardware-reported last F: raw key bit 0 */
    LAB_PAGE_GEN = 1u,
    LAB_PAGE_MEASURE = 3u,
    LAB_PAGE_FX_1 = 4u,
    LAB_PAGE_FX_2 = 5u,
    LAB_PAGE_FX_3 = 6u,
    LAB_PAGE_FX_4 = 7u,
    LAB_PAGE_FX_5 = 18u,
    LAB_PAGE_SCOPE_2 = 8u,
    LAB_PAGE_SCOPE_FX_1 = 9u,
    LAB_PAGE_SCOPE_FX_2 = 10u,
    LAB_PAGE_SCOPE_FX_3 = 11u,
    LAB_PAGE_SCOPE_FX_4 = 12u,
    LAB_PAGE_SCOPE_FX_5 = 19u,
    LAB_PAGE_XY = 13u,
    LAB_PAGE_XY_FX_1 = 14u,
    LAB_PAGE_XY_FX_2 = 15u,
    LAB_PAGE_XY_FX_3 = 16u,
    LAB_PAGE_XY_FX_4 = 17u,
    LAB_PAGE_XY_FX_5 = 20u,
    LAB_PAGE_SCOPE = LAB_PAGE_SCOPE_2,
    LAB_PAGE_FX = LAB_PAGE_FX_1,
    LAB_PAGE_FAMILY_GEN = 1u,
    LAB_PAGE_FAMILY_SCOPE = 2u,
    LAB_PAGE_FAMILY_GLO = 3u,
    LAB_PAGE_FAMILY_FX = 4u,
    LAB_PAGE_FAMILY_XY = 5u,
    LAB_PAGE_COUNT = 21u,
    LAB_FX_PARAMETER_COUNT = 4u,
    LAB_FX_SLOT_COUNT = 5u,
    LAB_FX_ENCODER_COUNT = 4u,
    LAB_SCOPE_LABEL_MAX_CHARS = 6u
};

#define LAB_SCOPE_LEFT_COLOR \
    ((uint16_t)((((60u) >> 3) << 11) | (((180u) >> 2) << 5) | ((235u) >> 3)))
#define LAB_SCOPE_RIGHT_COLOR \
    ((uint16_t)((((232u) >> 3) << 11) | (((136u) >> 2) << 5) | ((30u) >> 3)))
#define LAB_XY_TRACE_COLOR \
    ((uint16_t)((((80u) >> 3) << 11) | (((235u) >> 2) << 5) | ((120u) >> 3)))

static uint32_t laboratory_phase[2];
static uint32_t laboratory_phase_increment[2];
static uint32_t laboratory_output_peak;
static uint32_t laboratory_input_peak;
static uint32_t laboratory_usb_play_frames;
static FmMainOutput laboratory_main_output;
static uint16_t laboratory_amplitude_q12[2];
static FmEncoderAcceleration laboratory_encoder_acceleration[NE];
static uint32_t laboratory_duty_point[2];
static uint32_t laboratory_triangle_rise_scale[2];
static uint32_t laboratory_triangle_fall_scale[2];
static uint32_t laboratory_sine_rise_scale[2];
static uint32_t laboratory_sine_fall_scale[2];
static uint8_t laboratory_waveform[2];
static uint8_t laboratory_running;
static uint8_t laboratory_duty_cycle[2];
static uint32_t laboratory_frequency_centihz[2][LAB_WAVEFORM_COUNT];
static uint32_t laboratory_effective_frequency_centihz[2];
static uint8_t laboratory_frequency_initialized[2][LAB_WAVEFORM_COUNT];
static uint8_t laboratory_frequency_digit[2];
static uint8_t laboratory_usb_active;
static uint8_t laboratory_measurement_metric;
static FmMeasurementBank laboratory_input_measurement;
static FmMeasurementBank laboratory_output_measurement;
static int16_t laboratory_scope_left[LAB_SCOPE_HISTORY_POINTS];
static int16_t laboratory_scope_right[LAB_SCOPE_HISTORY_POINTS];
static int16_t laboratory_scope_render_left[LAB_SCOPE_HISTORY_POINTS];
static int16_t laboratory_scope_render_right[LAB_SCOPE_HISTORY_POINTS];
static int16_t laboratory_xy_left[LAB_XY_HISTORY_POINTS];
static int16_t laboratory_xy_right[LAB_XY_HISTORY_POINTS];
static int16_t laboratory_xy_render_left[LAB_XY_HISTORY_POINTS];
static int16_t laboratory_xy_render_right[LAB_XY_HISTORY_POINTS];
static uint16_t laboratory_scope_write;
static uint16_t laboratory_scope_render_write;
static uint16_t laboratory_xy_write;
static uint16_t laboratory_xy_render_write;
static uint16_t laboratory_xy_count;
static uint16_t laboratory_xy_render_count;
static uint32_t laboratory_scope_capture_stride;
static uint32_t laboratory_scope_capture_count;
static int16_t laboratory_scope_bucket_left_min;
static int16_t laboratory_scope_bucket_left_max;
static int16_t laboratory_scope_bucket_right_min;
static int16_t laboratory_scope_bucket_right_max;
static uint8_t laboratory_scope_ready;
static uint8_t laboratory_xy_ready;
static uint32_t laboratory_scope_gain_q8;
static volatile uint32_t laboratory_scope_sequence;
static uint16_t laboratory_scope_scale_q8;
static uint8_t laboratory_scope_time_div;
static uint32_t laboratory_touch_keys_previous;
static uint8_t laboratory_effect_bank_shift;
static uint16_t laboratory_scope_trigger_offset[2];
static uint8_t laboratory_scope_trigger_valid[2];
static uint8_t laboratory_scope_trigger_misses[2];
static uint8_t laboratory_active_channel;
static int16_t laboratory_scope_x_offset[2];
static int16_t laboratory_scope_y_offset[2];
static uint16_t laboratory_scope_x_zoom_q8[2];
static uint16_t laboratory_scope_y_zoom_q8[2];
static FmGestureRouter laboratory_gestures;
static FmDisplayState laboratory_display;
static FmLedFrame laboratory_leds;
static FmPageController laboratory_pages;
static uint8_t laboratory_credits_page;
static uint8_t laboratory_boot_sampled;
static uint8_t laboratory_developer_ui;
static uint8_t laboratory_developer_page;
static uint32_t laboratory_raw_key_mask;
static uint32_t laboratory_all_key_mask;
static uint8_t laboratory_easter_active;
static uint8_t laboratory_easter_frame;
static uint8_t laboratory_easter_phase;
static uint32_t laboratory_easter_next_ms;
static uint8_t laboratory_last_gen_page;
static uint8_t laboratory_last_scope_page;
static uint8_t laboratory_return_page;
static uint8_t laboratory_fx_slot_enabled[LAB_FX_SLOT_COUNT];
static uint8_t laboratory_fx_selected;
static uint8_t laboratory_fx_calibration_page;
static uint32_t laboratory_page_count;
static FmPageDescriptor laboratory_page_descriptors[LAB_PAGE_COUNT];
static uint8_t laboratory_fx_values[LAB_FX_SLOT_COUNT]
    [LAB_FX_PARAMETER_COUNT];
static int32_t laboratory_fx_calibration_values[LAB_FX_SLOT_COUNT]
    [FOUNDATION_LIBRARY_MAX_CALIBRATION_PARAMETERS];
static FoundationLibraryBitCrusher laboratory_bitcrusher;
static FoundationLibraryGermaniumOd laboratory_germanium_od;
static FoundationLibraryKillerBeeFilter laboratory_killer_bee_filter;
static FoundationLibraryRadBone laboratory_rad_bone;
static FoundationLibraryTremolo laboratory_tremolo;

static const FoundationLibraryEffect *const laboratory_fx_effects[
    LAB_FX_SLOT_COUNT] = {
    &foundation_library_tremolo_effect,
    &foundation_library_bitcrusher_effect,
    &foundation_library_germanium_od_effect,
    &foundation_library_killer_bee_filter_effect,
    &foundation_library_rad_bone_effect
};

static uint8_t laboratory_fx_page_id(uint32_t slot)
{
    static const uint8_t page_ids[LAB_FX_SLOT_COUNT] = {
        LAB_PAGE_FX_1, LAB_PAGE_FX_2, LAB_PAGE_FX_3, LAB_PAGE_FX_4,
        LAB_PAGE_FX_5
    };
    return slot < LAB_FX_SLOT_COUNT ? page_ids[slot] : FM_PAGE_NONE;
}

static uint8_t laboratory_scope_fx_page_id(uint32_t slot)
{
    static const uint8_t page_ids[LAB_FX_SLOT_COUNT] = {
        LAB_PAGE_SCOPE_FX_1, LAB_PAGE_SCOPE_FX_2, LAB_PAGE_SCOPE_FX_3,
        LAB_PAGE_SCOPE_FX_4, LAB_PAGE_SCOPE_FX_5
    };
    return slot < LAB_FX_SLOT_COUNT ? page_ids[slot] : FM_PAGE_NONE;
}

static uint8_t laboratory_xy_fx_page_id(uint32_t slot)
{
    static const uint8_t page_ids[LAB_FX_SLOT_COUNT] = {
        LAB_PAGE_XY_FX_1, LAB_PAGE_XY_FX_2, LAB_PAGE_XY_FX_3,
        LAB_PAGE_XY_FX_4, LAB_PAGE_XY_FX_5
    };
    return slot < LAB_FX_SLOT_COUNT ? page_ids[slot] : FM_PAGE_NONE;
}

static uint32_t laboratory_fx_page_slot(uint8_t page)
{
    for (uint32_t slot = 0u; slot < LAB_FX_SLOT_COUNT; ++slot)
        if (laboratory_fx_page_id(slot) == page)
            return slot;
    return LAB_FX_SLOT_COUNT;
}

static int laboratory_is_fx_page(uint8_t page)
{
    const FmPageDescriptor *descriptor = fm_page_find(
        laboratory_page_descriptors, laboratory_page_count, page);

    return descriptor && descriptor->family == LAB_PAGE_FAMILY_FX;
}

static int laboratory_is_scope_page(uint8_t page)
{
    const FmPageDescriptor *descriptor = fm_page_find(
        laboratory_page_descriptors, laboratory_page_count, page);

    if (page == LAB_PAGE_SCOPE_2)
        return 1;
    return descriptor && descriptor->family == LAB_PAGE_FAMILY_SCOPE;
}

static int laboratory_is_xy_page(uint8_t page)
{
    const FmPageDescriptor *descriptor = fm_page_find(
        laboratory_page_descriptors, laboratory_page_count, page);

    return descriptor && descriptor->family == LAB_PAGE_FAMILY_XY;
}

static int laboratory_is_effect_status_page(uint8_t page)
{
    return page == LAB_PAGE_XY || page == LAB_PAGE_SCOPE_2;
}

static int laboratory_effect_bank_available(void)
{
    return LAB_FX_SLOT_COUNT > LAB_FX_ENCODER_COUNT;
}

static uint32_t laboratory_effect_bank_key_state(void)
{
    laboratory_raw_key_mask = plat_keys();
    laboratory_all_key_mask = fm_touch_keys() | laboratory_raw_key_mask;
    /* F5 is in the FM-1's top row, which has no touch converter. Keep the
     * shared touch state for normal keys but include the platform key mask so
     * this function key remains reliable on hardware and in the mirror path. */
    return laboratory_all_key_mask;
}

static uint32_t laboratory_effect_bank_offset(void)
{
    return laboratory_effect_bank_shift
        ? LAB_FX_ENCODER_COUNT : 0u;
}

static uint32_t laboratory_xy_fx_page_slot(uint8_t page)
{
    for (uint32_t slot = 0u; slot < LAB_FX_SLOT_COUNT; ++slot)
        if (laboratory_xy_fx_page_id(slot) == page)
            return slot;
    return LAB_FX_SLOT_COUNT;
}

static int laboratory_is_xy_fx_page(uint8_t page)
{
    return laboratory_xy_fx_page_slot(page) < LAB_FX_SLOT_COUNT
        && laboratory_is_xy_page(page);
}

static int laboratory_is_primary_page(uint8_t page)
{
    return page == LAB_PAGE_GEN || laboratory_is_scope_page(page)
        || laboratory_is_xy_page(page);
}

static void laboratory_return_to_primary_page(void)
{
    laboratory_pages.active_id = laboratory_return_page;
}

static void laboratory_toggle_primary_page(void)
{
    if (laboratory_is_scope_page(laboratory_pages.active_id)) {
        laboratory_last_scope_page = laboratory_pages.active_id;
        laboratory_return_page = LAB_PAGE_GEN;
        laboratory_pages.active_id = LAB_PAGE_GEN;
    } else if (laboratory_pages.active_id == LAB_PAGE_GEN) {
        laboratory_last_gen_page = LAB_PAGE_GEN;
        laboratory_return_page = LAB_PAGE_XY;
        laboratory_pages.active_id = LAB_PAGE_XY;
    } else if (laboratory_is_xy_page(laboratory_pages.active_id)) {
        laboratory_return_page = LAB_PAGE_SCOPE;
        laboratory_pages.active_id = LAB_PAGE_SCOPE;
    }
}

static const FoundationLibraryEffect *laboratory_fx_effect_for_slot(
    uint32_t slot)
{
    return slot < LAB_FX_SLOT_COUNT ? laboratory_fx_effects[slot] : 0;
}

static int laboratory_has_registered_effects(void)
{
    for (uint32_t slot = 0u; slot < LAB_FX_SLOT_COUNT; ++slot)
        if (laboratory_fx_effects[slot])
            return 1;
    return 0;
}

static uint32_t laboratory_scope_fx_page_slot(uint8_t page)
{
    for (uint32_t slot = 0u; slot < LAB_FX_SLOT_COUNT; ++slot)
        if (laboratory_scope_fx_page_id(slot) == page)
            return slot;
    return LAB_FX_SLOT_COUNT;
}

static int laboratory_is_scope_fx_page(uint8_t page)
{
    return laboratory_scope_fx_page_slot(page) < LAB_FX_SLOT_COUNT
        && laboratory_is_scope_page(page);
}

static void *laboratory_fx_state_for_slot(uint32_t slot)
{
    if (slot == 0u)
        return &laboratory_tremolo;
    if (slot == 1u)
        return &laboratory_bitcrusher;
    if (slot == 2u)
        return &laboratory_germanium_od;
    if (slot == 3u)
        return &laboratory_killer_bee_filter;
    if (slot == 4u)
        return &laboratory_rad_bone;
    return 0;
}

static uint32_t laboratory_magnitude(int32_t sample);

static void laboratory_scope_short_label(const char *source, char *label)
{
    uint32_t index = 0u;

    if (source) {
        while (index < LAB_SCOPE_LABEL_MAX_CHARS && source[index]) {
            label[index] = source[index];
            ++index;
        }
    }
    label[index] = '\0';
}

static void laboratory_fx_chain_process(int32_t *left, int32_t *right)
{
    if (laboratory_fx_slot_enabled[0])
        foundation_library_tremolo_process(
            &laboratory_tremolo, left, right, 1u);
    if (laboratory_fx_slot_enabled[1])
        foundation_library_bitcrusher_process(
            &laboratory_bitcrusher, left, right, 1u);
    if (laboratory_fx_slot_enabled[2])
        foundation_library_germanium_od_process(
            &laboratory_germanium_od, left, right, 1u);
    if (laboratory_fx_slot_enabled[3])
        foundation_library_killer_bee_filter_process(
            &laboratory_killer_bee_filter, left, right, 1u);
    if (laboratory_fx_slot_enabled[4])
        foundation_library_rad_bone_process(
            &laboratory_rad_bone, left, right, 1u);
}

static void laboratory_build_page_descriptors(void)
{
    laboratory_page_count = 0u;
    laboratory_page_descriptors[laboratory_page_count++] =
        (FmPageDescriptor){LAB_PAGE_GEN, LAB_PAGE_FAMILY_GEN, B_SEL, B_HOME,
                           FM_PAGE_SHORT, 0u};
    laboratory_page_descriptors[laboratory_page_count++] =
        (FmPageDescriptor){LAB_PAGE_XY, LAB_PAGE_FAMILY_XY, B_SEL, B_HOME,
                           FM_PAGE_SHORT, 0u};
    for (uint32_t slot = 0u; slot < LAB_FX_SLOT_COUNT; ++slot) {
        if (!laboratory_fx_effects[slot])
            continue;
        laboratory_page_descriptors[laboratory_page_count++] =
            (FmPageDescriptor){
                laboratory_xy_fx_page_id(slot), LAB_PAGE_FAMILY_XY,
                B_SEL, B_HOME, FM_PAGE_SHORT, 0u};
    }
    laboratory_page_descriptors[laboratory_page_count++] =
        (FmPageDescriptor){LAB_PAGE_SCOPE, LAB_PAGE_FAMILY_SCOPE, B_SEL,
                           B_HOME, FM_PAGE_SHORT, 0u};
    for (uint32_t slot = 0u; slot < LAB_FX_SLOT_COUNT; ++slot) {
        if (!laboratory_fx_effects[slot])
            continue;
        laboratory_page_descriptors[laboratory_page_count++] =
            (FmPageDescriptor){
                laboratory_scope_fx_page_id(slot),
                LAB_PAGE_FAMILY_SCOPE, B_SEL, B_HOME, FM_PAGE_SHORT, 0u};
    }
    laboratory_page_descriptors[laboratory_page_count++] =
        (FmPageDescriptor){LAB_PAGE_MEASURE, LAB_PAGE_FAMILY_GLO, B_GLO,
                           B_HOME, FM_PAGE_SHORT, 0u};
    for (uint32_t slot = 0u; slot < LAB_FX_SLOT_COUNT; ++slot) {
        if (!laboratory_fx_effects[slot])
            continue;
        laboratory_page_descriptors[laboratory_page_count++] =
            (FmPageDescriptor){
                laboratory_fx_page_id(slot), LAB_PAGE_FAMILY_FX,
                B_FX, B_HOME, FM_PAGE_SHORT, 0u};
    }
}

static void laboratory_select_primary_page(void)
{
    if (laboratory_is_xy_page(laboratory_pages.active_id)) {
        if (fm_page_controller_page_number(
                &laboratory_pages, laboratory_page_descriptors,
                laboratory_page_count)
            == fm_page_controller_page_count(
                &laboratory_pages, laboratory_page_descriptors,
                laboratory_page_count)) {
            laboratory_pages.active_id = LAB_PAGE_XY;
            return;
        }
        fm_page_controller_select(&laboratory_pages,
                                  laboratory_page_descriptors,
                                  laboratory_page_count, B_SEL);
        return;
    }
    if (laboratory_is_scope_page(laboratory_pages.active_id)
        && fm_page_controller_page_number(
               &laboratory_pages, laboratory_page_descriptors,
               laboratory_page_count)
            == fm_page_controller_page_count(
                &laboratory_pages, laboratory_page_descriptors,
                laboratory_page_count)) {
        laboratory_pages.active_id = LAB_PAGE_SCOPE;
        return;
    }
    fm_page_controller_select(&laboratory_pages, laboratory_page_descriptors,
                              laboratory_page_count, B_SEL);
}

static const FmCreditsDescriptor laboratory_credits = {
    "FM1 LABORATORY", PRODUCT_VERSION_LABEL, PRODUCT_PACKAGE_ID,
    "CHARLES VESTAL", "FM1-BASE", "MPL-2.0",
    "INDEPENDENT PROJECT", B_HOME
};

static void draw_laboratory_scope_graph_row(const uint8_t *row, uint32_t y)
{
    uint32_t x = 0u;

    while (x < laboratory_scope_graph_width) {
        uint32_t color_index =
            (row[x >> 1] >> ((x & 1u) * 4u)) & 0x0Fu;
        uint32_t start = x++;

        while (x < laboratory_scope_graph_width
               && (((row[x >> 1] >> ((x & 1u) * 4u)) & 0x0Fu)
                   == color_index))
            ++x;
        cv_rect((int32_t)start, (int32_t)y, (int32_t)(x - start), 1,
                laboratory_scope_graph_colors[color_index]);
    }
}

static void draw_laboratory_scope_graph(void)
{
    static uint8_t window[4096];
    static uint8_t row[LAB_SCOPE_GRAPH_ROW_BYTES];
    uint32_t input = 0u;
    uint32_t output = 0u;
    uint32_t window_position = 0u;
    uint32_t row_bytes = 0u;
    uint8_t control = 0u;
    uint8_t control_bits = 0u;

    cv_begin(laboratory_scope_graph_width, laboratory_scope_graph_height,
             laboratory_scope_graph_colors[0]);
    while (output < laboratory_scope_graph_width * laboratory_scope_graph_height
           && input < laboratory_scope_graph_data_size) {
        if (!control_bits) {
            control = laboratory_scope_graph_data[input++];
            control_bits = 8u;
        }
        if (control & 1u) {
            uint8_t value = laboratory_scope_graph_data[input++];
            window[window_position] = value;
            row[row_bytes++] = value;
            window_position = (window_position + 1u) & 4095u;
            ++output;
            if (row_bytes == LAB_SCOPE_GRAPH_ROW_BYTES) {
                draw_laboratory_scope_graph_row(
                    row, (output / LAB_SCOPE_GRAPH_ROW_BYTES) - 1u);
                row_bytes = 0u;
            }
        } else {
            uint32_t offset =
                ((uint32_t)laboratory_scope_graph_data[input] << 4)
                | ((uint32_t)laboratory_scope_graph_data[input + 1u] >> 4);
            uint32_t length =
                (laboratory_scope_graph_data[input + 1u] & 0x0Fu) + 3u;
            input += 2u;
            for (uint32_t index = 0u;
                 index < length
                 && output < laboratory_scope_graph_width
                    * laboratory_scope_graph_height;
                 ++index) {
                uint8_t value =
                    window[(window_position - offset) & 4095u];
                window[window_position] = value;
                row[row_bytes++] = value;
                window_position = (window_position + 1u) & 4095u;
                ++output;
                if (row_bytes == LAB_SCOPE_GRAPH_ROW_BYTES) {
                    draw_laboratory_scope_graph_row(
                        row, (output / LAB_SCOPE_GRAPH_ROW_BYTES) - 1u);
                    row_bytes = 0u;
                }
            }
        }
        control >>= 1;
        --control_bits;
    }
}

static void draw_laboratory_generator_row(const uint8_t *row, uint32_t y)
{
    uint32_t x = 0u;

    while (x < laboratory_generator_width) {
        uint32_t color_index =
            (row[x >> 1] >> ((x & 1u) * 4u)) & 0x0Fu;
        uint32_t start = x++;

        while (x < laboratory_generator_width
               && (((row[x >> 1] >> ((x & 1u) * 4u)) & 0x0Fu)
                   == color_index))
            ++x;
        cv_rect((int32_t)start, (int32_t)y, (int32_t)(x - start), 1,
                laboratory_generator_colors[color_index]);
    }
}

static void draw_laboratory_generator(void)
{
    static uint8_t window[4096];
    static uint8_t row[LAB_GENERATOR_ROW_BYTES];
    uint32_t input = 0u;
    uint32_t output = 0u;
    uint32_t window_position = 0u;
    uint32_t row_bytes = 0u;
    uint8_t control = 0u;
    uint8_t control_bits = 0u;

    cv_begin(laboratory_generator_width, laboratory_generator_height,
             laboratory_generator_colors[0]);
    while (output < laboratory_generator_width * laboratory_generator_height
           && input < laboratory_generator_data_size) {
        if (!control_bits) {
            control = laboratory_generator_data[input++];
            control_bits = 8u;
        }
        if (control & 1u) {
            uint8_t value = laboratory_generator_data[input++];
            window[window_position] = value;
            row[row_bytes++] = value;
            window_position = (window_position + 1u) & 4095u;
            ++output;
            if (row_bytes == LAB_GENERATOR_ROW_BYTES) {
                draw_laboratory_generator_row(
                    row, (output / LAB_GENERATOR_ROW_BYTES) - 1u);
                row_bytes = 0u;
            }
        } else {
            uint32_t offset =
                ((uint32_t)laboratory_generator_data[input] << 4)
                | ((uint32_t)laboratory_generator_data[input + 1u] >> 4);
            uint32_t length =
                (laboratory_generator_data[input + 1u] & 0x0Fu) + 3u;
            input += 2u;
            for (uint32_t index = 0u;
                 index < length
                 && output < laboratory_generator_width
                    * laboratory_generator_height;
                 ++index) {
                uint8_t value =
                    window[(window_position - offset) & 4095u];
                window[window_position] = value;
                row[row_bytes++] = value;
                window_position = (window_position + 1u) & 4095u;
                ++output;
                if (row_bytes == LAB_GENERATOR_ROW_BYTES) {
                    draw_laboratory_generator_row(
                        row, (output / LAB_GENERATOR_ROW_BYTES) - 1u);
                    row_bytes = 0u;
                }
            }
        }
        control >>= 1;
        --control_bits;
    }
}

static void draw_laboratory_microscope_row(const uint8_t *row, uint32_t y)
{
    uint32_t x = 0u;

    while (x < laboratory_microscope_width) {
        uint32_t color_index =
            (row[x >> 1] >> ((x & 1u) * 4u)) & 0x0Fu;
        uint32_t start = x++;

        while (x < laboratory_microscope_width
               && (((row[x >> 1] >> ((x & 1u) * 4u)) & 0x0Fu)
                   == color_index))
            ++x;
        cv_rect(176 + (int32_t)start, 62 + (int32_t)y,
                (int32_t)(x - start), 1,
                laboratory_microscope_colors[color_index]);
    }
}

static void draw_laboratory_microscope(void)
{
    static uint8_t window[4096];
    static uint8_t row[LAB_MICROSCOPE_ROW_BYTES];
    uint32_t input = 0u;
    uint32_t output = 0u;
    uint32_t window_position = 0u;
    uint32_t row_bytes = 0u;
    uint8_t control = 0u;
    uint8_t control_bits = 0u;

    while (output < laboratory_microscope_width * laboratory_microscope_height
           && input < laboratory_microscope_data_size) {
        if (!control_bits) {
            control = laboratory_microscope_data[input++];
            control_bits = 8u;
        }
        if (control & 1u) {
            uint8_t value = laboratory_microscope_data[input++];
            window[window_position] = value;
            row[row_bytes++] = value;
            window_position = (window_position + 1u) & 4095u;
            ++output;
            if (row_bytes == LAB_MICROSCOPE_ROW_BYTES) {
                draw_laboratory_microscope_row(
                    row, (output / LAB_MICROSCOPE_ROW_BYTES) - 1u);
                row_bytes = 0u;
            }
        } else {
            uint32_t offset =
                ((uint32_t)laboratory_microscope_data[input] << 4)
                | ((uint32_t)laboratory_microscope_data[input + 1u] >> 4);
            uint32_t length =
                (laboratory_microscope_data[input + 1u] & 0x0Fu) + 3u;
            input += 2u;
            for (uint32_t index = 0u;
                 index < length
                 && output < laboratory_microscope_width
                    * laboratory_microscope_height;
                 ++index) {
                uint8_t value =
                    window[(window_position - offset) & 4095u];
                window[window_position] = value;
                row[row_bytes++] = value;
                window_position = (window_position + 1u) & 4095u;
                ++output;
                if (row_bytes == LAB_MICROSCOPE_ROW_BYTES) {
                    draw_laboratory_microscope_row(
                        row, (output / LAB_MICROSCOPE_ROW_BYTES) - 1u);
                    row_bytes = 0u;
                }
            }
        }
        control >>= 1;
        --control_bits;
    }
}

static uint8_t laboratory_easter_window[4096];

static void laboratory_draw_easter_row(const uint8_t *row, uint32_t y)
{
    uint32_t x = 0u;

    while (x < laboratory_easter_display_size) {
        uint32_t color_index =
            (row[x >> 1] >> ((x & 1u) * 4u)) & 0x0Fu;
        uint32_t start = x++;

        while (x < laboratory_easter_display_size
               && (((row[x >> 1] >> ((x & 1u) * 4u)) & 0x0Fu)
                   == color_index))
            ++x;
        cv_rect((int32_t)start, (int32_t)y, (int32_t)(x - start), 1,
                laboratory_easter_colors[color_index]);
    }
}

static void laboratory_draw_easter_frame(uint32_t frame)
{
    static uint8_t row[LAB_SPLASH_ROW_BYTES];
    uint32_t input;
    uint32_t input_end;
    uint32_t output = 0u;
    uint32_t window_position = 0u;
    uint32_t row_bytes = 0u;
    uint8_t control = 0u;
    uint8_t control_bits = 0u;

    if (frame >= laboratory_easter_frame_count)
        frame = 0u;
    input = laboratory_easter_frame_offsets[frame];
    input_end = input + laboratory_easter_frame_sizes[frame];

    while (output < laboratory_easter_frame_packed_size
           && input < input_end) {
        if (!control_bits) {
            control = laboratory_easter_data[input++];
            control_bits = 8u;
        }
        if (control & 1u) {
            uint8_t value = laboratory_easter_data[input++];
            laboratory_easter_window[window_position] = value;
            row[row_bytes++] = value;
            window_position = (window_position + 1u) & 4095u;
            ++output;
            if (row_bytes == sizeof row) {
                laboratory_draw_easter_row(
                    row, (output / sizeof row) - 1u);
                row_bytes = 0u;
            }
        } else {
            uint32_t offset =
                ((uint32_t)laboratory_easter_data[input] << 4)
                | ((uint32_t)laboratory_easter_data[input + 1u] >> 4);
            uint32_t length =
                (laboratory_easter_data[input + 1u] & 0x0Fu) + 3u;
            input += 2u;
            for (uint32_t index = 0u;
                 index < length
                 && output < laboratory_easter_frame_packed_size;
                 ++index) {
                uint8_t value = laboratory_easter_window[
                    (window_position - offset) & 4095u];
                laboratory_easter_window[window_position] = value;
                row[row_bytes++] = value;
                window_position = (window_position + 1u) & 4095u;
                ++output;
                if (row_bytes == sizeof row) {
                    laboratory_draw_easter_row(
                        row, (output / sizeof row) - 1u);
                    row_bytes = 0u;
                }
            }
        }
        control >>= 1;
        --control_bits;
    }
}

static void laboratory_draw_easter(void)
{
    cv_begin(FM_DISPLAY_WIDTH, FM_DISPLAY_HEIGHT, C_BLACK);
    laboratory_draw_easter_frame(laboratory_easter_frame);
    cv_blit(0, 0);
}

static void laboratory_easter_start(void)
{
    laboratory_easter_active = 1u;
    laboratory_easter_frame = 0u;
    laboratory_easter_phase = 0u;
    laboratory_easter_next_ms = plat_ms() + LAB_EASTER_INITIAL_HOLD_MS;
    fm_display_invalidate(&laboratory_display);
}

static void laboratory_easter_stop(void)
{
    laboratory_easter_active = 0u;
    laboratory_easter_frame = 0u;
    laboratory_easter_phase = 0u;
    laboratory_easter_next_ms = 0u;
    fm_display_invalidate(&laboratory_display);
}

static void laboratory_easter_tick(uint32_t now_ms)
{
    if (!laboratory_easter_active)
        return;
    while ((int32_t)(now_ms - laboratory_easter_next_ms) >= 0) {
        switch (laboratory_easter_phase) {
        case 0u:
            laboratory_easter_phase = 1u;
            laboratory_easter_next_ms = now_ms + LAB_EASTER_FRAME_MS;
            break;
        case 1u:
            if (laboratory_easter_frame + 1u
                < laboratory_easter_frame_count) {
                ++laboratory_easter_frame;
                laboratory_easter_next_ms += LAB_EASTER_FRAME_MS;
            } else {
                laboratory_easter_phase = 2u;
                laboratory_easter_next_ms = now_ms
                    + LAB_EASTER_PEAK_HOLD_MS;
            }
            break;
        case 2u:
            laboratory_easter_phase = 3u;
            --laboratory_easter_frame;
            laboratory_easter_next_ms = now_ms + LAB_EASTER_FRAME_MS;
            break;
        case 3u:
            if (laboratory_easter_frame > 0u) {
                --laboratory_easter_frame;
                laboratory_easter_next_ms += LAB_EASTER_FRAME_MS;
            } else {
                laboratory_easter_phase = 4u;
                laboratory_easter_next_ms = now_ms
                    + LAB_EASTER_BASE_HOLD_MS;
            }
            break;
        default:
            laboratory_easter_phase = 1u;
            ++laboratory_easter_frame;
            laboratory_easter_next_ms = now_ms + LAB_EASTER_FRAME_MS;
            break;
        }
    }
}

static void laboratory_draw_credits_decoration(void *context)
{
    (void)context;
    draw_laboratory_microscope();
}

static void laboratory_render_begin(void *context)
{
    (void)context;
    if (laboratory_is_scope_page(laboratory_pages.active_id))
        draw_laboratory_scope_graph();
    else if (laboratory_pages.active_id == LAB_PAGE_GEN)
        draw_laboratory_generator();
    else
        cv_begin(FM_DISPLAY_WIDTH, FM_DISPLAY_HEIGHT, C_BLACK);
}

static void laboratory_render_text(void *context, int32_t x, int32_t y,
                                   const char *text, FmRenderStyle style)
{
    (void)context;
    switch (style) {
    case FM_RENDER_TITLE:
    case FM_RENDER_HEADING:
    case FM_RENDER_VALUE:
        cv_text(x, y, &FONT_B, text, C_HI);
        break;
    case FM_RENDER_SMALL_VALUE:
        cv_text(x, y, &FONT_XS, text, C_HI);
        break;
    case FM_RENDER_UNIT:
        cv_text(x, y, &FONT_XS, text, C_WHITE);
        break;
    case FM_RENDER_DIM:
        cv_text(x, y, &FONT_XS, text, C_DIM);
        break;
    case FM_RENDER_LABEL:
    case FM_RENDER_HELP:
    default:
        cv_text(x, y, &FONT_XS, text, C_GRAY);
        break;
    }
}

static void laboratory_render_rect(void *context, int32_t x, int32_t y,
                                   int32_t width, int32_t height,
                                   FmRenderStyle style)
{
    int color = style == FM_RENDER_BAR_VALUE ? C_HI
        : style == FM_RENDER_DIM ? C_BLACK : C_DIM;
    (void)context;
    cv_rect(x, y, width, height, color);
}

static void laboratory_render_end(void *context)
{
    (void)context;
    cv_blit(0, 0);
}

static const FmStandardRenderOps laboratory_render_ops = {
    laboratory_render_begin,
    laboratory_render_text,
    laboratory_render_rect,
    laboratory_render_end,
    0
};

static const char *laboratory_waveform_name(uint8_t waveform)
{
    static const char *const names[LAB_WAVEFORM_COUNT] = {
        "SINE", "TRIANGLE", "SQUARE"
    };
    return waveform < LAB_WAVEFORM_COUNT ? names[waveform] : "?";
}

static void laboratory_int_text(int32_t value, char *out);
static int laboratory_same_text(const char *a, const char *b);

static void laboratory_calibration_label(const char *name, char *out)
{
    static const char suffix[] = " TRIMPOT";
    uint32_t length = 0u;

    if (name) {
        while (*name && length < 23u)
            out[length++] = *name++;
    }
    for (uint32_t index = 0u;
         suffix[index] && length < 31u; ++index)
        out[length++] = suffix[index];
    out[length] = 0;
}

static int laboratory_fx_parameter_is_internal(
    const FoundationLibraryEffect *effect, uint32_t index)
{
    const FoundationLibraryCalibrationDescriptor *calibration;

    if (!effect || index >= effect->parameter_count)
        return 0;
    calibration = effect->calibration;
    if (!calibration || !calibration->parameters)
        return 0;
    for (uint32_t parameter = 0u;
         parameter < calibration->parameter_count; ++parameter) {
        if (laboratory_same_text(effect->parameters[index].name,
                                 calibration->parameters[parameter].name))
            return 1;
    }
    return 0;
}

static uint32_t laboratory_fx_visible_count(
    const FoundationLibraryEffect *effect)
{
    uint32_t count = 0u;

    if (!effect)
        return 0u;
    for (uint32_t index = 0u; index < effect->parameter_count; ++index)
        if (!laboratory_fx_parameter_is_internal(effect, index))
            ++count;
    return count;
}

static uint32_t laboratory_fx_parameter_for_visible(
    const FoundationLibraryEffect *effect, uint32_t visible)
{
    uint32_t count = 0u;

    if (!effect)
        return LAB_FX_PARAMETER_COUNT;
    for (uint32_t index = 0u; index < effect->parameter_count; ++index) {
        if (laboratory_fx_parameter_is_internal(effect, index))
            continue;
        if (count == visible)
            return index;
        ++count;
    }
    return LAB_FX_PARAMETER_COUNT;
}

static uint32_t laboratory_fx_calibration_count(
    const FoundationLibraryEffect *effect)
{
    if (!effect || !effect->calibration || !effect->calibration->parameters)
        return 0u;
    return effect->calibration->parameter_count
        > FOUNDATION_LIBRARY_MAX_CALIBRATION_PARAMETERS
        ? FOUNDATION_LIBRARY_MAX_CALIBRATION_PARAMETERS
        : effect->calibration->parameter_count;
}

static int32_t laboratory_fx_calibration_value(
    uint32_t slot, const char *id, int32_t fallback)
{
    const FoundationLibraryEffect *effect =
        laboratory_fx_effect_for_slot(slot);
    uint32_t count = laboratory_fx_calibration_count(effect);

    if (!effect || !id)
        return fallback;
    for (uint32_t index = 0u; index < count; ++index) {
        const FoundationLibraryCalibrationParameter *parameter =
            &effect->calibration->parameters[index];
        if (laboratory_same_text(parameter->id, id))
            return laboratory_fx_calibration_values[slot][index];
    }
    return fallback;
}

static void laboratory_fx_sync_slot(uint32_t slot)
{
    if (slot == 0u) {
        laboratory_tremolo.rate = laboratory_fx_values[slot][0];
        laboratory_tremolo.depth = laboratory_fx_values[slot][1];
        laboratory_tremolo.mix = (uint8_t)laboratory_fx_calibration_value(
            slot, "mix", FOUNDATION_LIBRARY_MIX_FULL);
        laboratory_tremolo.mode = laboratory_fx_values[slot][3]
            ? FOUNDATION_LIBRARY_TREMOLO_MODE_STEREO
            : FOUNDATION_LIBRARY_TREMOLO_MODE_MONO;
    } else if (slot == 1u) {
        laboratory_bitcrusher.bits = laboratory_fx_values[slot][0];
        laboratory_bitcrusher.sample_hold = laboratory_fx_values[slot][1];
        laboratory_bitcrusher.mix = (uint8_t)laboratory_fx_calibration_value(
            slot, "mix", FOUNDATION_LIBRARY_MIX_FULL);
        laboratory_bitcrusher.level = laboratory_fx_values[slot][3];
    } else if (slot == 2u) {
        laboratory_germanium_od.gain = laboratory_fx_values[slot][0];
        laboratory_germanium_od.bias = laboratory_fx_values[slot][1];
        laboratory_germanium_od.volts = laboratory_fx_values[slot][2];
        laboratory_germanium_od.mix = (uint8_t)
            laboratory_fx_calibration_value(slot, "mix",
                                             FOUNDATION_LIBRARY_MIX_FULL);
    } else if (slot == 3u) {
        laboratory_killer_bee_filter.cutoff = laboratory_fx_values[slot][0];
        laboratory_killer_bee_filter.q = laboratory_fx_values[slot][1];
        laboratory_killer_bee_filter.mode = laboratory_fx_values[slot][2];
        laboratory_killer_bee_filter.mix = (uint8_t)
            laboratory_fx_calibration_value(
                slot, "mix", FOUNDATION_LIBRARY_MIX_FULL);
    } else if (slot == 4u) {
        laboratory_rad_bone.rate = laboratory_fx_values[slot][0];
        laboratory_rad_bone.feedback = laboratory_fx_values[slot][1];
        laboratory_rad_bone.shift = laboratory_fx_values[slot][2];
        laboratory_rad_bone.mode = laboratory_fx_values[slot][3]
            ? FOUNDATION_LIBRARY_RAD_BONE_MODE_MANUAL
            : FOUNDATION_LIBRARY_RAD_BONE_MODE_AUTO;
        laboratory_rad_bone.phase_mix = (uint8_t)
            laboratory_fx_calibration_value(
                slot, "phase_mix", 64);
    }
}

static void laboratory_fx_reset_slot(uint32_t slot)
{
    const FoundationLibraryEffect *effect =
        laboratory_fx_effect_for_slot(slot);
    void *state = laboratory_fx_state_for_slot(slot);

    if (!effect || !state)
        return;
    effect->reset(state);
    laboratory_fx_sync_slot(slot);
}

static void laboratory_fx_parameter_text(uint32_t slot, uint32_t index,
                                          char *out)
{
    const FoundationLibraryEffect *effect =
        laboratory_fx_effect_for_slot(slot);

    if (!effect || index >= effect->parameter_count) {
        laboratory_int_text(0, out);
        return;
    }
    laboratory_int_text(laboratory_fx_values[slot][index], out);
}

static int32_t laboratory_sine_q15(uint32_t phase, uint8_t channel);

static void draw_laboratory_splash_row(const uint8_t *row, uint32_t y)
{
    uint32_t x = 0u;

    while (x < laboratory_splash_width) {
        uint32_t color_index =
            (row[x >> 1] >> ((x & 1u) * 4u)) & 0x0Fu;
        uint32_t start = x++;

        while (x < laboratory_splash_width
               && (((row[x >> 1] >> ((x & 1u) * 4u)) & 0x0Fu)
                   == color_index))
            ++x;
        cv_rect((int32_t)start, (int32_t)y, (int32_t)(x - start), 1,
                laboratory_splash_colors[color_index]);
    }
}

static void draw_laboratory_splash(void)
{
    static uint8_t window[4096];
    static uint8_t row[LAB_SPLASH_ROW_BYTES];
    uint32_t input = 0u;
    uint32_t output = 0u;
    uint32_t window_position = 0u;
    uint32_t row_bytes = 0u;
    uint8_t control = 0u;
    uint8_t control_bits = 0u;

    cv_begin(laboratory_splash_width, laboratory_splash_height,
             laboratory_splash_colors[0]);
    while (output < laboratory_splash_width * laboratory_splash_height
           && input < laboratory_splash_data_size) {
        if (!control_bits) {
            control = laboratory_splash_data[input++];
            control_bits = 8u;
        }
        if (control & 1u) {
            uint8_t value = laboratory_splash_data[input++];
            window[window_position] = value;
            row[row_bytes++] = value;
            window_position = (window_position + 1u) & 4095u;
            ++output;
            if (row_bytes == LAB_SPLASH_ROW_BYTES) {
                draw_laboratory_splash_row(
                    row, (output / LAB_SPLASH_ROW_BYTES) - 1u);
                row_bytes = 0u;
            }
        } else {
            uint32_t offset =
                ((uint32_t)laboratory_splash_data[input] << 4)
                | ((uint32_t)laboratory_splash_data[input + 1u] >> 4);
            uint32_t length =
                (laboratory_splash_data[input + 1u] & 0x0Fu) + 3u;
            input += 2u;
            for (uint32_t index = 0u;
                 index < length
                 && output < laboratory_splash_width * laboratory_splash_height;
                 ++index) {
                uint8_t value =
                    window[(window_position - offset) & 4095u];
                window[window_position] = value;
                row[row_bytes++] = value;
                window_position = (window_position + 1u) & 4095u;
                ++output;
                if (row_bytes == LAB_SPLASH_ROW_BYTES) {
                    draw_laboratory_splash_row(
                        row, (output / LAB_SPLASH_ROW_BYTES) - 1u);
                    row_bytes = 0u;
                }
            }
        }
        control >>= 1;
        --control_bits;
    }
    cv_text(8, 168, &FONT_T, PRODUCT_VERSION_LABEL, RGB(255, 184, 70));
    cv_blit(0, 0);
}

/* The shared LFO helper is intentionally limited to 20 Hz.  The Laboratory
 * needs an audio-rate test oscillator, so calculate its Q0.32 increment with
 * bounded fixed-point refinement during configuration, never in the audio
 * callback. */
static uint32_t laboratory_phase_increment_for_frequency(
    uint32_t frequency_centihz)
{
    const uint32_t sample_rate_centihz =
        LAB_SAMPLE_RATE_HZ * LAB_CENTIHZ_PER_HZ;
    uint32_t remainder = frequency_centihz % sample_rate_centihz;
    uint32_t increment = frequency_centihz / sample_rate_centihz;

    for (uint32_t bit = 0u; bit < 32u; ++bit) {
        remainder <<= 1;
        increment <<= 1;
        if (remainder >= sample_rate_centihz) {
            remainder -= sample_rate_centihz;
            increment |= 1u;
        }
    }
    return increment;
}

void app_splash(void)
{
    draw_laboratory_splash();
#ifndef PLAT_HOST
    fm1_delay_ms(3000u);
#endif
}

static int32_t laboratory_waveform_q15(uint32_t phase, uint8_t channel)
{
    uint8_t waveform = laboratory_waveform[channel];

    switch (waveform) {
    case LAB_SINE:
        return laboratory_sine_q15(phase, channel);
    case LAB_TRIANGLE:
    {
        uint32_t position = phase >> 16;
        uint32_t level;

        if (position < laboratory_duty_point[channel]) {
            level = (position * laboratory_triangle_rise_scale[channel]) >> 16;
            return (int32_t)level - 32768;
        }
        level = ((position - laboratory_duty_point[channel]) *
                 laboratory_triangle_fall_scale[channel]) >> 16;
        return 32767 - (int32_t)level;
    }
    case LAB_SQUARE:
        return phase < ((uint32_t)laboratory_duty_cycle[channel] << 25)
            ? 32767 : -32768;
    default:
        return 0;
    }
}

static int32_t laboratory_sine_q15(uint32_t phase, uint8_t channel)
{
    uint32_t position = phase >> 16;
    uint32_t shaped_phase;

    if (position < laboratory_duty_point[channel]) {
        shaped_phase = (position * laboratory_sine_rise_scale[channel]) >> 16;
    } else {
        shaped_phase = 32768u + ((position - laboratory_duty_point[channel]) *
                                 laboratory_sine_fall_scale[channel] >> 16);
    }
    return fm_lfo_sine_q15(shaped_phase << 16);
}

static void laboratory_update_duty_shape(uint8_t channel)
{
    uint32_t rise = ((uint32_t)laboratory_duty_cycle[channel] * 65535u) /
        127u;
    uint32_t fall = 65535u - rise;

    if (!rise)
        rise = 1u;
    if (!fall)
        fall = 1u;
    laboratory_duty_point[channel] = rise;
    laboratory_triangle_rise_scale[channel] = (65535u << 16) / rise;
    laboratory_triangle_fall_scale[channel] = (65535u << 16) / fall;
    laboratory_sine_rise_scale[channel] = (32768u << 16) / rise;
    laboratory_sine_fall_scale[channel] = (32768u << 16) / fall;
}

static uint32_t laboratory_frequency_max_centihz(uint8_t waveform)
{
    return (waveform == LAB_SINE
        ? LAB_SINE_FREQUENCY_MAX_HZ
        : LAB_ALL_WAVE_FREQUENCY_MAX_HZ) * LAB_CENTIHZ_PER_HZ;
}

static void laboratory_update_frequency(uint8_t channel)
{
    const int32_t minimum =
        (int32_t)(LAB_FREQUENCY_MIN_HZ * LAB_CENTIHZ_PER_HZ);
    const int32_t maximum =
        (int32_t)laboratory_frequency_max_centihz(
            laboratory_waveform[channel]);
    int32_t effective = (int32_t)
        laboratory_frequency_centihz[channel][laboratory_waveform[channel]];

    if (effective < minimum)
        effective = minimum;
    if (effective > maximum)
        effective = maximum;
    laboratory_effective_frequency_centihz[channel] = (uint32_t)effective;
    laboratory_phase_increment[channel] =
        laboratory_phase_increment_for_frequency(
            laboratory_effective_frequency_centihz[channel]);
}

static uint32_t laboratory_magnitude(int32_t sample)
{
    return sample < 0 ? (uint32_t)(-sample) : (uint32_t)sample;
}

/* Q23 input scaled by Q12 master without a target-unsafe wide multiply. */
static int32_t laboratory_apply_master(int32_t sample, uint32_t master)
{
    if (master >= 4096u)
        return sample;
    return (sample / 16) * (int32_t)master / 256;
}

static int16_t laboratory_scope_sample(int32_t sample_q23)
{
    int32_t sample_q15 = sample_q23 / 256;

    if (sample_q15 < -32768)
        sample_q15 = -32768;
    if (sample_q15 > 32767)
        sample_q15 = 32767;
    return (int16_t)sample_q15;
}

static const uint32_t laboratory_scope_time_div_us[
    LAB_SCOPE_TIME_DIV_COUNT] = {
    10000u, 20000u, 50000u, 100000u,
    200000u, 500000u, 1000000u
};

static uint32_t laboratory_scope_time_div_samples(void)
{
    uint32_t microseconds = laboratory_scope_time_div_us[
        laboratory_scope_time_div];
    uint32_t total = microseconds * 10u * LAB_SAMPLE_RATE_HZ;

    return (total + 999999u) / 1000000u;
}

static uint32_t laboratory_scope_capture_stride_for_time_div(void)
{
    uint32_t samples = laboratory_scope_time_div_samples();
    uint32_t stride = (samples + LAB_SCOPE_HISTORY_POINTS - 1u) /
        LAB_SCOPE_HISTORY_POINTS;

    return stride ? stride : 1u;
}

static void laboratory_scope_reset_capture(void)
{
    laboratory_scope_sequence++;
    laboratory_scope_capture_stride =
        laboratory_scope_capture_stride_for_time_div();
    laboratory_scope_capture_count = 0u;
    laboratory_scope_write = 0u;
    laboratory_xy_write = 0u;
    laboratory_xy_count = 0u;
    laboratory_xy_render_count = 0u;
    laboratory_scope_ready = 0u;
    laboratory_xy_ready = 0u;
    laboratory_scope_trigger_valid[0] = 0u;
    laboratory_scope_trigger_valid[1] = 0u;
    laboratory_scope_trigger_misses[0] = 0u;
    laboratory_scope_trigger_misses[1] = 0u;
    laboratory_scope_sequence++;
}

static const char *laboratory_scope_time_div_name(void)
{
    static const char *const names[LAB_SCOPE_TIME_DIV_COUNT] = {
        "10ms", "20ms", "50ms", "100ms",
        "200ms", "500ms", "1s"
    };

    return names[laboratory_scope_time_div];
}

static void laboratory_scope_add(int32_t left_q23, int32_t right_q23)
{
    int16_t left = laboratory_scope_sample(left_q23);
    int16_t right = laboratory_scope_sample(right_q23);

    if (!laboratory_scope_capture_count) {
        laboratory_scope_bucket_left_min = left;
        laboratory_scope_bucket_left_max = left;
        laboratory_scope_bucket_right_min = right;
        laboratory_scope_bucket_right_max = right;
    } else {
        if (left < laboratory_scope_bucket_left_min)
            laboratory_scope_bucket_left_min = left;
        if (left > laboratory_scope_bucket_left_max)
            laboratory_scope_bucket_left_max = left;
        if (right < laboratory_scope_bucket_right_min)
            laboratory_scope_bucket_right_min = right;
        if (right > laboratory_scope_bucket_right_max)
            laboratory_scope_bucket_right_max = right;
    }
    laboratory_scope_capture_count++;
    if (laboratory_scope_capture_count < laboratory_scope_capture_stride)
        return;
    laboratory_scope_left[laboratory_scope_write] =
        laboratory_magnitude(laboratory_scope_bucket_left_max)
            >= laboratory_magnitude(laboratory_scope_bucket_left_min)
        ? laboratory_scope_bucket_left_max : laboratory_scope_bucket_left_min;
    laboratory_scope_right[laboratory_scope_write] =
        laboratory_magnitude(laboratory_scope_bucket_right_max)
            >= laboratory_magnitude(laboratory_scope_bucket_right_min)
        ? laboratory_scope_bucket_right_max : laboratory_scope_bucket_right_min;
    laboratory_scope_write++;
    if (laboratory_scope_write >= LAB_SCOPE_HISTORY_POINTS)
        laboratory_scope_write = 0u;
    laboratory_scope_capture_count = 0u;
    laboratory_scope_ready = 1u;
}

static void laboratory_xy_add(int32_t left_q23, int32_t right_q23)
{
    laboratory_xy_left[laboratory_xy_write] =
        laboratory_scope_sample(left_q23);
    laboratory_xy_right[laboratory_xy_write] =
        laboratory_scope_sample(right_q23);
    laboratory_xy_write++;
    if (laboratory_xy_write >= LAB_XY_HISTORY_POINTS)
        laboratory_xy_write = 0u;
    if (laboratory_xy_count < LAB_XY_HISTORY_POINTS)
        laboratory_xy_count++;
    laboratory_xy_ready = 1u;
}

static void laboratory_update_usb_state(void)
{
    plat_usb_audio_stats_t stats;

    plat_usb_audio_stats(&stats);
    laboratory_usb_active = stats.out_alt != 0u;
    laboratory_usb_play_frames = stats.out_frames;
}

static const char *laboratory_measurement_name(void)
{
    static const char *const names[LAB_MEASUREMENT_METRIC_COUNT] = {
        "PEAK", "RMS", "MEAN", "P-P", "CLIP"
    };
    return names[laboratory_measurement_metric];
}

static int32_t laboratory_measurement_value(const FmMeasurement *measurement)
{
    switch (laboratory_measurement_metric) {
    case LAB_MEASUREMENT_RMS:
        return fm_measurement_rms_q23(measurement);
    case LAB_MEASUREMENT_MEAN:
        return fm_measurement_mean_q23(measurement);
    case LAB_MEASUREMENT_PEAK_TO_PEAK:
        return fm_measurement_peak_to_peak_q23(measurement);
    case LAB_MEASUREMENT_CLIPPED:
        return measurement->clipped;
    case LAB_MEASUREMENT_PEAK:
    default:
        return fm_measurement_peak_q23(measurement);
    }
}

static int32_t laboratory_measurement_value_for_metric(
    const FmMeasurement *measurement, uint8_t metric)
{
    int32_t value;

    if (!measurement || !measurement->count)
        return 0;
    switch (metric) {
    case LAB_MEASUREMENT_RMS:
        value = fm_measurement_rms_q23(measurement);
        break;
    case LAB_MEASUREMENT_MEAN:
        value = fm_measurement_mean_q23(measurement);
        break;
    case LAB_MEASUREMENT_PEAK_TO_PEAK:
        value = fm_measurement_peak_to_peak_q23(measurement);
        break;
    case LAB_MEASUREMENT_CLIPPED:
        return measurement->clipped;
    case LAB_MEASUREMENT_PEAK:
    default:
        value = fm_measurement_peak_q23(measurement);
        break;
    }
    return value;
}

static int32_t laboratory_stereo_measurement_value_for_metric(
    const FmStereoMeasurement *measurement, uint8_t metric)
{
    int32_t left = laboratory_measurement_value_for_metric(
        &measurement->left, metric);
    int32_t right = laboratory_measurement_value_for_metric(
        &measurement->right, metric);

    if (metric == LAB_MEASUREMENT_CLIPPED)
        return left || right;
    return laboratory_magnitude(left) >= laboratory_magnitude(right)
        ? left : right;
}

static void laboratory_measurement_text(
    const FmStereoMeasurement *measurement, uint8_t metric, char *out)
{
    const uint32_t full_scale = FOUNDATION_LIBRARY_AUDIO_MAX;
    const uint32_t scale = metric == LAB_MEASUREMENT_PEAK_TO_PEAK
        ? 1000u : 10000u;
    int32_t value;
    uint32_t magnitude;
    uint32_t whole;
    uint32_t fraction;
    char whole_text[16];
    char *cursor;

    if (!measurement || !measurement->left.count) {
        laboratory_int_text(0, out);
        return;
    }
    if (metric == LAB_MEASUREMENT_CLIPPED) {
        laboratory_int_text(
            measurement->left.clipped || measurement->right.clipped,
            out);
        return;
    }
    value = laboratory_stereo_measurement_value_for_metric(measurement, metric);
    magnitude = laboratory_magnitude(value);
    whole = magnitude / full_scale;
    fraction = ((magnitude % full_scale) / 1024u * scale)
        / (full_scale / 1024u);
    fraction += whole * scale;
    whole = fraction / scale;
    fraction %= scale;
    if (value < 0)
        *out++ = '-';
    laboratory_int_text((int32_t)whole, whole_text);
    cursor = whole_text;
    while (*cursor)
        *out++ = *cursor++;
    *out++ = '.';
    if (scale == 1000u) {
        *out++ = (char)('0' + (fraction / 100u) % 10u);
    } else {
        *out++ = (char)('0' + (fraction / 1000u) % 10u);
        *out++ = (char)('0' + (fraction / 100u) % 10u);
    }
    if (scale == 1000u)
        *out++ = (char)('0' + (fraction / 10u) % 10u);
    *out = 0;
}

static int32_t laboratory_stereo_measurement_value(
    const FmStereoMeasurement *measurement)
{
    int32_t left = laboratory_measurement_value(&measurement->left);
    int32_t right = laboratory_measurement_value(&measurement->right);

    if (laboratory_measurement_metric == LAB_MEASUREMENT_CLIPPED)
        return left || right;
    return laboratory_magnitude(left) >= laboratory_magnitude(right)
        ? left : right;
}

void app_init(void)
{
    laboratory_phase[0] = 0u;
    laboratory_phase[1] = 0u;
    laboratory_gestures = (FmGestureRouter){0};
    fm_display_invalidate(&laboratory_display);
    fm_page_controller_init(&laboratory_pages);
    laboratory_build_page_descriptors();
    laboratory_last_gen_page = LAB_PAGE_GEN;
    laboratory_last_scope_page = LAB_PAGE_SCOPE;
    laboratory_return_page = LAB_PAGE_XY;
    laboratory_pages.active_id = LAB_PAGE_XY;
    laboratory_leds = (FmLedFrame){0};
    laboratory_credits_page = 0u;
    laboratory_boot_sampled = 0u;
    laboratory_developer_ui = 0u;
    laboratory_developer_page = 0u;
    laboratory_easter_active = 0u;
    laboratory_easter_frame = 0u;
    laboratory_easter_phase = 0u;
    laboratory_easter_next_ms = 0u;
    laboratory_fx_selected = 0u;
    laboratory_fx_calibration_page = 0u;
    for (uint32_t slot = 0u; slot < LAB_FX_SLOT_COUNT; ++slot)
        laboratory_fx_slot_enabled[slot] = 0u;
    for (uint32_t slot = 0u; slot < LAB_FX_SLOT_COUNT; ++slot) {
        const FoundationLibraryEffect *effect =
            laboratory_fx_effect_for_slot(slot);
        void *state = laboratory_fx_state_for_slot(slot);

        for (uint32_t index = 0u; index < LAB_FX_PARAMETER_COUNT; ++index)
            laboratory_fx_values[slot][index] = 0u;
        for (uint32_t index = 0u;
             index < FOUNDATION_LIBRARY_MAX_CALIBRATION_PARAMETERS; ++index)
            laboratory_fx_calibration_values[slot][index] = 0;
        if (!effect || !state)
            continue;
        for (uint32_t index = 0u; index < effect->parameter_count; ++index)
            laboratory_fx_values[slot][index] = (uint8_t)
                effect->parameters[index].initial;
        uint32_t calibration_count = laboratory_fx_calibration_count(effect);
        for (uint32_t index = 0u; index < calibration_count; ++index)
            laboratory_fx_calibration_values[slot][index] =
                foundation_library_clamp_calibration_parameter(
                    &effect->calibration->parameters[index],
                    effect->calibration->parameters[index].initial);
        effect->init(state, LAB_SAMPLE_RATE_HZ);
        laboratory_fx_reset_slot(slot);
    }
    laboratory_output_peak = 0u;
    laboratory_input_peak = 0u;
    laboratory_usb_play_frames = 0u;
    fm_main_output_init(&laboratory_main_output);
    fm_main_output_set_db(&laboratory_main_output, LAB_MAIN_DB_DEFAULT);
    laboratory_usb_active = 0u;
    laboratory_measurement_metric = LAB_MEASUREMENT_PEAK;
    fm_measurement_bank_init(&laboratory_input_measurement);
    fm_measurement_bank_init(&laboratory_output_measurement);
    for (uint32_t index = 0u; index < LAB_SCOPE_HISTORY_POINTS; ++index) {
        laboratory_scope_left[index] = 0;
        laboratory_scope_right[index] = 0;
        laboratory_scope_render_left[index] = 0;
        laboratory_scope_render_right[index] = 0;
        laboratory_xy_left[index] = 0;
        laboratory_xy_right[index] = 0;
        laboratory_xy_render_left[index] = 0;
        laboratory_xy_render_right[index] = 0;
    }
    laboratory_scope_write = 0u;
    laboratory_scope_render_write = 0u;
    laboratory_xy_write = 0u;
    laboratory_xy_render_write = 0u;
    laboratory_xy_count = 0u;
    laboratory_xy_render_count = 0u;
    laboratory_xy_ready = 0u;
    laboratory_scope_time_div = LAB_SCOPE_TIME_DIV_DEFAULT;
    laboratory_scope_capture_stride =
        laboratory_scope_capture_stride_for_time_div();
    laboratory_scope_capture_count = 0u;
    laboratory_scope_bucket_left_min = 0;
    laboratory_scope_bucket_left_max = 0;
    laboratory_scope_bucket_right_min = 0;
    laboratory_scope_bucket_right_max = 0;
    laboratory_scope_ready = 0u;
    laboratory_scope_gain_q8 = LAB_SCOPE_GAIN_Q8_ONE;
    laboratory_scope_sequence = 0u;
    laboratory_scope_scale_q8 = LAB_SCOPE_SCALE_DEFAULT_Q8;
    laboratory_touch_keys_previous = 0u;
    laboratory_active_channel = 0u;
    for (uint32_t channel = 0u; channel < 2u; ++channel) {
        laboratory_scope_x_offset[channel] = 0;
        laboratory_scope_y_offset[channel] = 0;
        laboratory_scope_x_zoom_q8[channel] = LAB_SCOPE_ZOOM_DEFAULT_Q8;
        laboratory_scope_y_zoom_q8[channel] = LAB_SCOPE_ZOOM_DEFAULT_Q8;
        laboratory_scope_trigger_offset[channel] = 0u;
        laboratory_scope_trigger_valid[channel] = 0u;
        laboratory_scope_trigger_misses[channel] = 0u;
    }
    for (uint32_t index = 0u; index < NE; ++index)
        laboratory_encoder_acceleration[index] = (FmEncoderAcceleration){0};
    laboratory_running = 0u;
    for (uint32_t channel = 0u; channel < 2u; ++channel) {
        laboratory_amplitude_q12[channel] = LAB_AMPLITUDE_Q12_DEFAULT;
        laboratory_waveform[channel] = LAB_SINE;
        laboratory_duty_cycle[channel] = 64u;
        laboratory_frequency_digit[channel] = 4u;
        for (uint32_t index = 0u; index < LAB_WAVEFORM_COUNT; ++index) {
            laboratory_frequency_centihz[channel][index] =
                LAB_DEFAULT_FREQUENCY_HZ * LAB_CENTIHZ_PER_HZ;
            laboratory_frequency_initialized[channel][index] = 0u;
        }
        laboratory_frequency_initialized[channel][LAB_SINE] = 1u;
        laboratory_update_duty_shape((uint8_t)channel);
        laboratory_update_frequency((uint8_t)channel);
    }
    plat_usb_audio_route(1);
}

void app_render(int32_t *lr, uint32_t n, uint32_t master_q12)
{
    const uint32_t master = master_q12 > 4096u ? 4096u : master_q12;
    const int32_t *usb_input = laboratory_usb_active
        ? plat_usb_audio_in() : 0;

    if (laboratory_fx_slot_enabled[0])
        laboratory_fx_sync_slot(0u);
    if (laboratory_fx_slot_enabled[1])
        laboratory_fx_sync_slot(1u);
    if (laboratory_fx_slot_enabled[2])
        laboratory_fx_sync_slot(2u);
    if (laboratory_fx_slot_enabled[3])
        laboratory_fx_sync_slot(3u);
    if (laboratory_fx_slot_enabled[4])
        laboratory_fx_sync_slot(4u);

    laboratory_scope_sequence++;
    for (uint32_t index = 0u; index < n; ++index) {
        int32_t output_left;
        int32_t output_right;

        if (usb_input) {
            int32_t input_left = usb_input[2u * index];
            int32_t input_right = usb_input[2u * index + 1u];
            uint32_t input_peak = laboratory_magnitude(input_left);
            uint32_t right_peak = laboratory_magnitude(input_right);

            if (right_peak > input_peak)
                input_peak = right_peak;
            if (input_peak > laboratory_input_peak)
                laboratory_input_peak = input_peak;
            output_left = laboratory_apply_master(input_left, master);
            output_right = laboratory_apply_master(input_right, master);
            fm_measurement_bank_add_stereo(
                &laboratory_input_measurement, input_left, input_right);
        } else {
            int32_t sample_left_q15 = laboratory_running
                ? laboratory_waveform_q15(laboratory_phase[0], 0u) : 0;
            int32_t sample_right_q15 = laboratory_running
                ? laboratory_waveform_q15(laboratory_phase[1], 1u) : 0;
            /* Q15 -> Q23, with master_q12 folded in before the final scale
             * so the callback never multiplies two large values. */
            output_left = (sample_left_q15 * (int32_t)master) / 16;
            output_right = (sample_right_q15 * (int32_t)master) / 16;
            output_left = laboratory_apply_master(
                output_left, laboratory_amplitude_q12[0]);
            output_right = laboratory_apply_master(
                output_right, laboratory_amplitude_q12[1]);
            if (laboratory_running) {
                laboratory_phase[0] += laboratory_phase_increment[0];
                laboratory_phase[1] += laboratory_phase_increment[1];
            }
        }

        if ((laboratory_fx_slot_enabled[0]
             || laboratory_fx_slot_enabled[1]
             || laboratory_fx_slot_enabled[2]
             || laboratory_fx_slot_enabled[3]
             || laboratory_fx_slot_enabled[4])
            && (laboratory_running || usb_input)) {
            /* Keep the audio callback on the direct, target-visible effect
             * path. Descriptors remain the registry/UI contract; registered
             * Laboratory modules are called directly to avoid indirect DSP
             * calls in the real-time callback. */
            laboratory_fx_chain_process(
                &output_left, &output_right);
        }

        /* Apply Laboratory's final output trim after the complete FX chain.
         * This changes delivered level without changing effect drive. */
        output_left = fm_main_output_apply(
            &laboratory_main_output, output_left);
        output_right = fm_main_output_apply(
            &laboratory_main_output, output_right);

        uint32_t output_peak = laboratory_magnitude(output_left);
        uint32_t right_peak = laboratory_magnitude(output_right);
        if (right_peak > output_peak)
            output_peak = right_peak;
        if (output_peak > laboratory_output_peak)
            laboratory_output_peak = output_peak;
        lr[2u * index] = output_left;
        lr[2u * index + 1u] = output_right;
        if (laboratory_running || usb_input) {
            laboratory_scope_add(output_left, output_right);
            laboratory_xy_add(output_left, output_right);
            fm_measurement_bank_add_stereo(
                &laboratory_output_measurement, output_left, output_right);
        }
    }
    laboratory_scope_sequence++;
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

void app_redraw(void)
{
    fm_display_invalidate(&laboratory_display);
}

static void laboratory_update_lights(void)
{
    const uint32_t all_buttons = (1u << NB) - 1u;
    const uint32_t all_keys = (1u << NKEYS) - 1u;

    if (laboratory_easter_active) {
        fm_led_compose(&laboratory_leds, all_buttons, all_keys,
                       1u << B_HOME, 0u, 0u, 0);
        plat_lights(laboratory_leds.bright_buttons,
                    laboratory_leds.bright_keys,
                    laboratory_leds.dim_buttons,
                    laboratory_leds.dim_keys,
                    laboratory_leds.enabled);
        plat_lights_mid(laboratory_leds.mid_buttons,
                        laboratory_leds.mid_keys);
        return;
    }

    uint32_t bright_buttons = laboratory_running
        ? (1u << B_PLAY) : 0u;
    uint32_t bright_keys = laboratory_all_key_mask;

    if (laboratory_credits_page)
        bright_buttons |= (1u << B_EDIT) | (1u << B_HOME);
    if (laboratory_developer_ui)
        bright_buttons |= (1u << B_EDIT) | (1u << B_SEL);
    if (laboratory_pages.active_id != FM_PAGE_NONE)
        bright_buttons = fm_page_controller_led_buttons(
            &laboratory_pages, laboratory_page_descriptors,
            laboratory_page_count, bright_buttons);
    if (laboratory_pages.active_id != FM_PAGE_NONE
        && fm_page_controller_page_count(
               &laboratory_pages, laboratory_page_descriptors,
               laboratory_page_count) <= 1u)
        bright_buttons &= ~(1u << B_SEL);
    if (!laboratory_credits_page && !laboratory_developer_ui
        && laboratory_is_fx_page(laboratory_pages.active_id)
        && laboratory_fx_calibration_count(
               laboratory_fx_effect_for_slot(
                   laboratory_fx_page_slot(laboratory_pages.active_id))))
        bright_buttons |= 1u << B_SEL;
    if (laboratory_credits_page)
        bright_buttons &= ~(1u << B_SEL);
    if (!laboratory_credits_page && !laboratory_developer_ui) {
        bright_buttons |= 1u << B_GLO;
        if (laboratory_has_registered_effects())
            bright_buttons |= 1u << B_FX;
    }
    if (!laboratory_credits_page && !laboratory_developer_ui)
        bright_buttons |= 1u << (laboratory_active_channel
            ? B_OCTUP : B_OCTDN);
    if (!laboratory_credits_page && !laboratory_developer_ui
        && (laboratory_is_scope_page(laboratory_pages.active_id)
            || laboratory_is_xy_page(laboratory_pages.active_id)))
        bright_keys |= (1u << LAB_SCOPE_SCALE_DOWN_KEY)
            | (1u << LAB_SCOPE_SCALE_UP_KEY);
    if (!laboratory_credits_page && !laboratory_developer_ui
        && laboratory_is_scope_page(laboratory_pages.active_id))
        bright_keys |= (1u << LAB_SCOPE_TIME_DOWN_KEY)
            | (1u << LAB_SCOPE_TIME_UP_KEY);
    if (!laboratory_credits_page && !laboratory_developer_ui
        && laboratory_effect_bank_available()
        && laboratory_is_effect_status_page(laboratory_pages.active_id))
        bright_keys |= 1u << LAB_EFFECT_BANK_SHIFT_KEY;
    fm_led_compose(&laboratory_leds, all_buttons, all_keys,
                   bright_buttons, bright_keys, 0u, 1);
    if (!laboratory_credits_page && !laboratory_easter_active
        && !laboratory_running)
        laboratory_leds.bright_buttons |= LED_PLAY_GREEN;
    laboratory_leds.dim_buttons &= ~LED_PLAY_GREEN;
    plat_lights(laboratory_leds.bright_buttons,
                laboratory_leds.bright_keys,
                laboratory_leds.dim_buttons,
                laboratory_leds.dim_keys,
                laboratory_leds.enabled);
    plat_lights_mid(laboratory_leds.mid_buttons,
                    laboratory_leds.mid_keys);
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

static void laboratory_frequency_text(uint32_t value, char *out)
{
    uint32_t whole = value / LAB_CENTIHZ_PER_HZ;
    uint32_t fraction = value % LAB_CENTIHZ_PER_HZ;

    *out++ = (char)('0' + (whole / 10000u) % 10u);
    *out++ = (char)('0' + (whole / 1000u) % 10u);
    *out++ = ',';
    *out++ = (char)('0' + (whole / 100u) % 10u);
    *out++ = (char)('0' + (whole / 10u) % 10u);
    *out++ = (char)('0' + whole % 10u);
    *out++ = '.';
    *out++ = (char)('0' + (fraction / 10u) % 10u);
    *out++ = (char)('0' + fraction % 10u);
    *out = 0;
}

static void laboratory_voltage_text(uint32_t q12, char *out)
{
    uint32_t hundredths = (q12 * 500u + 2048u) / 4096u;

    if (hundredths > 500u)
        hundredths = 500u;
    out[0] = (char)('0' + hundredths / 100u);
    out[1] = '.';
    out[2] = (char)('0' + (hundredths / 10u) % 10u);
    out[3] = (char)('0' + hundredths % 10u);
    out[4] = 0;
}

static void laboratory_duty_display_text(uint32_t duty, char *out)
{
    uint32_t tenths;

    if (duty < 1u)
        duty = 1u;
    if (duty > 127u)
        duty = 127u;
    tenths = ((duty - 1u) * 1000u + 63u) / 126u;
    out[0] = (char)('0' + tenths / 100u);
    out[1] = '.';
    out[2] = (char)('0' + (tenths / 10u) % 10u);
    out[3] = (char)('0' + tenths % 10u);
    out[4] = 0;
}

static void laboratory_draw_generator_preview(uint32_t channel)
{
    const int32_t left = 140;
    const int32_t right = 221;
    const int32_t center = 132;
    const int32_t amplitude = 24;
    int channel_color = channel ? LAB_SCOPE_RIGHT_COLOR : LAB_SCOPE_LEFT_COLOR;
    int32_t previous_y = center;

    for (int32_t x = left; x <= right; ++x) {
        uint32_t phase = (uint32_t)(x - left)
            * LAB_GENERATOR_PREVIEW_PHASE_STEP;
        int32_t sample = laboratory_waveform_q15(phase, (uint8_t)channel);
        int32_t y = center - (sample * amplitude) / 32768;

        if (y < 104)
            y = 104;
        if (y > 160)
            y = 160;
        if (y < previous_y) {
            for (int32_t point = y; point <= previous_y; ++point)
                cv_rect(x, point, 1, 1, channel_color);
        } else {
            for (int32_t point = previous_y; point <= y; ++point)
                cv_rect(x, point, 1, 1, channel_color);
        }
        previous_y = y;
    }
}

/* Display-only gain: use one recent stereo peak so channel balance is kept. */
static void laboratory_update_scope_display_gain(void)
{
    uint32_t peak_q15 = 0u;
    uint32_t desired_gain_q8;
    uint32_t delta;

    if (laboratory_output_measurement.ready) {
        peak_q15 = laboratory_output_measurement.completed.left.peak_q15;
        if (laboratory_output_measurement.completed.right.peak_q15 > peak_q15)
            peak_q15 = laboratory_output_measurement.completed.right.peak_q15;
    }
    if (!peak_q15) {
        desired_gain_q8 = LAB_SCOPE_GAIN_Q8_ONE;
    } else {
        desired_gain_q8 =
            (LAB_SCOPE_TARGET_Q15 * LAB_SCOPE_GAIN_Q8_ONE +
             peak_q15 / 2u) / peak_q15;
        if (desired_gain_q8 < LAB_SCOPE_GAIN_Q8_ONE)
            desired_gain_q8 = LAB_SCOPE_GAIN_Q8_ONE;
        if (desired_gain_q8 > LAB_SCOPE_GAIN_Q8_MAX)
            desired_gain_q8 = LAB_SCOPE_GAIN_Q8_MAX;
    }
    if (laboratory_scope_gain_q8 < desired_gain_q8) {
        delta = (desired_gain_q8 - laboratory_scope_gain_q8 + 3u) / 4u;
        laboratory_scope_gain_q8 += delta;
    } else if (laboratory_scope_gain_q8 > desired_gain_q8) {
        delta = (laboratory_scope_gain_q8 - desired_gain_q8 + 3u) / 4u;
        laboratory_scope_gain_q8 -= delta;
    }
}

static uint32_t laboratory_scope_display_gain_q8(void)
{
    uint32_t gain = (laboratory_scope_gain_q8 *
                     laboratory_scope_scale_q8 + 128u) / 256u;

    if (gain < LAB_SCOPE_GAIN_Q8_ONE)
        gain = LAB_SCOPE_GAIN_Q8_ONE;
    if (gain > LAB_SCOPE_DISPLAY_GAIN_Q8_MAX)
        gain = LAB_SCOPE_DISPLAY_GAIN_Q8_MAX;
    return gain;
}

static void laboratory_scope_scale_text(char *out)
{
    uint32_t whole = laboratory_scope_scale_q8 / 256u;
    uint32_t fraction = ((laboratory_scope_scale_q8 % 256u) * 100u +
                         128u) / 256u;

    out[0] = (char)('0' + whole);
    out[1] = '.';
    out[2] = (char)('0' + (fraction / 10u) % 10u);
    out[3] = (char)('0' + fraction % 10u);
    out[4] = 'X';
    out[5] = 0;
}

static int32_t laboratory_scope_abs(int32_t value)
{
    return value < 0 ? -value : value;
}

/* Copy a coherent render window so the audio callback cannot tear the newest
 * part of the waveform while the foreground renderer is reading it. */
static void laboratory_scope_snapshot(void)
{
    for (uint32_t attempt = 0u; attempt < 3u; ++attempt) {
        uint32_t before = laboratory_scope_sequence;
        uint16_t write;

        if (before & 1u)
            continue;
        write = laboratory_scope_write;
        for (uint32_t index = 0u; index < LAB_SCOPE_HISTORY_POINTS;
             ++index) {
            laboratory_scope_render_left[index] = laboratory_scope_left[index];
            laboratory_scope_render_right[index] = laboratory_scope_right[index];
        }
        for (uint32_t index = 0u; index < LAB_XY_HISTORY_POINTS;
             ++index) {
            laboratory_xy_render_left[index] = laboratory_xy_left[index];
            laboratory_xy_render_right[index] = laboratory_xy_right[index];
        }
        if (before == laboratory_scope_sequence
            && !(laboratory_scope_sequence & 1u)) {
            laboratory_scope_render_write = write;
            laboratory_xy_render_write = laboratory_xy_write;
            laboratory_xy_render_count = laboratory_xy_count;
            return;
        }
    }
}

/* Map bipolar Q15 data into a centered vertical viewport at any origin. */
static int32_t laboratory_scope_map_y(int32_t sample_q15,
                                      int32_t center_y,
                                      int32_t half_height,
                                      uint32_t gain_q8,
                                      int32_t y_offset,
                                      uint32_t y_zoom_q8)
{
    int32_t scaled = (sample_q15 * (int32_t)y_zoom_q8) /
        (int32_t)LAB_SCOPE_GAIN_Q8_ONE;
    scaled = (scaled * (int32_t)gain_q8) /
        (int32_t)LAB_SCOPE_GAIN_Q8_ONE;
    int32_t y = center_y + y_offset -
        (scaled * half_height) / 32768;

    if (y < center_y + y_offset - half_height)
        y = center_y + y_offset - half_height;
    if (y > center_y + y_offset + half_height)
        y = center_y + y_offset + half_height;
    if (y < LAB_SCOPE_VIEW_TOP)
        y = LAB_SCOPE_VIEW_TOP;
    if (y > LAB_SCOPE_VIEW_BOTTOM)
        y = LAB_SCOPE_VIEW_BOTTOM;
    return y;
}

static uint32_t laboratory_scope_sample_index(uint32_t point,
                                              uint8_t channel,
                                              uint32_t window,
                                              uint32_t trigger_index)
{
    int32_t start;
    int32_t sample;

    start = (int32_t)trigger_index - (int32_t)(window / 4u)
        + laboratory_scope_x_offset[channel];
    sample = start + (int32_t)((point * (window - 1u)) /
                               (LAB_SCOPE_DISPLAY_POINTS - 1u));
    sample %= (int32_t)LAB_SCOPE_HISTORY_POINTS;
    if (sample < 0)
        sample += (int32_t)LAB_SCOPE_HISTORY_POINTS;
    return (uint32_t)sample;
}

static uint32_t laboratory_scope_window(uint8_t channel)
{
    uint32_t zoom_q8 = laboratory_scope_x_zoom_q8[channel];
    uint32_t samples = laboratory_scope_time_div_samples();
    uint32_t window = (samples + laboratory_scope_capture_stride - 1u) /
        laboratory_scope_capture_stride;

    window = (window * LAB_SCOPE_GAIN_Q8_ONE + zoom_q8 / 2u) /
        zoom_q8;

    if (window < 1u)
        window = 1u;
    if (window > LAB_SCOPE_HISTORY_POINTS)
        window = LAB_SCOPE_HISTORY_POINTS;
    return window;
}

static uint32_t laboratory_scope_find_trigger_offset(
    const int16_t *samples, int32_t search_start, uint32_t window,
    uint32_t first_offset, uint32_t last_offset, uint32_t preferred,
    int32_t threshold)
{
    uint32_t best_index = 0u;
    int32_t best_distance = (int32_t)window + 1;

    if (window < 2u)
        return window;
    if (last_offset >= window - 1u)
        last_offset = window - 2u;
    for (uint32_t offset = first_offset; offset <= last_offset; ++offset) {
        uint32_t index = ((uint32_t)search_start + offset) %
            LAB_SCOPE_HISTORY_POINTS;
        uint32_t next_index = (index + 1u) % LAB_SCOPE_HISTORY_POINTS;

        if (samples[index] < -threshold
            && samples[next_index] >= threshold) {
            int32_t distance = laboratory_scope_abs(
                (int32_t)offset - (int32_t)preferred);
            if (distance < best_distance) {
                best_distance = distance;
                best_index = offset;
            }
        }
    }
    return best_distance <= (int32_t)window ? best_index : window;
}

static uint32_t laboratory_scope_trigger_index(uint8_t channel,
                                                uint32_t window)
{
    const int16_t *samples = channel
        ? laboratory_scope_render_right : laboratory_scope_render_left;
    int32_t search_start = (int32_t)laboratory_scope_render_write
        - (int32_t)window;
    uint32_t best_index;
    uint32_t previous_index;
    uint32_t target = window / 4u;
    uint32_t radius = LAB_SCOPE_TRIGGER_LOCK_RADIUS;

    while (search_start < 0)
        search_start += (int32_t)LAB_SCOPE_HISTORY_POINTS;

    if (laboratory_scope_trigger_valid[channel]) {
        previous_index = laboratory_scope_trigger_offset[channel];
        if (previous_index >= window)
            laboratory_scope_trigger_valid[channel] = 0u;
        else {
            uint32_t first = previous_index > radius
                ? previous_index - radius : 0u;
            uint32_t last = previous_index + radius;

            best_index = laboratory_scope_find_trigger_offset(
                samples, search_start, window, first, last, previous_index,
                LAB_SCOPE_TRIGGER_HYSTERESIS_Q15);
            if (best_index < window) {
                laboratory_scope_trigger_misses[channel] = 0u;
                laboratory_scope_trigger_offset[channel] =
                    (uint16_t)best_index;
                return ((uint32_t)search_start + best_index) %
                    LAB_SCOPE_HISTORY_POINTS;
            }
            if (laboratory_scope_trigger_misses[channel]
                < LAB_SCOPE_TRIGGER_MISS_LIMIT)
                laboratory_scope_trigger_misses[channel]++;
            else
                laboratory_scope_trigger_valid[channel] = 0u;
            if (laboratory_scope_trigger_valid[channel])
                return ((uint32_t)search_start + previous_index) %
                    LAB_SCOPE_HISTORY_POINTS;
        }
    }

    best_index = laboratory_scope_find_trigger_offset(
        samples, search_start, window, 0u, window - 1u, target,
        LAB_SCOPE_TRIGGER_HYSTERESIS_Q15);
    if (best_index >= window)
        best_index = laboratory_scope_find_trigger_offset(
            samples, search_start, window, 0u, window - 1u, target, 0);
    if (best_index >= window)
        best_index = target;
    laboratory_scope_trigger_offset[channel] = (uint16_t)best_index;
    laboratory_scope_trigger_valid[channel] = 1u;
    laboratory_scope_trigger_misses[channel] = 0u;
    return ((uint32_t)search_start + best_index) %
        LAB_SCOPE_HISTORY_POINTS;
}

static void laboratory_scope_draw_segment(int32_t x0, int32_t y0,
                                          int32_t x1, int32_t y1,
                                          int color)
{
    int32_t dx = laboratory_scope_abs(x1 - x0);
    int32_t dy = laboratory_scope_abs(y1 - y0);
    int32_t sx = x0 < x1 ? 1 : -1;
    int32_t sy = y0 < y1 ? 1 : -1;
    int32_t error = dx - dy;

    for (;;) {
        cv_rect(x0, y0, 1, 1, color);
        if (x0 == x1 && y0 == y1)
            break;
        int32_t doubled = error * 2;
        if (doubled > -dy) {
            error -= dy;
            x0 += sx;
        }
        if (doubled < dx) {
            error += dx;
            y0 += sy;
        }
    }
}

static void laboratory_draw_scope(uint32_t display_gain_q8)
{
    const uint8_t dedicated_scope =
        laboratory_is_scope_page(laboratory_pages.active_id);
    const int32_t left_center = dedicated_scope ? 124 : 180;
    const int32_t right_center = dedicated_scope ? 124 : 200;
    const int32_t half_height = dedicated_scope ? 82 : 8;
    const int32_t trace_x = dedicated_scope ? 16 : 30;
    const uint32_t trace_width = dedicated_scope ? 198u : 188u;
    uint32_t left_window = laboratory_scope_window(0u);
    uint32_t right_window = laboratory_scope_window(1u);
    uint32_t left_trigger = laboratory_scope_trigger_index(
        0u, left_window);
    uint32_t right_trigger = laboratory_scope_trigger_index(
        1u, right_window);
    int32_t previous_left_x = 0;
    int32_t previous_left_y = 0;
    int32_t previous_right_x = 0;
    int32_t previous_right_y = 0;

    laboratory_scope_snapshot();

    if (!dedicated_scope) {
        cv_rect(20, 168, 200, 42, C_LINE);
        cv_rect(30, left_center, 188, 1, C_DIM);
        cv_rect(30, right_center, 188, 1, C_DIM);
        cv_text(21, 170, &FONT_T, "L", LAB_SCOPE_LEFT_COLOR);
        cv_text(21, 190, &FONT_T, "R", LAB_SCOPE_RIGHT_COLOR);
    }
    for (uint32_t point = 0u; point < LAB_SCOPE_DISPLAY_POINTS; ++point) {
        uint32_t left_index = laboratory_scope_sample_index(
            point, 0u, left_window, left_trigger);
        uint32_t right_index = laboratory_scope_sample_index(
            point, 1u, right_window, right_trigger);
        int32_t left_y;
        int32_t right_y;
        int32_t x;

        x = trace_x + (int32_t)((point * trace_width) /
                           (LAB_SCOPE_DISPLAY_POINTS - 1u));
        left_y = laboratory_scope_map_y(
            laboratory_scope_render_left[left_index], left_center, half_height,
            display_gain_q8, laboratory_scope_y_offset[0],
            laboratory_scope_y_zoom_q8[0]);
        right_y = laboratory_scope_map_y(
            laboratory_scope_render_right[right_index], right_center, half_height,
            display_gain_q8, laboratory_scope_y_offset[1],
            laboratory_scope_y_zoom_q8[1]);
        if (point) {
            laboratory_scope_draw_segment(
                previous_left_x, previous_left_y, x, left_y,
                LAB_SCOPE_LEFT_COLOR);
            laboratory_scope_draw_segment(
                previous_right_x, previous_right_y, x, right_y,
                LAB_SCOPE_RIGHT_COLOR);
        } else {
            cv_rect(x, left_y, 1, 1, LAB_SCOPE_LEFT_COLOR);
            cv_rect(x, right_y, 1, 1, LAB_SCOPE_RIGHT_COLOR);
        }
        previous_left_x = x;
        previous_left_y = left_y;
        previous_right_x = x;
        previous_right_y = right_y;
    }
}

static int32_t laboratory_xy_map(int16_t sample_q15, int32_t center,
                                 int32_t half_extent, uint32_t gain_q8)
{
    int32_t scaled = ((int32_t)sample_q15 * (int32_t)gain_q8) / 256;
    int32_t offset = (scaled * half_extent) / 32768;
    int32_t coordinate = center + offset;

    if (coordinate < center - half_extent)
        coordinate = center - half_extent;
    if (coordinate > center + half_extent)
        coordinate = center + half_extent;
    return coordinate;
}

static void laboratory_page_strings(char *number, char *count);
static void laboratory_draw_scope_fx_status(void);
static void laboratory_draw_xy_fx_parameters(void);

static void laboratory_draw_xy_page(void)
{
    const int32_t center_x = 120;
    const int32_t center_y = 124;
    const int32_t half_extent = 92;
    const uint32_t display_gain = laboratory_scope_display_gain_q8();
    const int xy_effect_page = laboratory_is_xy_fx_page(
        laboratory_pages.active_id);
    const char *title = "XY";
    const char *scale_label = "SCALE";
    char scale[8];
    char page_number[8];
    char page_count[8];
    int32_t scale_x;
    int32_t scale_value_x;
    int32_t previous_x = center_x;
    int32_t previous_y = center_y;

    laboratory_scope_snapshot();
    laboratory_scope_scale_text(scale);
    laboratory_page_strings(page_number, page_count);
    scale_x = (FM_DISPLAY_WIDTH - text_w(&FONT_XS, scale_label)
               - 4 - text_w(&FONT_XS, scale)) / 2;
    scale_value_x = scale_x + text_w(&FONT_XS, scale_label) + 4;
    if (xy_effect_page) {
        const FoundationLibraryEffect *effect =
            laboratory_fx_effect_for_slot(
                laboratory_xy_fx_page_slot(laboratory_pages.active_id));

        if (effect)
            title = effect->name;
    }
    fm_render_begin(&laboratory_render_ops);
    fm_render_text(&laboratory_render_ops, 8, 10, title,
                   FM_RENDER_TITLE);
    fm_render_text(&laboratory_render_ops, scale_x, 10, scale_label,
                   FM_RENDER_LABEL);
    fm_render_text(&laboratory_render_ops, scale_value_x, 10, scale,
                   FM_RENDER_SMALL_VALUE);
    fm_render_text(&laboratory_render_ops, 168, 10,
                   laboratory_usb_active ? "USB IN" : "MODEL",
                   FM_RENDER_SMALL_VALUE);
    fm_render_text(&laboratory_render_ops, 204, 10, page_number,
                   FM_RENDER_SMALL_VALUE);
    fm_render_text(&laboratory_render_ops, 214, 10, "/",
                   FM_RENDER_LABEL);
    fm_render_text(&laboratory_render_ops, 220, 10, page_count,
                   FM_RENDER_SMALL_VALUE);
    cv_rect(center_x - half_extent, center_y, half_extent * 2 + 1, 1,
            C_DIM);
    cv_rect(center_x, center_y - half_extent, 1, half_extent * 2 + 1,
            C_DIM);
    for (uint32_t point = 0u; point < LAB_XY_DISPLAY_POINTS; ++point) {
        uint32_t count = laboratory_xy_render_count;
        uint32_t start = (laboratory_xy_render_write +
                          LAB_XY_HISTORY_POINTS - count)
            % LAB_XY_HISTORY_POINTS;
        uint32_t sample = count > 1u
            ? (point * (count - 1u)) / (LAB_XY_DISPLAY_POINTS - 1u)
            : 0u;
        uint32_t index = (start + sample) % LAB_XY_HISTORY_POINTS;
        int32_t x = laboratory_xy_map(
            laboratory_xy_render_left[index], center_x, half_extent,
            display_gain);
        int32_t y = center_y - (laboratory_xy_map(
            laboratory_xy_render_right[index], center_y, half_extent,
            display_gain) - center_y);

        if (point && laboratory_xy_ready)
            laboratory_scope_draw_segment(
                previous_x, previous_y, x, y, LAB_XY_TRACE_COLOR);
        else if (laboratory_xy_ready)
            cv_rect(x, y, 1, 1, LAB_XY_TRACE_COLOR);
        previous_x = x;
        previous_y = y;
    }
    if (xy_effect_page)
        laboratory_draw_xy_fx_parameters();
    else
        laboratory_draw_scope_fx_status();
    fm_render_end(&laboratory_render_ops);
}

static void laboratory_draw_scope_stats(void)
{
    static const int32_t label_x[] = {8, 54, 100, 146, 202};
    static const char *const labels[] = {"P:", "R:", "M:", "PP:", "C:"};
    static const uint8_t metrics[] = {
        LAB_MEASUREMENT_PEAK,
        LAB_MEASUREMENT_RMS,
        LAB_MEASUREMENT_MEAN,
        LAB_MEASUREMENT_PEAK_TO_PEAK,
        LAB_MEASUREMENT_CLIPPED
    };
    char value[16];

    for (uint32_t index = 0u; index < LAB_MEASUREMENT_METRIC_COUNT; ++index) {
        if (laboratory_output_measurement.ready)
            laboratory_measurement_text(
                &laboratory_output_measurement.completed, metrics[index],
                value);
        else
            laboratory_int_text(0, value);
        cv_text(label_x[index], 226, &FONT_T, labels[index], C_GRAY);
        cv_text(label_x[index] + 12, 226, &FONT_T, value, C_HI);
    }
}

static void laboratory_draw_scope_fx_status(void)
{
    static const int32_t x[] = {4, 64, 124, 184};
    char control_name[LAB_SCOPE_LABEL_MAX_CHARS + 1u];
    uint32_t offset = laboratory_effect_bank_offset();

    for (uint32_t visible = 0u; visible < LAB_FX_ENCODER_COUNT; ++visible) {
        uint32_t slot = offset + visible;
        const FoundationLibraryEffect *effect =
            laboratory_fx_effect_for_slot(slot);

        if (!effect)
            continue;
        const char *state = laboratory_fx_slot_enabled[slot]
            ? "ON" : "OFF";

        laboratory_scope_short_label(
            effect->name, control_name);
        cv_text(x[visible], 214, &FONT_T, control_name, C_GRAY);
        cv_text(x[visible] + 36, 214, &FONT_T, state,
                C_HI);
    }
}

static void laboratory_draw_effect_parameter_footer(uint32_t slot)
{
    static const int32_t x[] = {4, 64, 124, 184};
    const FoundationLibraryEffect *effect =
        laboratory_fx_effect_for_slot(slot);
    char control_name[LAB_SCOPE_LABEL_MAX_CHARS + 1u];
    char value[16];

    if (!effect)
        return;
    uint32_t visible = 0u;
    for (uint32_t index = 0u; index < LAB_FX_PARAMETER_COUNT; ++index) {
        if (laboratory_fx_parameter_is_internal(effect, index))
            continue;
        if (index < effect->parameter_count) {
            laboratory_fx_parameter_text(slot, index, value);
            laboratory_scope_short_label(
                effect->parameters[index].name, control_name);
            cv_text(x[visible], 214, &FONT_T, control_name, C_GRAY);
            cv_text(x[visible] + 36, 214, &FONT_T, value, C_HI);
            ++visible;
        }
    }
}

static void laboratory_draw_scope_fx_parameters(void)
{
    laboratory_draw_effect_parameter_footer(
        laboratory_scope_fx_page_slot(laboratory_pages.active_id));
}

static void laboratory_draw_xy_fx_parameters(void)
{
    laboratory_draw_effect_parameter_footer(
        laboratory_xy_fx_page_slot(laboratory_pages.active_id));
}

static void laboratory_page_strings(char *number, char *count)
{
    laboratory_int_text((int32_t)fm_page_controller_page_number(
        &laboratory_pages, laboratory_page_descriptors, laboratory_page_count),
        number);
    laboratory_int_text((int32_t)fm_page_controller_page_count(
        &laboratory_pages, laboratory_page_descriptors, laboratory_page_count),
        count);
}

static void laboratory_draw_measure_page(const char *measured_output,
                                         const char *measured_input,
                                         const char *main_level)
{
    char page_number[8];
    char page_count[8];

    laboratory_page_strings(page_number, page_count);
    fm_render_begin(&laboratory_render_ops);
    fm_render_text(&laboratory_render_ops, 8, 10, "MEASURE",
                   FM_RENDER_TITLE);
    fm_standard_render_page_indicator(&laboratory_render_ops,
                                      page_number, page_count);
    fm_render_text(&laboratory_render_ops, 176, 10, "HOME EXIT",
                   FM_RENDER_LABEL);
    fm_render_text(&laboratory_render_ops, 8, 48, "OUTPUT", FM_RENDER_LABEL);
    fm_render_text(&laboratory_render_ops, 8, 68, measured_output,
                   FM_RENDER_VALUE);
    fm_render_text(&laboratory_render_ops, 8, 98, "INPUT", FM_RENDER_LABEL);
    fm_render_text(&laboratory_render_ops, 8, 118, measured_input,
                   FM_RENDER_VALUE);
    fm_render_text(&laboratory_render_ops, 96, 48, "METRIC", FM_RENDER_LABEL);
    fm_render_text(&laboratory_render_ops, 96, 68,
                   laboratory_measurement_name(), FM_RENDER_VALUE);
    fm_render_text(&laboratory_render_ops, 96, 98, "SOURCE", FM_RENDER_LABEL);
    fm_render_text(&laboratory_render_ops, 96, 118,
                   laboratory_usb_active ? "USB IN" : "MODEL",
                   FM_RENDER_VALUE);
    fm_render_text(&laboratory_render_ops, 176, 48, "MAIN dB",
                   FM_RENDER_LABEL);
    fm_render_text(&laboratory_render_ops, 176, 68, main_level,
                   FM_RENDER_VALUE);
    fm_render_text(&laboratory_render_ops, 8, 172, "K1 MAIN LEVEL",
                   FM_RENDER_LABEL);
    fm_render_text(&laboratory_render_ops, 126, 172, "K3 METRIC",
                   FM_RENDER_LABEL);
    fm_render_text(&laboratory_render_ops, 8, 202,
                   laboratory_running ? "GENERATOR RUNNING" : "GENERATOR STOPPED",
                   laboratory_running ? FM_RENDER_VALUE : FM_RENDER_DIM);
    fm_render_text(&laboratory_render_ops, 8, 226, "GLO: NEXT PAGE",
                   FM_RENDER_LABEL);
    fm_render_end(&laboratory_render_ops);
}

static void laboratory_draw_product_scope_page(void)
{
    char page_number[8];
    char page_count[8];
    char scale[8];
    const char *time_div = laboratory_scope_time_div_name();
    int32_t time_x;
    const char *title = "SCOPE";
    uint32_t display_gain = laboratory_scope_display_gain_q8();

    laboratory_page_strings(page_number, page_count);
    laboratory_scope_scale_text(scale);
    time_x = (FM_DISPLAY_WIDTH - text_w(&FONT_XS, time_div)) / 2;
    if (laboratory_is_scope_fx_page(laboratory_pages.active_id)) {
        uint32_t slot = laboratory_scope_fx_page_slot(
            laboratory_pages.active_id);
        const FoundationLibraryEffect *effect =
            laboratory_fx_effect_for_slot(slot);

        if (effect)
            title = effect->name;
    }
    fm_render_begin(&laboratory_render_ops);
    fm_render_text(&laboratory_render_ops, 8, 10, title,
                   FM_RENDER_TITLE);
    fm_render_text(&laboratory_render_ops, 126, 10, "SCALE",
                   FM_RENDER_LABEL);
    fm_render_text(&laboratory_render_ops, 162, 10, scale,
                   FM_RENDER_SMALL_VALUE);
    cv_text(time_x, 22, &FONT_XS, time_div, RGB(80, 220, 120));
    fm_render_text(&laboratory_render_ops, 204, 10, page_number,
                   FM_RENDER_SMALL_VALUE);
    fm_render_text(&laboratory_render_ops, 214, 10, "/",
                   FM_RENDER_LABEL);
    fm_render_text(&laboratory_render_ops, 220, 10, page_count,
                   FM_RENDER_SMALL_VALUE);
    laboratory_draw_scope(display_gain);
    if (laboratory_pages.active_id == LAB_PAGE_SCOPE_2)
        laboratory_draw_scope_fx_status();
    else if (laboratory_is_scope_fx_page(laboratory_pages.active_id))
        laboratory_draw_scope_fx_parameters();
    laboratory_draw_scope_stats();
    fm_render_end(&laboratory_render_ops);
}

static void laboratory_draw_fx_page(void)
{
    static const int32_t parameter_x[] = {8, 126, 8, 126};
    static const int32_t parameter_y[] = {74, 74, 134, 134};
    uint32_t slot = laboratory_fx_page_slot(laboratory_pages.active_id);
    const FoundationLibraryEffect *effect =
        laboratory_fx_effect_for_slot(slot);
    char page_number[8];
    char page_count[8];
    char value[16];

    if (laboratory_fx_calibration_page) {
        uint32_t calibration_count = laboratory_fx_calibration_count(effect);
        char calibration_page[8];
        char calibration_pages[8];
        char calibration_name[32];

        laboratory_int_text(laboratory_fx_calibration_page,
                            calibration_page);
        laboratory_int_text((int32_t)calibration_count,
                            calibration_pages);
        fm_render_begin(&laboratory_render_ops);
        fm_render_text(&laboratory_render_ops, 8, 10, "FX CAL",
                       FM_RENDER_TITLE);
        fm_render_text(&laboratory_render_ops, 132, 10, calibration_page,
                       FM_RENDER_SMALL_VALUE);
        fm_render_text(&laboratory_render_ops, 144, 10, "/",
                       FM_RENDER_LABEL);
        fm_render_text(&laboratory_render_ops, 152, 10, calibration_pages,
                       FM_RENDER_SMALL_VALUE);
        fm_render_text(&laboratory_render_ops, 176, 10, "HOME EXIT",
                       FM_RENDER_LABEL);
        fm_render_text(&laboratory_render_ops, 8, 42,
                       effect ? effect->name : "FX", FM_RENDER_HEADING);
        if (effect && laboratory_fx_calibration_page <= calibration_count) {
            const FoundationLibraryCalibrationParameter *parameter =
                &effect->calibration->parameters[
                    laboratory_fx_calibration_page - 1u];
            laboratory_calibration_label(parameter->name, calibration_name);
            laboratory_int_text(
                laboratory_fx_calibration_values[slot][
                    laboratory_fx_calibration_page - 1u], value);
            fm_render_text(&laboratory_render_ops, 8, 104,
                           calibration_name, FM_RENDER_LABEL);
            fm_render_text(&laboratory_render_ops, 8, 128, value,
                           FM_RENDER_VALUE);
            fm_render_text(&laboratory_render_ops, 72, 128,
                           parameter->unit, FM_RENDER_UNIT);
        }
        fm_render_text(&laboratory_render_ops, 8, 202,
                       "SEL: NEXT CALIBRATE", FM_RENDER_LABEL);
        fm_render_text(&laboratory_render_ops, 8, 222,
                       "FX: NORMAL FX PAGE", FM_RENDER_LABEL);
        fm_render_end(&laboratory_render_ops);
        return;
    }

    laboratory_page_strings(page_number, page_count);
    fm_render_begin(&laboratory_render_ops);
    fm_render_text(&laboratory_render_ops, 8, 10, "FX",
                   FM_RENDER_TITLE);
    fm_standard_render_page_indicator(&laboratory_render_ops,
                                      page_number, page_count);
    fm_render_text(&laboratory_render_ops, 176, 10, "HOME EXIT",
                   FM_RENDER_LABEL);

    if (!effect) {
        char slot_text[8];

        laboratory_int_text((int32_t)(slot + 1u), slot_text);
        fm_render_text(&laboratory_render_ops, 8, 52, "FX SLOT",
                       FM_RENDER_HEADING);
        fm_render_text(&laboratory_render_ops, 8, 86, slot_text,
                       FM_RENDER_VALUE);
        fm_render_text(&laboratory_render_ops, 48, 86, "EMPTY",
                       FM_RENDER_VALUE);
        fm_render_text(&laboratory_render_ops, 8, 126,
                       "RESERVED FOR LIBRARY EFFECT", FM_RENDER_LABEL);
        fm_render_text(&laboratory_render_ops, 8, 202,
                       "SELECT: INACTIVE SLOT", FM_RENDER_LABEL);
        fm_render_end(&laboratory_render_ops);
        return;
    }

    fm_render_text(&laboratory_render_ops, 8, 42,
                   effect->name, FM_RENDER_HEADING);
    fm_render_text(&laboratory_render_ops, 8, 62, "SELECT",
                   FM_RENDER_LABEL);
    fm_render_text(&laboratory_render_ops, 62, 62,
                   laboratory_fx_slot_enabled[slot] ? "ON" : "OFF",
                   laboratory_fx_slot_enabled[slot]
                       ? FM_RENDER_VALUE : FM_RENDER_DIM);
    fm_render_text(&laboratory_render_ops, 126, 62,
                   laboratory_fx_slot_enabled[slot] ? "ACTIVE" : "BYPASS",
                   FM_RENDER_SMALL_VALUE);

    uint32_t visible = 0u;
    for (uint32_t index = 0u; index < effect->parameter_count; ++index) {
        if (laboratory_fx_parameter_is_internal(effect, index))
            continue;
        laboratory_fx_parameter_text(slot, index, value);
        fm_render_text(&laboratory_render_ops, parameter_x[visible],
                       parameter_y[visible],
                       effect->parameters[index].name,
                       FM_RENDER_LABEL);
        fm_render_text(&laboratory_render_ops, parameter_x[visible],
                       parameter_y[visible] + 20, value, FM_RENDER_VALUE);
        fm_render_text(&laboratory_render_ops,
                       parameter_x[visible] + 58, parameter_y[visible] + 20,
                       effect->parameters[index].unit,
                       FM_RENDER_UNIT);
        ++visible;
    }
    fm_render_text(&laboratory_render_ops, 8, 202,
                   "TURN SELECT: ON / OFF", FM_RENDER_LABEL);
    fm_render_text(&laboratory_render_ops, 8, 222,
                   laboratory_fx_visible_count(effect) == 3u
                       ? "K1-K3 EDIT PARAMETERS" : "K1-K4 EDIT PARAMETERS",
                   FM_RENDER_LABEL);
    fm_render_end(&laboratory_render_ops);
}

static void laboratory_draw_developer_page(void)
{
    char value[16];
    uint32_t channel = laboratory_active_channel;

    cv_begin(FM_DISPLAY_WIDTH, FM_DISPLAY_HEIGHT, C_BLACK);
    cv_rect(9, 8, 222, 224, C_DIM);
    cv_rect(11, 10, 218, 220, C_BLACK);
    cv_text(18, 20, &FONT_B, "LABORATORY DEV", C_HI);
    cv_text(154, 20, &FONT_XS, PRODUCT_BUILD_LABEL, C_GRAY);
    cv_text(18, 38, &FONT_XS, "ID", C_GRAY);
    cv_text(38, 38, &FONT_XS, PRODUCT_PACKAGE_ID, C_HI);
    if (laboratory_developer_page == 0u)
        cv_text(18, 56, &FONT_XS, "PAGE 1/3  SEL NEXT", C_GRAY);
    else if (laboratory_developer_page == 1u)
        cv_text(18, 56, &FONT_XS, "PAGE 2/3  SEL NEXT", C_GRAY);
    else
        cv_text(18, 56, &FONT_XS, "PAGE 3/3  SEL NEXT", C_GRAY);

    if (!laboratory_developer_page) {
        cv_text(18, 84, &FONT_XS, "RUN", C_GRAY);
        cv_text(62, 84, &FONT_B,
                laboratory_running ? "ON" : "OFF",
                laboratory_running ? C_HI : C_DIM);
        cv_text(112, 84, &FONT_XS, "USB", C_GRAY);
        cv_text(150, 84, &FONT_B,
                laboratory_usb_active ? "IN" : "IDLE",
                laboratory_usb_active ? C_HI : C_DIM);
        cv_text(18, 112, &FONT_XS, "WAVE", C_GRAY);
        cv_text(62, 112, &FONT_B,
                laboratory_waveform_name(laboratory_waveform[channel]), C_HI);
        cv_text(18, 140, &FONT_XS, "FREQ", C_GRAY);
        laboratory_frequency_text(
            laboratory_effective_frequency_centihz[channel], value);
        cv_text(62, 140, &FONT_B, value, C_HI);
        cv_text(18, 168, &FONT_XS, "DUTY", C_GRAY);
        laboratory_int_text(laboratory_duty_cycle[channel], value);
        cv_text(62, 168, &FONT_B, value, C_HI);
        cv_text(18, 196, &FONT_XS, "METRIC", C_GRAY);
        cv_text(62, 196, &FONT_B,
                laboratory_measurement_name(), C_HI);
    } else if (laboratory_developer_page == 1u) {
        cv_text(18, 84, &FONT_XS, "SAMPLE RATE", C_GRAY);
        cv_text(112, 84, &FONT_B, "44100", C_HI);
        cv_text(168, 84, &FONT_XS, "HZ", C_GRAY);
        cv_text(18, 112, &FONT_XS, "SCOPE", C_GRAY);
        cv_text(112, 112, &FONT_B,
                laboratory_scope_ready ? "READY" : "IDLE",
                laboratory_scope_ready ? C_HI : C_DIM);
        cv_text(18, 140, &FONT_XS, "OUT PEAK", C_GRAY);
        laboratory_int_text((int32_t)laboratory_output_peak, value);
        cv_text(112, 140, &FONT_B, value, C_HI);
        cv_text(18, 168, &FONT_XS, "IN PEAK", C_GRAY);
        laboratory_int_text((int32_t)laboratory_input_peak, value);
        cv_text(112, 168, &FONT_B, value, C_HI);
        cv_text(18, 196, &FONT_XS, "USB FRAMES", C_GRAY);
        laboratory_int_text((int32_t)laboratory_usb_play_frames, value);
        cv_text(112, 196, &FONT_B, value, C_HI);
    } else {
        cv_text(18, 84, &FONT_XS, "RAW KEYS", C_GRAY);
        laboratory_int_text((int32_t)laboratory_raw_key_mask, value);
        cv_text(112, 84, &FONT_B, value, C_HI);
        cv_text(18, 112, &FONT_XS, "ALL KEYS", C_GRAY);
        laboratory_int_text((int32_t)laboratory_all_key_mask, value);
        cv_text(112, 112, &FONT_B, value, C_HI);
        cv_text(18, 140, &FONT_XS, "KEY 0", C_GRAY);
        cv_text(112, 140, &FONT_B,
                (laboratory_all_key_mask & (1u << LAB_EFFECT_BANK_SHIFT_KEY))
                    ? "DOWN" : "UP",
                (laboratory_all_key_mask & (1u << LAB_EFFECT_BANK_SHIFT_KEY))
                    ? C_HI : C_DIM);
        cv_text(18, 168, &FONT_XS, "BANK", C_GRAY);
        cv_text(112, 168, &FONT_B,
                laboratory_effect_bank_shift ? "5-8" : "1-4",
                laboratory_effect_bank_shift ? C_HI : C_DIM);
        cv_text(18, 196, &FONT_XS, "BIT 0", C_GRAY);
        cv_text(112, 196, &FONT_B, "F4 (53)", C_HI);
    }
    cv_blit(0, 0);
}

static void laboratory_draw_home_page(void)
{
    fm_render_begin(&laboratory_render_ops);
    fm_render_text(&laboratory_render_ops, 8, 10, "LABORATORY",
                   FM_RENDER_TITLE);
    fm_render_text(&laboratory_render_ops, 176, 10, "HOME",
                   FM_RENDER_LABEL);
    fm_render_text(&laboratory_render_ops, 8, 42, "SEL",
                   FM_RENDER_LABEL);
    fm_render_text(&laboratory_render_ops, 8, 62, "FUNCTION GEN",
                   FM_RENDER_VALUE);
    fm_render_text(&laboratory_render_ops, 8, 94, "ENV",
                   FM_RENDER_LABEL);
    fm_render_text(&laboratory_render_ops, 8, 114, "OSCILLOSCOPE",
                   FM_RENDER_VALUE);
    fm_render_text(&laboratory_render_ops, 126, 42, "FX CHAIN",
                   FM_RENDER_LABEL);
    fm_render_text(&laboratory_render_ops, 126, 62,
                   laboratory_fx_slot_enabled[0]
                       ? "K1 TREM ON" : "K1 TREM OFF",
                   laboratory_fx_slot_enabled[0]
                       ? FM_RENDER_VALUE : FM_RENDER_DIM);
    fm_render_text(&laboratory_render_ops, 126, 82,
                   laboratory_fx_slot_enabled[1]
                       ? "K2 BIT ON" : "K2 BIT OFF",
                   laboratory_fx_slot_enabled[1]
                       ? FM_RENDER_VALUE : FM_RENDER_DIM);
    fm_render_text(&laboratory_render_ops, 126, 102,
                   laboratory_fx_slot_enabled[2]
                       ? "K3 OD ON" : "K3 OD OFF",
                   laboratory_fx_slot_enabled[2]
                       ? FM_RENDER_VALUE : FM_RENDER_DIM);
    fm_render_text(&laboratory_render_ops, 126, 122,
                   laboratory_fx_slot_enabled[3]
                       ? "K4 WASP ON" : "K4 WASP OFF",
                   laboratory_fx_slot_enabled[3]
                       ? FM_RENDER_VALUE : FM_RENDER_DIM);
    fm_render_text(&laboratory_render_ops, 8, 140, "A=L B=R",
                   FM_RENDER_LABEL);
    fm_render_text(&laboratory_render_ops, 126, 140,
                   laboratory_running ? "RUNNING" : "STOPPED",
                   laboratory_running ? FM_RENDER_VALUE : FM_RENDER_DIM);
    fm_render_text(&laboratory_render_ops, 126, 156,
                   laboratory_active_channel ? "ACTIVE B" : "ACTIVE A",
                   FM_RENDER_VALUE);
    laboratory_draw_scope(laboratory_scope_display_gain_q8());
    fm_render_text(&laboratory_render_ops, 8, 226,
                   "SEL GEN / ENV SCOPE", FM_RENDER_LABEL);
    fm_render_end(&laboratory_render_ops);
}

static void laboratory_draw_product_generator_page(void)
{
    static const uint8_t frequency_x[LAB_FREQUENCY_DIGIT_COUNT] = {
        71u, 88u, 111u, 128u, 145u, 169u, 188u
    };
    char frequency[16];
    char voltage[8];
    char duty[8];
    char glyph[2] = {0, 0};
    uint32_t channel = laboratory_active_channel;
    uint8_t waveform = laboratory_waveform[channel];
    int channel_color = channel ? LAB_SCOPE_RIGHT_COLOR : LAB_SCOPE_LEFT_COLOR;

    laboratory_frequency_text(
        laboratory_effective_frequency_centihz[channel], frequency);
    laboratory_voltage_text(laboratory_amplitude_q12[channel], voltage);
    laboratory_duty_display_text(laboratory_duty_cycle[channel], duty);
    fm_render_begin(&laboratory_render_ops);
    cv_text(30, 21, &FONT_B, channel ? "B" : "A", C_BLACK);
    if (waveform == LAB_SINE)
        cv_text(112, 21, &FONT_S, "SINE", channel_color);
    else if (waveform == LAB_TRIANGLE)
        cv_text(114, 21, &FONT_S, "TRI", channel_color);
    else
        cv_text(114, 21, &FONT_S, "SQR", channel_color);
    cv_text(laboratory_running ? 202 : 199, 21, &FONT_S,
            laboratory_running ? "ON" : "OFF", C_BLACK);

    for (uint32_t index = 0u; index < LAB_FREQUENCY_DIGIT_COUNT; ++index) {
        glyph[0] = frequency[
            (uint8_t[]){0u, 1u, 3u, 4u, 5u, 7u, 8u}[index]];
        cv_text(frequency_x[index], 56, &FONT_L, glyph,
                index == laboratory_frequency_digit[channel]
                    ? channel_color : C_WHITE);
    }
    cv_text(70, 99, &FONT_B, voltage, C_WHITE);
    cv_text(72, 147, &FONT_B, duty, C_WHITE);
    laboratory_draw_generator_preview(channel);
    fm_render_end(&laboratory_render_ops);
}

static void laboratory_draw_ui(void)
{
    char measured_output[16];
    char measured_input[16];
    char main_level[16];
    uint32_t signature = 2166136261u;

    if (laboratory_is_fx_page(laboratory_pages.active_id))
        laboratory_fx_selected = (uint8_t)laboratory_fx_page_slot(
            laboratory_pages.active_id);
    else if (laboratory_is_scope_fx_page(laboratory_pages.active_id))
        laboratory_fx_selected = (uint8_t)laboratory_scope_fx_page_slot(
            laboratory_pages.active_id);
    else if (laboratory_is_xy_fx_page(laboratory_pages.active_id))
        laboratory_fx_selected = (uint8_t)laboratory_xy_fx_page_slot(
            laboratory_pages.active_id);
    else
        laboratory_fx_selected = 0u;
    laboratory_update_scope_display_gain();

    for (uint32_t channel = 0u; channel < 2u; ++channel) {
        signature = fm_display_signature_mix(
            signature, laboratory_waveform[channel]);
        signature = fm_display_signature_mix(
            signature, laboratory_duty_cycle[channel]);
        signature = fm_display_signature_mix(
            signature, laboratory_effective_frequency_centihz[channel]);
        signature = fm_display_signature_mix(
            signature, laboratory_frequency_digit[channel]);
        signature = fm_display_signature_mix(
            signature, laboratory_amplitude_q12[channel]);
        for (uint32_t index = 0u; index < LAB_WAVEFORM_COUNT; ++index)
            signature = fm_display_signature_mix(
                signature, laboratory_frequency_centihz[channel][index]);
    }
    signature = fm_display_signature_mix(
        signature, laboratory_measurement_metric);
    signature = fm_display_signature_mix(
        signature, (uint32_t)(laboratory_main_output.db - LAB_MAIN_DB_MIN));
    signature = fm_display_signature_mix(
        signature, laboratory_running);
    signature = fm_display_signature_mix(
        signature, laboratory_usb_active);
    signature = fm_display_signature_mix(
        signature, laboratory_scope_write);
    signature = fm_display_signature_mix(
        signature, laboratory_xy_write);
    signature = fm_display_signature_mix(
        signature, laboratory_scope_ready);
    signature = fm_display_signature_mix(
        signature, laboratory_xy_ready);
    signature = fm_display_signature_mix(
        signature, laboratory_scope_display_gain_q8());
    signature = fm_display_signature_mix(
        signature, laboratory_scope_scale_q8);
    signature = fm_display_signature_mix(
        signature, laboratory_output_measurement.ready);
    signature = fm_display_signature_mix(
        signature, laboratory_input_measurement.ready);
    signature = fm_display_signature_mix(
        signature, laboratory_pages.active_id);
    signature = fm_display_signature_mix(
        signature, laboratory_active_channel);
    for (uint32_t channel = 0u; channel < 2u; ++channel) {
        signature = fm_display_signature_mix(
            signature, (uint32_t)(laboratory_scope_x_offset[channel] +
                                 LAB_SCOPE_X_OFFSET_LIMIT));
        signature = fm_display_signature_mix(
            signature, (uint32_t)(laboratory_scope_y_offset[channel] +
                                 LAB_SCOPE_Y_OFFSET_LIMIT));
        signature = fm_display_signature_mix(
            signature, laboratory_scope_x_zoom_q8[channel]);
        signature = fm_display_signature_mix(
            signature, laboratory_scope_y_zoom_q8[channel]);
    }
    signature = fm_display_signature_mix(
        signature, laboratory_credits_page);
    signature = fm_display_signature_mix(
        signature, laboratory_developer_ui);
    signature = fm_display_signature_mix(
        signature, laboratory_developer_page);
    signature = fm_display_signature_mix(
        signature, laboratory_raw_key_mask);
    signature = fm_display_signature_mix(
        signature, laboratory_all_key_mask);
    signature = fm_display_signature_mix(
        signature, laboratory_easter_active);
    signature = fm_display_signature_mix(
        signature, laboratory_easter_frame);
    signature = fm_display_signature_mix(
        signature, laboratory_easter_phase);
    for (uint32_t slot = 0u; slot < LAB_FX_SLOT_COUNT; ++slot)
        signature = fm_display_signature_mix(
            signature, laboratory_fx_slot_enabled[slot]);
    signature = fm_display_signature_mix(
        signature, laboratory_fx_selected);
    signature = fm_display_signature_mix(
        signature, laboratory_fx_calibration_page);
    for (uint32_t slot = 0u; slot < LAB_FX_SLOT_COUNT; ++slot)
        for (uint32_t index = 0u; index < LAB_FX_PARAMETER_COUNT; ++index)
            signature = fm_display_signature_mix(
                signature, laboratory_fx_values[slot][index]);
    for (uint32_t slot = 0u; slot < LAB_FX_SLOT_COUNT; ++slot)
        for (uint32_t index = 0u;
             index < FOUNDATION_LIBRARY_MAX_CALIBRATION_PARAMETERS; ++index)
            signature = fm_display_signature_mix(
                signature, (uint32_t)laboratory_fx_calibration_values[
                    slot][index]);
    if (!fm_display_should_redraw(&laboratory_display, signature))
        return;

    if (laboratory_easter_active) {
        laboratory_draw_easter();
        return;
    }

    laboratory_int_text(
        laboratory_output_measurement.ready
            ? laboratory_stereo_measurement_value(
                &laboratory_output_measurement.completed) : 0,
        measured_output);
    laboratory_int_text(
        laboratory_input_measurement.ready
            ? laboratory_stereo_measurement_value(
                &laboratory_input_measurement.completed) : 0,
        measured_input);
    laboratory_int_text(laboratory_main_output.db, main_level);

    if (laboratory_credits_page) {
        FmCreditsRenderModel model = {
            .credits = &laboratory_credits,
            .authored_by = "HAZE ANDERSON & OPENAI CODEX",
            .decoration = laboratory_draw_credits_decoration
        };
        fm_standard_render_credits(&laboratory_render_ops, &model);
        return;
    }

    if (laboratory_developer_ui) {
        laboratory_draw_developer_page();
        return;
    }

    if (laboratory_pages.active_id == LAB_PAGE_MEASURE) {
        laboratory_draw_measure_page(
            measured_output, measured_input, main_level);
        return;
    }
    if (laboratory_is_fx_page(laboratory_pages.active_id)) {
        laboratory_draw_fx_page();
        return;
    }

    if (laboratory_is_scope_page(laboratory_pages.active_id)) {
        laboratory_draw_product_scope_page();
        return;
    }
    if (laboratory_is_xy_page(laboratory_pages.active_id)) {
        laboratory_draw_xy_page();
        return;
    }

    if (laboratory_pages.active_id == LAB_PAGE_GEN) {
        laboratory_draw_product_generator_page();
        return;
    }

    laboratory_draw_home_page();
}

static void laboratory_update_fx_controls(uint32_t slot)
{
    const FoundationLibraryEffect *effect =
        laboratory_fx_effect_for_slot(slot);

    if (!effect)
        return;
    int32_t select_delta = fm_encoder_accelerated_delta(
        &laboratory_encoder_acceleration[EN_SELECT], plat_enc(EN_SELECT));

    if (select_delta) {
        laboratory_fx_slot_enabled[slot] = select_delta > 0;
        if (!laboratory_fx_slot_enabled[slot])
            laboratory_fx_reset_slot(slot);
    }
    for (uint32_t visible = 0u; visible < LAB_FX_ENCODER_COUNT; ++visible) {
        int32_t delta = fm_encoder_accelerated_delta(
            &laboratory_encoder_acceleration[EN_K1 + visible],
            plat_enc(EN_K1 + visible));
        uint32_t index = laboratory_fx_parameter_for_visible(effect, visible);
        int32_t next;
        const FoundationLibraryParameter *parameter;

        if (index >= effect->parameter_count || !delta)
            continue;
        parameter = &effect->parameters[index];
        next = (int32_t)laboratory_fx_values[slot][index] + delta;
        if (next < parameter->minimum)
            next = parameter->minimum;
        if (next > parameter->maximum)
            next = parameter->maximum;
        laboratory_fx_values[slot][index] = (uint8_t)next;
    }
}

static void laboratory_update_fx_calibration_controls(uint32_t slot)
{
    const FoundationLibraryEffect *effect =
        laboratory_fx_effect_for_slot(slot);
    uint32_t count = laboratory_fx_calibration_count(effect);

    if (!effect || !count || laboratory_fx_calibration_page == 0u
        || laboratory_fx_calibration_page > count)
        return;
    for (uint32_t role = EN_K1; role <= EN_K4; ++role) {
        int32_t delta = fm_encoder_accelerated_delta(
            &laboratory_encoder_acceleration[role], plat_enc((int)role));
        if (delta) {
            uint32_t index = laboratory_fx_calibration_page - 1u;
            const FoundationLibraryCalibrationParameter *parameter =
                &effect->calibration->parameters[index];
            int32_t next = laboratory_fx_calibration_values[slot][index]
                + delta;
            if (next < parameter->minimum)
                next = parameter->minimum;
            if (next > parameter->maximum)
                next = parameter->maximum;
            laboratory_fx_calibration_values[slot][index] = next;
            laboratory_fx_sync_slot(slot);
        }
    }
}

static void laboratory_adjust_scope_scale(int32_t delta)
{
    int32_t next;

    if (!delta || (!laboratory_is_scope_page(laboratory_pages.active_id)
                   && !laboratory_is_xy_page(laboratory_pages.active_id)))
        return;
    next = (int32_t)laboratory_scope_scale_q8 + delta * 16;
    if (next < (int32_t)LAB_SCOPE_SCALE_MIN_Q8)
        next = LAB_SCOPE_SCALE_MIN_Q8;
    if (next > (int32_t)LAB_SCOPE_SCALE_MAX_Q8)
        next = LAB_SCOPE_SCALE_MAX_Q8;
    laboratory_scope_scale_q8 = (uint16_t)next;
}

static void laboratory_update_scope_keys(uint32_t keys)
{
    uint32_t pressed = keys & ~laboratory_touch_keys_previous;
    int32_t next;

    laboratory_touch_keys_previous = keys;
    laboratory_effect_bank_shift = laboratory_effect_bank_available()
        && laboratory_is_effect_status_page(laboratory_pages.active_id)
        && (keys & (1u << LAB_EFFECT_BANK_SHIFT_KEY));
    if (laboratory_easter_active)
        return;
    if (!laboratory_is_scope_page(laboratory_pages.active_id)
        && !laboratory_is_xy_page(laboratory_pages.active_id))
        return;
    if (pressed & (1u << LAB_SCOPE_SCALE_DOWN_KEY))
        laboratory_adjust_scope_scale(-1);
    if (pressed & (1u << LAB_SCOPE_SCALE_UP_KEY))
        laboratory_adjust_scope_scale(1);
    if (laboratory_is_xy_page(laboratory_pages.active_id))
        return;
    if (pressed & (1u << LAB_SCOPE_TIME_DOWN_KEY)) {
        next = (int32_t)laboratory_scope_time_div - 1;
        if (next < 0)
            next = 0;
        if ((uint8_t)next != laboratory_scope_time_div) {
            laboratory_scope_time_div = (uint8_t)next;
            laboratory_scope_reset_capture();
        }
    }
    if (pressed & (1u << LAB_SCOPE_TIME_UP_KEY)) {
        next = (int32_t)laboratory_scope_time_div + 1;
        if (next >= (int32_t)LAB_SCOPE_TIME_DIV_COUNT)
            next = LAB_SCOPE_TIME_DIV_COUNT - 1;
        if ((uint8_t)next != laboratory_scope_time_div) {
            laboratory_scope_time_div = (uint8_t)next;
            laboratory_scope_reset_capture();
        }
    }
}

static void laboratory_update_encoders(void)
{
    if (laboratory_easter_active)
        return;

    if (laboratory_developer_ui) {
        for (uint32_t role = 0u; role < NE; ++role)
            (void)fm_encoder_accelerated_delta(
                &laboratory_encoder_acceleration[role],
                plat_enc((int)role));
        return;
    }

    if (laboratory_credits_page)
        return;

    uint32_t channel = laboratory_active_channel;
    int32_t preset_delta = fm_encoder_accelerated_delta(
        &laboratory_encoder_acceleration[EN_PRESET], plat_enc(EN_PRESET));

    if (preset_delta) {
        int32_t next = ((int32_t)laboratory_waveform[channel] + preset_delta) %
            (int32_t)LAB_WAVEFORM_COUNT;
        if (next < 0)
            next += (int32_t)LAB_WAVEFORM_COUNT;
        if (!laboratory_frequency_initialized[channel][next]) {
            uint32_t seed = laboratory_effective_frequency_centihz[channel];
            uint32_t maximum = laboratory_frequency_max_centihz(
                (uint8_t)next);
            if (seed > maximum)
                seed = maximum;
            laboratory_frequency_centihz[channel][next] = seed;
            laboratory_frequency_initialized[channel][next] = 1u;
        }
        laboratory_waveform[channel] = (uint8_t)next;
        laboratory_update_frequency((uint8_t)channel);
    }

    int32_t algorithm_delta = fm_encoder_accelerated_delta(
        &laboratory_encoder_acceleration[EN_ALGO], plat_enc(EN_ALGO));

    if (algorithm_delta) {
        int32_t next = (int32_t)laboratory_duty_cycle[channel] +
            algorithm_delta;
        if (next < 1)
            next = 1;
        if (next > 127)
            next = 127;
        laboratory_duty_cycle[channel] = (uint8_t)next;
        laboratory_update_duty_shape((uint8_t)channel);
    }

    if (laboratory_pages.active_id != FM_PAGE_NONE) {
        if (laboratory_is_fx_page(laboratory_pages.active_id)) {
            uint32_t slot = laboratory_fx_page_slot(
                laboratory_pages.active_id);
            if (laboratory_fx_calibration_page)
                laboratory_update_fx_calibration_controls(slot);
            else
                laboratory_update_fx_controls(slot);
            return;
        }
        if (laboratory_is_xy_fx_page(laboratory_pages.active_id)) {
            laboratory_update_fx_controls(
                laboratory_xy_fx_page_slot(laboratory_pages.active_id));
            return;
        }
        if (laboratory_pages.active_id == LAB_PAGE_XY) {
            uint32_t offset = laboratory_effect_bank_offset();
            for (uint32_t visible = 0u;
                 visible < LAB_FX_ENCODER_COUNT; ++visible) {
                uint32_t slot = offset + visible;
                int32_t delta = fm_encoder_accelerated_delta(
                    &laboratory_encoder_acceleration[EN_K1 + visible],
                    plat_enc(EN_K1 + visible));

                if (!delta || !laboratory_fx_effect_for_slot(slot))
                    continue;
                laboratory_fx_slot_enabled[slot] = delta > 0;
                if (!laboratory_fx_slot_enabled[slot])
                    laboratory_fx_reset_slot(slot);
            }
            return;
        }
        if (laboratory_is_scope_page(laboratory_pages.active_id)) {
            if (laboratory_is_scope_fx_page(laboratory_pages.active_id)) {
                laboratory_update_fx_controls(
                    laboratory_scope_fx_page_slot(
                        laboratory_pages.active_id));
                return;
            }
            if (laboratory_pages.active_id == LAB_PAGE_SCOPE_2) {
                uint32_t offset = laboratory_effect_bank_offset();
                for (uint32_t visible = 0u;
                     visible < LAB_FX_ENCODER_COUNT; ++visible) {
                    uint32_t slot = offset + visible;
                    int32_t delta = fm_encoder_accelerated_delta(
                        &laboratory_encoder_acceleration[EN_K1 + visible],
                        plat_enc(EN_K1 + visible));

                    if (!delta || !laboratory_fx_effect_for_slot(slot))
                        continue;
                    laboratory_fx_slot_enabled[slot] = delta > 0;
                    if (!laboratory_fx_slot_enabled[slot])
                        laboratory_fx_reset_slot(slot);
                }
                return;
            }
            uint32_t channel = laboratory_active_channel;
            int32_t x_delta = fm_encoder_accelerated_delta(
                &laboratory_encoder_acceleration[EN_K1], plat_enc(EN_K1));
            int32_t y_delta = fm_encoder_accelerated_delta(
                &laboratory_encoder_acceleration[EN_K2], plat_enc(EN_K2));
            int32_t x_zoom_delta = fm_encoder_accelerated_delta(
                &laboratory_encoder_acceleration[EN_K3], plat_enc(EN_K3));
            int32_t y_zoom_delta = fm_encoder_accelerated_delta(
                &laboratory_encoder_acceleration[EN_K4], plat_enc(EN_K4));

            if (x_delta) {
                int32_t next = laboratory_scope_x_offset[channel] + x_delta;
                if (next < -LAB_SCOPE_X_OFFSET_LIMIT)
                    next = -LAB_SCOPE_X_OFFSET_LIMIT;
                if (next > LAB_SCOPE_X_OFFSET_LIMIT)
                    next = LAB_SCOPE_X_OFFSET_LIMIT;
                laboratory_scope_x_offset[channel] = (int16_t)next;
            }
            if (y_delta) {
                int32_t next = laboratory_scope_y_offset[channel] + y_delta;
                if (next < -LAB_SCOPE_Y_OFFSET_LIMIT)
                    next = -LAB_SCOPE_Y_OFFSET_LIMIT;
                if (next > LAB_SCOPE_Y_OFFSET_LIMIT)
                    next = LAB_SCOPE_Y_OFFSET_LIMIT;
                laboratory_scope_y_offset[channel] = (int16_t)next;
            }
            if (x_zoom_delta) {
                int32_t next = laboratory_scope_x_zoom_q8[channel]
                    + x_zoom_delta * 16;
                if (next < (int32_t)LAB_SCOPE_ZOOM_MIN_Q8)
                    next = LAB_SCOPE_ZOOM_MIN_Q8;
                if (next > (int32_t)LAB_SCOPE_ZOOM_MAX_Q8)
                    next = LAB_SCOPE_ZOOM_MAX_Q8;
                laboratory_scope_x_zoom_q8[channel] = (uint16_t)next;
            }
            if (y_zoom_delta) {
                int32_t next = laboratory_scope_y_zoom_q8[channel]
                    + y_zoom_delta * 16;
                if (next < (int32_t)LAB_SCOPE_ZOOM_MIN_Q8)
                    next = LAB_SCOPE_ZOOM_MIN_Q8;
                if (next > (int32_t)LAB_SCOPE_ZOOM_MAX_Q8)
                    next = LAB_SCOPE_ZOOM_MAX_Q8;
                laboratory_scope_y_zoom_q8[channel] = (uint16_t)next;
            }
            return;
        }
        if (laboratory_pages.active_id == LAB_PAGE_MEASURE) {
            int32_t main_delta = fm_encoder_accelerated_delta(
                &laboratory_encoder_acceleration[EN_K1], plat_enc(EN_K1));
            int32_t metric_delta = fm_encoder_accelerated_delta(
                &laboratory_encoder_acceleration[EN_K3], plat_enc(EN_K3));

            if (main_delta) {
                int32_t next = (int32_t)laboratory_main_output.db + main_delta;

                if (next < LAB_MAIN_DB_MIN)
                    next = LAB_MAIN_DB_MIN;
                if (next > LAB_MAIN_DB_MAX)
                    next = LAB_MAIN_DB_MAX;
                fm_main_output_set_db(&laboratory_main_output, next);
            }
            if (metric_delta) {
                int32_t next = (int32_t)laboratory_measurement_metric
                    + metric_delta;
                next %= (int32_t)LAB_MEASUREMENT_METRIC_COUNT;
                if (next < 0)
                    next += (int32_t)LAB_MEASUREMENT_METRIC_COUNT;
                laboratory_measurement_metric = (uint8_t)next;
            }
            return;
        }
        if (laboratory_pages.active_id != LAB_PAGE_GEN)
            return;
    } else {
        for (uint32_t slot = 0u;
             slot < LAB_FX_ENCODER_COUNT && slot < LAB_FX_SLOT_COUNT;
             ++slot) {
            int32_t delta = fm_encoder_accelerated_delta(
                &laboratory_encoder_acceleration[EN_K1 + slot],
                plat_enc(EN_K1 + slot));

            if (delta) {
                if (!laboratory_fx_effects[slot])
                    continue;
                laboratory_fx_slot_enabled[slot] = delta > 0;
                if (!laboratory_fx_slot_enabled[slot])
                    laboratory_fx_reset_slot(slot);
            }
        }
        return;
    }

    int32_t amplitude_delta = fm_encoder_accelerated_delta(
        &laboratory_encoder_acceleration[EN_K3], plat_enc(EN_K3));
    int32_t digit_delta = fm_encoder_accelerated_delta(
        &laboratory_encoder_acceleration[EN_K1], plat_enc(EN_K1));
    int32_t value_delta = fm_encoder_accelerated_delta(
        &laboratory_encoder_acceleration[EN_K2], plat_enc(EN_K2));

    if (amplitude_delta) {
        int32_t next = (int32_t)laboratory_amplitude_q12[channel]
            + amplitude_delta * 128;

        if (next < (int32_t)LAB_AMPLITUDE_Q12_MIN)
            next = LAB_AMPLITUDE_Q12_MIN;
        if (next > (int32_t)LAB_AMPLITUDE_Q12_MAX)
            next = LAB_AMPLITUDE_Q12_MAX;
        laboratory_amplitude_q12[channel] = (uint16_t)next;
    }

    if (digit_delta) {
        int32_t next = (int32_t)laboratory_frequency_digit[channel] +
            digit_delta;
        next %= LAB_FREQUENCY_DIGIT_COUNT;
        if (next < 0)
            next += LAB_FREQUENCY_DIGIT_COUNT;
        laboratory_frequency_digit[channel] = (uint8_t)next;
    }
    if (value_delta) {
        static const uint32_t place[] = {
            1000000u, 100000u, 10000u, 1000u, 100u, 10u, 1u
        };
        int32_t next = (int32_t)laboratory_frequency_centihz[channel][
            laboratory_waveform[channel]] +
            value_delta * (int32_t)place[laboratory_frequency_digit[channel]];
        const int32_t minimum =
            LAB_FREQUENCY_MIN_HZ * LAB_CENTIHZ_PER_HZ;
        const int32_t maximum = (int32_t)
            laboratory_frequency_max_centihz(laboratory_waveform[channel]);

        if (next < minimum)
            next = minimum;
        if (next > maximum)
            next = maximum;
        laboratory_frequency_centihz[channel][laboratory_waveform[channel]] =
            (uint32_t)next;
        laboratory_update_frequency((uint8_t)channel);
    }
}

void app_frame(void)
{
    uint32_t buttons;
    FmGestureEvents events;

    if (!laboratory_boot_sampled) {
        laboratory_developer_ui = (plat_buttons() & (1u << B_EDIT))
            ? 1u : 0u;
        laboratory_boot_sampled = 1u;
    }
    fm_touch_poll();
    laboratory_update_scope_keys(laboratory_effect_bank_key_state());
    laboratory_update_encoders();
    buttons = plat_buttons();
    events = fm_gesture_update(&laboratory_gestures, buttons,
                               LAB_PLAY_HOLD_FRAMES);
    if (laboratory_easter_active) {
        if (events.short_press & (1u << B_HOME))
            laboratory_easter_stop();
        else
            laboratory_easter_tick(plat_ms());
    } else if (laboratory_developer_ui) {
        if (events.pressed & (1u << B_SEL))
            laboratory_developer_page =
                (laboratory_developer_page + 1u) % 3u;
        if (events.pressed & (1u << B_PLAY))
            laboratory_running = laboratory_running ? 0u : 1u;
    } else if (laboratory_credits_page) {
        if (events.short_press & (1u << B_HOME))
            laboratory_credits_page = 0u;
    } else {
        if (events.pressed & (1u << B_OCTDN))
            laboratory_active_channel = 0u;
        if (events.pressed & (1u << B_OCTUP))
            laboratory_active_channel = 1u;
        if (events.pressed & (1u << B_PLAY))
            laboratory_running = laboratory_running ? 0u : 1u;
        if (events.long_press & (1u << B_LFO)) {
            laboratory_easter_start();
        } else if (events.long_press & (1u << B_EDIT)) {
            laboratory_credits_page = 1u;
        } else if (laboratory_pages.active_id != FM_PAGE_NONE) {
            if (events.short_press & (1u << B_HOME)) {
                if (laboratory_is_primary_page(
                        laboratory_pages.active_id)) {
                    laboratory_toggle_primary_page();
                } else {
                    laboratory_fx_calibration_page = 0u;
                    fm_page_controller_exit(&laboratory_pages);
                    laboratory_return_to_primary_page();
                }
            } else if (laboratory_is_fx_page(laboratory_pages.active_id)
                       && (events.short_press & (1u << B_SEL))) {
                const FoundationLibraryEffect *effect =
                    laboratory_fx_effect_for_slot(
                        laboratory_fx_page_slot(laboratory_pages.active_id));
                uint32_t count = laboratory_fx_calibration_count(effect);

                if (count) {
                    if (laboratory_fx_calibration_page >= count)
                        laboratory_fx_calibration_page = 1u;
                    else
                        ++laboratory_fx_calibration_page;
                }
            } else if (laboratory_is_fx_page(laboratory_pages.active_id)
                       && laboratory_fx_calibration_page != 0u
                       && (events.pressed & (1u << B_FX))) {
                laboratory_fx_calibration_page = 0u;
            } else {
                uint8_t entry_button = fm_page_controller_pressed_entry(
                    laboratory_page_descriptors, laboratory_page_count,
                    events.pressed);
                if (entry_button < 32u
                    && entry_button != B_HOME
                    && !(entry_button == B_SEL
                         && !laboratory_is_primary_page(
                             laboratory_pages.active_id))) {
                    if (laboratory_is_primary_page(
                            laboratory_pages.active_id)) {
                        laboratory_return_page = laboratory_pages.active_id;
                    }
                    if (laboratory_is_primary_page(
                            laboratory_pages.active_id)
                        && entry_button == B_SEL)
                        laboratory_select_primary_page();
                    else {
                        if (entry_button == B_FX)
                            laboratory_fx_calibration_page = 0u;
                        fm_page_controller_select(
                            &laboratory_pages, laboratory_page_descriptors,
                            laboratory_page_count, entry_button);
                    }
                    if (laboratory_pages.active_id == LAB_PAGE_GEN)
                        laboratory_last_gen_page = LAB_PAGE_GEN;
                    else if (laboratory_is_scope_page(
                                 laboratory_pages.active_id))
                        laboratory_last_scope_page =
                            laboratory_pages.active_id;
                }
            }
        } else if (events.long_press & (1u << B_EDIT)) {
            laboratory_credits_page = 1u;
        } else {
            uint8_t entry_button = fm_page_controller_pressed_entry(
                laboratory_page_descriptors, laboratory_page_count,
                events.pressed);
            if (entry_button < 32u) {
                if (entry_button == B_FX)
                    laboratory_fx_calibration_page = 0u;
                fm_page_controller_select(
                    &laboratory_pages, laboratory_page_descriptors,
                    laboratory_page_count, entry_button);
            }
        }
    }
    laboratory_update_usb_state();
    laboratory_update_lights();
    laboratory_draw_ui();
}

void app_input_only(void) {}
void app_say(const char *a, const char *b) { (void)a; (void)b; }

static int laboratory_same_text(const char *a, const char *b)
{
    while (*a && *a == *b) {
        ++a;
        ++b;
    }
    return *a == *b;
}

int app_expect(const char *what, int *got)
{
    if (!what || !got)
        return 0;
    if (laboratory_same_text(what, "credits_page")) {
        *got = laboratory_credits_page;
        return 1;
    }
    if (laboratory_same_text(what, "easter_active")) {
        *got = laboratory_easter_active;
        return 1;
    }
    if (laboratory_same_text(what, "easter_frame")) {
        *got = laboratory_easter_frame + 1u;
        return 1;
    }
    if (laboratory_same_text(what, "easter_home_led")) {
        *got = (laboratory_leds.bright_buttons & (1u << B_HOME)) != 0u;
        return 1;
    }
    if (laboratory_same_text(what, "dev_ui")) {
        *got = laboratory_developer_ui;
        return 1;
    }
    if (laboratory_same_text(what, "dev_page")) {
        *got = laboratory_developer_page;
        return 1;
    }
    if (laboratory_same_text(what, "raw_key_mask")) {
        *got = (int)laboratory_raw_key_mask;
        return 1;
    }
    if (laboratory_same_text(what, "all_key_mask")) {
        *got = (int)laboratory_all_key_mask;
        return 1;
    }
    if (laboratory_same_text(what, "shift_key_down")) {
        *got = (laboratory_all_key_mask
                & (1u << LAB_EFFECT_BANK_SHIFT_KEY)) != 0u;
        return 1;
    }
    if (laboratory_same_text(what, "led_buttons")) {
        *got = (int)laboratory_leds.bright_buttons;
        return 1;
    }
    if (laboratory_same_text(what, "play_led_green")) {
        *got = (laboratory_leds.bright_buttons & LED_PLAY_GREEN) != 0u;
        return 1;
    }
    if (laboratory_same_text(what, "play_led_red")) {
        *got = (laboratory_leds.bright_buttons & (1u << B_PLAY)) != 0u;
        return 1;
    }
    if (laboratory_same_text(what, "scope_keys")) {
        uint32_t scope_keys = (1u << LAB_SCOPE_SCALE_DOWN_KEY)
            | (1u << LAB_SCOPE_SCALE_UP_KEY)
            | (1u << LAB_SCOPE_TIME_DOWN_KEY)
            | (1u << LAB_SCOPE_TIME_UP_KEY);
        *got = (laboratory_leds.bright_keys & scope_keys) == scope_keys;
        return 1;
    }
    if (laboratory_same_text(what, "xy_keys")) {
        uint32_t xy_keys = (1u << LAB_SCOPE_SCALE_DOWN_KEY)
            | (1u << LAB_SCOPE_SCALE_UP_KEY);
        *got = (laboratory_leds.bright_keys & xy_keys) == xy_keys;
        return 1;
    }
    if (laboratory_same_text(what, "fx_bank")) {
        *got = laboratory_effect_bank_shift ? 1 : 0;
        return 1;
    }
    if (laboratory_same_text(what, "fx_bank_led")) {
        *got = (laboratory_leds.bright_keys
                & (1u << LAB_EFFECT_BANK_SHIFT_KEY)) != 0u;
        return 1;
    }
    if (laboratory_same_text(what, "edit_led")) {
        *got = (laboratory_leds.bright_buttons & (1u << B_EDIT)) != 0u;
        return 1;
    }
    if (laboratory_same_text(what, "home_led")) {
        *got = (laboratory_leds.bright_buttons & (1u << B_HOME)) != 0u;
        return 1;
    }
    if (laboratory_same_text(what, "glo_led")) {
        *got = (laboratory_leds.bright_buttons & (1u << B_GLO)) != 0u;
        return 1;
    }
    if (laboratory_same_text(what, "fx_led")) {
        *got = (laboratory_leds.bright_buttons & (1u << B_FX)) != 0u;
        return 1;
    }
    if (laboratory_same_text(what, "sel_led")) {
        *got = (laboratory_leds.bright_buttons & (1u << B_SEL)) != 0u;
        return 1;
    }
    if (laboratory_same_text(what, "octdn_led")) {
        *got = (laboratory_leds.bright_buttons & (1u << B_OCTDN)) != 0u;
        return 1;
    }
    if (laboratory_same_text(what, "octup_led")) {
        *got = (laboratory_leds.bright_buttons & (1u << B_OCTUP)) != 0u;
        return 1;
    }
    if (laboratory_same_text(what, "active_channel")) {
        *got = laboratory_active_channel;
        return 1;
    }
    if (laboratory_same_text(what, "scope_x_offset")) {
        *got = laboratory_scope_x_offset[laboratory_active_channel];
        return 1;
    }
    if (laboratory_same_text(what, "scope_y_offset")) {
        *got = laboratory_scope_y_offset[laboratory_active_channel];
        return 1;
    }
    if (laboratory_same_text(what, "scope_x_zoom")) {
        *got = laboratory_scope_x_zoom_q8[laboratory_active_channel];
        return 1;
    }
    if (laboratory_same_text(what, "scope_y_zoom")) {
        *got = laboratory_scope_y_zoom_q8[laboratory_active_channel];
        return 1;
    }
    if (laboratory_same_text(what, "scope_scale")) {
        *got = laboratory_scope_scale_q8;
        return 1;
    }
    if (laboratory_same_text(what, "scope_time_div_us")) {
        *got = (int)laboratory_scope_time_div_us[
            laboratory_scope_time_div];
        return 1;
    }
    if (laboratory_same_text(what, "main_db")) {
        *got = laboratory_main_output.db;
        return 1;
    }
    if (laboratory_same_text(what, "main_gain_q12")) {
        *got = laboratory_main_output.gain_q12;
        return 1;
    }
    if (laboratory_same_text(what, "amplitude")) {
        *got = (int)((laboratory_amplitude_q12[laboratory_active_channel]
                      * 100u + 2048u) / 4096u);
        return 1;
    }
    if (laboratory_same_text(what, "amplitude_q12")) {
        *got = laboratory_amplitude_q12[laboratory_active_channel];
        return 1;
    }
    if (laboratory_same_text(what, "page")) {
        *got = laboratory_pages.active_id;
        return 1;
    }
    if (laboratory_same_text(what, "xy_page")) {
        *got = laboratory_is_xy_page(laboratory_pages.active_id);
        return 1;
    }
    if (laboratory_same_text(what, "xy_ready")) {
        *got = laboratory_xy_ready;
        return 1;
    }
    if (laboratory_same_text(what, "page_number")) {
        *got = (int)fm_page_controller_page_number(
            &laboratory_pages, laboratory_page_descriptors,
            laboratory_page_count);
        return 1;
    }
    if (laboratory_same_text(what, "page_count")) {
        *got = (int)fm_page_controller_page_count(
            &laboratory_pages, laboratory_page_descriptors,
            laboratory_page_count);
        return 1;
    }
    if (laboratory_same_text(what, "fx_page")) {
        *got = laboratory_is_fx_page(laboratory_pages.active_id);
        return 1;
    }
    if (laboratory_same_text(what, "fx_selected")) {
        *got = laboratory_fx_selected;
        return 1;
    }
    if (laboratory_same_text(what, "fx_cal_page")) {
        *got = laboratory_fx_calibration_page;
        return 1;
    }
    if (laboratory_same_text(what, "fx_enabled")) {
        *got = laboratory_fx_slot_enabled[0];
        return 1;
    }
    if (what[0] == 'f' && what[1] == 'x' && what[2] == '_'
        && what[3] == 's' && what[4] == 'l' && what[5] == 'o'
        && what[6] == 't' && what[7] >= '0'
        && what[7] < '0' + LAB_FX_SLOT_COUNT && what[8] == 0) {
        *got = laboratory_fx_slot_enabled[what[7] - '0'];
        return 1;
    }
    if (what[0] == 'f' && what[1] == 'x' && what[2] == '_'
        && what[3] == 'p' && what[4] == 'a' && what[5] == 'r'
        && what[6] == 'a' && what[7] == 'm' && what[9] == 0
        && what[8] >= '0' && what[8] < '0' + LAB_FX_PARAMETER_COUNT) {
        uint32_t slot = laboratory_fx_selected;
        const FoundationLibraryEffect *effect =
            laboratory_fx_effect_for_slot(slot);

        *got = effect && (uint32_t)(what[8] - '0') < effect->parameter_count
            ? laboratory_fx_values[slot][what[8] - '0'] : 0;
        return 1;
    }
    if (what[0] == 'f' && what[1] == 'x' && what[2] == '_'
        && what[3] == 'c' && what[4] == 'a' && what[5] == 'l'
        && what[6] == '_' && what[7] == 'p' && what[8] == 'a'
        && what[9] == 'r' && what[10] == 'a' && what[11] == 'm'
        && what[13] == 0 && what[12] >= '0'
        && what[12] < '0' + FOUNDATION_LIBRARY_MAX_CALIBRATION_PARAMETERS) {
        *got = laboratory_fx_calibration_values[laboratory_fx_selected]
            [what[12] - '0'];
        return 1;
    }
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
        *got = laboratory_waveform[laboratory_active_channel];
        return 1;
    }
    if (what[0] == 'd' && what[1] == 'u' && what[2] == 't'
        && what[3] == 'y' && what[4] == '_' && what[5] == 'c'
        && what[6] == 'y' && what[7] == 'c' && what[8] == 'l'
        && what[9] == 'e' && what[10] == 0) {
        *got = laboratory_duty_cycle[laboratory_active_channel];
        return 1;
    }
    if (what[0] == 'f' && what[1] == 'r' && what[2] == 'e'
        && what[3] == 'q' && what[4] == 'u' && what[5] == 'e'
        && what[6] == 'n' && what[7] == 'c' && what[8] == 'y'
        && what[9] == 0) {
        *got = (int)(laboratory_effective_frequency_centihz[
            laboratory_active_channel] /
            LAB_CENTIHZ_PER_HZ);
        return 1;
    }
    if (what[0] == 'f' && what[1] == 'r' && what[2] == 'e'
        && what[3] == 'q' && what[4] == 'u' && what[5] == 'e'
        && what[6] == 'n' && what[7] == 'c' && what[8] == 'y'
        && what[9] == '_' && what[10] == 'c' && what[11] == 'e'
        && what[12] == 'n' && what[13] == 't' && what[14] == 'i'
        && what[15] == 'h' && what[16] == 'z' && what[17] == 0) {
        *got = (int)laboratory_effective_frequency_centihz[
            laboratory_active_channel];
        return 1;
    }
    if (what[0] == 'r' && what[1] == 'e' && what[2] == 'q'
        && what[3] == 'u' && what[4] == 'e' && what[5] == 's'
        && what[6] == 't' && what[7] == 'e' && what[8] == 'd'
        && what[9] == '_' && what[10] == 'f' && what[11] == 'r'
        && what[12] == 'e' && what[13] == 'q' && what[14] == 'u'
        && what[15] == 'e' && what[16] == 'n' && what[17] == 'c'
        && what[18] == 'y' && what[19] == '_' && what[20] == 'c'
        && what[21] == 'e' && what[22] == 'n' && what[23] == 't'
        && what[24] == 'i' && what[25] == 'h' && what[26] == 'z'
        && what[27] == 0) {
        *got = (int)laboratory_frequency_centihz[laboratory_active_channel][
            laboratory_waveform[laboratory_active_channel]];
        return 1;
    }
    if (what[0] == 'd' && what[1] == 'i' && what[2] == 'g'
        && what[3] == 'i' && what[4] == 't' && what[5] == 0) {
        *got = laboratory_frequency_digit[laboratory_active_channel];
        return 1;
    }
    if (what[0] == 'o' && what[1] == 'u' && what[2] == 't'
        && what[3] == 'p' && what[4] == 'u' && what[5] == 't'
        && what[6] == '_' && what[7] == 'p' && what[8] == 'e'
        && what[9] == 'a' && what[10] == 'k' && what[11] == 0) {
        *got = (int)laboratory_output_peak;
        return 1;
    }
    if (what[0] == 'i' && what[1] == 'n' && what[2] == 'p'
        && what[3] == 'u' && what[4] == 't' && what[5] == '_'
        && what[6] == 'p' && what[7] == 'e' && what[8] == 'a'
        && what[9] == 'k' && what[10] == 0) {
        *got = (int)laboratory_input_peak;
        return 1;
    }
    if (what[0] == 'u' && what[1] == 's' && what[2] == 'b'
        && what[3] == '_' && what[4] == 'a' && what[5] == 'c'
        && what[6] == 't' && what[7] == 'i' && what[8] == 'v'
        && what[9] == 'e' && what[10] == 0) {
        *got = laboratory_usb_active;
        return 1;
    }
    if (what[0] == 'u' && what[1] == 's' && what[2] == 'b'
        && what[3] == '_' && what[4] == 'p' && what[5] == 'l'
        && what[6] == 'a' && what[7] == 'y' && what[8] == '_'
        && what[9] == 'f' && what[10] == 'r' && what[11] == 'a'
        && what[12] == 'm' && what[13] == 'e' && what[14] == 's'
        && what[15] == 0) {
        *got = (int)laboratory_usb_play_frames;
        return 1;
    }
    if (what[0] == 'm' && what[1] == 'e' && what[2] == 'a'
        && what[3] == 's' && what[4] == 'u' && what[5] == 'r'
        && what[6] == 'e' && what[7] == '_' && what[8] == 'r'
        && what[9] == 'e' && what[10] == 'a' && what[11] == 'd'
        && what[12] == 'y' && what[13] == 0) {
        *got = laboratory_output_measurement.ready;
        return 1;
    }
    if (what[0] == 'm' && what[1] == 'e' && what[2] == 'a'
        && what[3] == 's' && what[4] == 'u' && what[5] == 'r'
        && what[6] == 'e' && what[7] == '_' && what[8] == 'o'
        && what[9] == 'u' && what[10] == 't' && what[11] == 'p'
        && what[12] == 'u' && what[13] == 't' && what[14] == '_'
        && what[15] == 'p' && what[16] == 'e' && what[17] == 'a'
        && what[18] == 'k' && what[19] == 0) {
        *got = laboratory_output_measurement.ready
            ? laboratory_stereo_measurement_value(
                &laboratory_output_measurement.completed) : 0;
        return 1;
    }
    if (what[0] == 'm' && what[1] == 'e' && what[2] == 'a'
        && what[3] == 's' && what[4] == 'u' && what[5] == 'r'
        && what[6] == 'e' && what[7] == '_' && what[8] == 'o'
        && what[9] == 'u' && what[10] == 't' && what[11] == 'p'
        && what[12] == 'u' && what[13] == 't' && what[14] == '_'
        && what[15] == 'r' && what[16] == 'm' && what[17] == 's'
        && what[18] == 0) {
        *got = laboratory_output_measurement.ready
            ? laboratory_magnitude(
                fm_measurement_rms_q23(
                    &laboratory_output_measurement.completed.left)) : 0;
        return 1;
    }
    if (what[0] == 's' && what[1] == 'c' && what[2] == 'o'
        && what[3] == 'p' && what[4] == 'e' && what[5] == '_'
        && what[6] == 'r' && what[7] == 'e' && what[8] == 'a'
        && what[9] == 'd' && what[10] == 'y' && what[11] == 0) {
        *got = laboratory_scope_ready;
        return 1;
    }
    if (what[0] == 's' && what[1] == 'c' && what[2] == 'o'
        && what[3] == 'p' && what[4] == 'e' && what[5] == '_'
        && what[6] == 'g' && what[7] == 'a' && what[8] == 'i'
        && what[9] == 'n' && what[10] == 0) {
        *got = (int)((laboratory_scope_display_gain_q8() + 128u) /
            LAB_SCOPE_GAIN_Q8_ONE);
        return 1;
    }
    return 0;
}
