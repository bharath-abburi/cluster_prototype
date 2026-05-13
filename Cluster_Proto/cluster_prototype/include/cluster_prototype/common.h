#pragma once

#include <cstdint>
#include <string>

namespace cluster {

enum class WarningLevel : uint8_t {
    None = 0,
    Info,
    Warning,
    Critical
};

enum class TelltaleState : uint8_t {
    Off = 0,
    On,
    Blinking
};

struct Timestamp {
    uint64_t ms;
};

} // namespace cluster
