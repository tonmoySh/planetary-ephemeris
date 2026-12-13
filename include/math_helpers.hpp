#pragma once

#include <cmath>

#include "constants.hpp"

namespace eph::math {
inline double sind(double deg) noexcept {
  return std::sin(deg * constants::kRadianPerDegree);
}

inline double cosd(double deg) noexcept {
  return std::cos(deg * constants::kRadianPerDegree);
}

inline double tand(double deg) noexcept {
  return std::tan(deg * constants::kRadianPerDegree);
}

inline double asind(double val) noexcept {
  return std::asin(val) / constants::kRadianPerDegree;
}

inline double acosd(double val) noexcept {
  return std::acos(val) / constants::kRadianPerDegree;
}

inline double atand(double val) noexcept {
  return std::atan(val) / constants::kRadianPerDegree;
}

inline double atan2d(double y, double x) noexcept {
  return std::atan2(y, x) / constants::kRadianPerDegree;
}

inline double normaliseAngle360(double deg) noexcept {
  return deg
         - (constants::kDegreesPerTwoPiRadians
            * std::floor(deg / constants::kDegreesPerTwoPiRadians));
}

inline double normaliseAngle30(double deg) noexcept {
  return deg - (30.0 * std::floor(deg / 30.0));
}

inline double normaliseHour(double hr) noexcept {
  return hr
         - (constants::kHoursPerDay * std::floor(hr / constants::kHoursPerDay));
}
}  // namespace eph::math