#pragma once

#include <cmath>

#include "constants.hpp"
#include "units.hpp"

namespace eph::math {

inline double sind(Degree deg) noexcept {
  return std::sin(deg.value * constants::kRadianPerDegree);
}

inline double cosd(Degree deg) noexcept {
  return std::cos(deg.value * constants::kRadianPerDegree);
}

inline double tand(Degree deg) noexcept {
  return std::tan(deg.value * constants::kRadianPerDegree);
}

inline Degree asind(double val) noexcept {
  return Degree{std::asin(val) / constants::kRadianPerDegree};
}

inline Degree acosd(double val) noexcept {
  return Degree{std::acos(val) / constants::kRadianPerDegree};
}

inline Degree atand(double val) noexcept {
  return Degree{std::atan(val) / constants::kRadianPerDegree};
}

inline Degree atan2d(double y, double x) noexcept {
  return Degree{std::atan2(y, x) / constants::kRadianPerDegree};
}

inline Degree normaliseAngle360(Degree deg) noexcept {
  return (deg
          - (constants::kDegreesPerFullCircle
             * std::floor(deg / constants::kDegreesPerFullCircle)));
}

inline Degree normaliseAngle30(Degree deg) noexcept {
  return (deg - Degree{30.0 * std::floor(deg.value / 30.0)});
}

inline Hour normaliseHour(Hour hr) noexcept {
  return (
      hr
      - (constants::kHoursPerDay * std::floor(hr / constants::kHoursPerDay)));
}
}  // namespace eph::math