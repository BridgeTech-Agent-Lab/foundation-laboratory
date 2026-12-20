/* SPDX-License-Identifier: MPL-2.0 */
#include "measurement.h"

int main(void)
{
    FmMeasurementBank bank;

    fm_measurement_bank_init(&bank);
    for (uint32_t index = 0u; index < FM_MEASUREMENT_WINDOW; ++index)
        fm_measurement_bank_add_stereo(
            &bank,
            index & 1u ? 256000 : -256000,
            index & 1u ? 128000 : -128000);
    if (!bank.ready)
        return 1;
    if (fm_measurement_peak_q23(&bank.completed.left) != 256000)
        return 2;
    if (fm_measurement_peak_to_peak_q23(&bank.completed.left) != 512000)
        return 3;
    if (fm_measurement_rms_q23(&bank.completed.left) < 250000)
        return 4;
    if (fm_measurement_rms_q23(&bank.completed.left) > 260000)
        return 5;
    if (fm_measurement_mean_q23(&bank.completed.left) != 0)
        return 6;
    if (fm_measurement_peak_q23(&bank.completed.right) != 128000)
        return 7;
    if (fm_measurement_peak_to_peak_q23(&bank.completed.right) != 256000)
        return 8;
    if (fm_measurement_rms_q23(&bank.completed.right) < 120000)
        return 9;
    if (fm_measurement_rms_q23(&bank.completed.right) > 135000)
        return 10;
    if (fm_measurement_mean_q23(&bank.completed.right) != 0)
        return 11;

    fm_measurement_bank_init(&bank);
    fm_measurement_bank_add_stereo(&bank, 8388607, -8388608);
    if (!bank.current.left.clipped || !bank.current.right.clipped)
        return 12;
    return 0;
}
