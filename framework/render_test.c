/* SPDX-License-Identifier: MPL-2.0 */
#include "render.h"

#include <string.h>

#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (0)

typedef struct {
    uint32_t begins;
    uint32_t texts;
    uint32_t rects;
    uint32_t ends;
    uint32_t cal_help_count;
} RenderLog;

static void begin(void *context) { ++((RenderLog *)context)->begins; }
static void text(void *context, int32_t x, int32_t y, const char *value,
                 FmRenderStyle style)
{
    RenderLog *log = context;
    (void)x;
    (void)y;
    if (value && strcmp(value, "SEL: NEXT CALIBRATE") == 0)
        ++((RenderLog *)context)->cal_help_count;
    (void)style;
    ++log->texts;
}
static void rect(void *context, int32_t x, int32_t y, int32_t width,
                 int32_t height, FmRenderStyle style)
{
    RenderLog *log = context;
    (void)x;
    (void)y;
    (void)width;
    (void)height;
    (void)style;
    ++log->rects;
}
static void end(void *context) { ++((RenderLog *)context)->ends; }

int main(void)
{
    RenderLog log = {0};
    FmStandardRenderOps ops = {begin, text, rect, end, &log};
    FmCreditsDescriptor credits = {
        "PRODUCT", "VERSION", "IDENTITY", "AUTHOR", "PLATFORM",
        "MPL-2.0", "FOOTER", 7u
    };
    FmCreditsRenderModel credits_model = {&credits, "AUTHORED", 0};
    FmMidiRenderModel midi = {
        FM_RENDER_MIDI_MANAGEMENT, "120", "OMNI", "INTERNAL", "1/8",
        "UP", "ALL", "--", "--", "IDLE", "--", 0u, "1", "3"
    };
    FmMainOutputRenderModel main_output = {
        "-24", "-24", "0", "-64..0", "K1", "-24", "1", "1"
    };
    FmLfoRenderModel lfo = {
        "LFO", "64", "64", "TRI", "0", "RATE", "0", "OFF", "1", "1"
    };
    FmCalibrationParameter calibration_parameter = {
        "phase_mix", "PHASE MIX", "", 0, 127, 64
    };
    FmCalibrationDescriptor calibration_descriptor = {
        1u, &calibration_parameter
    };
    FmCalibrationRenderModel calibration = {
        1u, "RAD BONE", "1", "1", "PHASE MIX TRIMPOT", "64", ""
    };
    FmFxRenderModel fx = {0};
    FmStubRenderModel stub = {"EDIT", "1", "2"};

    fm_standard_render_credits(&ops, &credits_model);
    fm_standard_render_midi(&ops, &midi);
    fm_standard_render_main_output(&ops, &main_output);
    fm_standard_render_lfo(&ops, &lfo);
    fm_standard_render_fx(&ops, &fx);
    fm_standard_render_calibration(&ops, &calibration);
    fm_standard_render_stub(&ops, &stub);
    CHECK(log.begins == 7u && log.ends == 7u);
    CHECK(log.cal_help_count == 0u);
    CHECK(log.texts > 40u && log.rects >= 2u);
    {
        FmCalibrationRenderModel multi_calibration = calibration;

        multi_calibration.page_count = "2";
        fm_standard_render_calibration(&ops, &multi_calibration);
        CHECK(log.cal_help_count == 1u);
    }
    calibration.active = 0u;
    fm_standard_render_calibration(&ops, &calibration);
    CHECK(log.begins == 8u && log.ends == 8u);
    CHECK(strcmp(calibration_descriptor.parameters[0].name, "PHASE MIX") == 0);
    return 0;
}
