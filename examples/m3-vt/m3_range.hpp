// SPDX-License-Identifier: Apache-2.0
#pragma once
#include <VL53L1X.h>
#include <math.h>

/** Inspect only a completed sample in its approved, calibrated optical region. */
inline bool m3_range(bool approved, bool fresh, const VL53L1X::RangingData& sample,
                     uint16_t min_mm, uint16_t max_mm, double& metres)
{
    metres = NAN;
    if (!approved || !fresh || sample.range_status != VL53L1X::RangeValid ||
        min_mm == 0 || max_mm == UINT16_MAX || min_mm > max_mm ||
        sample.range_mm < min_mm || sample.range_mm > max_mm) return false;
    metres = sample.range_mm / 1000.0;
    return true;
}
