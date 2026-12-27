// SPDX-License-Identifier: Apache-2.0
#include "m3_range.hpp"
#include <cassert>
int main() {
    VL53L1X::RangingData sample{};
    sample.range_status = VL53L1X::RangeValid;
    sample.range_mm = 1250;
    double value;
    assert(m3_range(true, true, sample, 50, 2000, value) && value == 1.25);
    assert(!m3_range(false, true, sample, 50, 2000, value) && isnan(value));
    assert(!m3_range(true, false, sample, 50, 2000, value));
    assert(!m3_range(true, true, sample, 50, 1200, value));
    sample.range_status = VL53L1X::RangeValidMinRangeClipped;
    assert(!m3_range(true, true, sample, 50, 2000, value));
    sample.range_status = VL53L1X::RangeValid;
    sample.range_mm = 0;
    assert(!m3_range(true, true, sample, 0, 2000, value));
}
