<!-- SPDX-License-Identifier: Apache-2.0 -->
# VL53L1X static target range

Include `m3_range.hpp` in a C++ host. Pass `m3_range` the completed `ranging_data` and calibrated inclusive minimum and maximum in millimetres. Set fresh only for a successful new conversion from the approved `setROISize` and `setROICenter` region. In a separate acquisition host, `dataReady()` must precede a nonblocking `read(false)`. Only `RangeValid` converts to `DEPTH_M` in metres. A passage or depth value cannot establish occupancy.

The caller must supply current scope and purpose authorization. This optional example starts no collection and provides no publication authority.

## Offline check

Run `sh examples/m3-vt/check.sh` from a [pinned source checkout](https://github.com/pololu/vl53l1x-arduino/tree/8f21d608af00b42dc8776cfdf5ce935b45d2387d) containing this example. Alternatively, pass the SDK checkout path as the first argument to `check.sh`. Requires a host compiler, `sha256sum` and original source line endings.

Uses the actual range struct and enum. The host check declares only the missing Arduino clock and Wire type for parsing, with no board or bus calls.
