#pragma once

#include <numbers>

#include "units.hpp"

namespace eph::constants {
inline constexpr double pi{std::numbers::pi};
inline constexpr Degree kDegreesPerHalfCircle{180.0};
inline constexpr Degree kDegreesPerFullCircle{360.0};
inline constexpr double kRadianPerDegree{pi / kDegreesPerHalfCircle.value};
inline constexpr Hour kHoursPerDay{24.0};
inline constexpr Hour kHoursPerHalfDay{kHoursPerDay / 2.0};
inline constexpr double kMinutesPerHour{60.0};
}  // namespace eph::constants