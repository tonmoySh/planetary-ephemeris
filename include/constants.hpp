#pragma once

#include <numbers>

namespace eph::constants {
inline constexpr double pi{std::numbers::pi};
inline constexpr double kDegreesPerHalfCircle{180.0};
inline constexpr double kDegreesPerFullCircle{360.0};
inline constexpr double kRadianPerDegree{pi / kDegreesPerHalfCircle};
inline constexpr double kHoursPerDay{24.0};
inline constexpr double kHoursPerHalfDay{kHoursPerDay / 2.0};
inline constexpr double kMinutesPerHour{60.0};
inline constexpr double kDegreesPerHour{15.0};
}  // namespace eph::constants