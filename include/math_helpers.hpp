#pragma once

#include <cmath>

#include "constants.hpp"
#include "units.hpp"

namespace eph::math::detail {

// Helper for eph::Degree to (double)radian conversion
inline constexpr double toRadian(Degree deg) noexcept {
  return deg.value * constants::kRadiansPerDegree;
}

// Helper for (double)radian to eph::Degree conversion
inline constexpr Degree toDegree(double rad) noexcept {
  return Degree{rad * constants::kDegreesPerRadian};
}
}  // namespace eph::math::detail

namespace eph::math {

inline double sind(Degree deg) noexcept {
  return std::sin(detail::toRadian(deg));
}

inline double cosd(Degree deg) noexcept {
  return std::cos(detail::toRadian(deg));
}

inline double tand(Degree deg) noexcept {
  return std::tan(detail::toRadian(deg));
}

inline Degree asind(double val) noexcept {
  return detail::toDegree(std::asin(val));
}

inline Degree acosd(double val) noexcept {
  return detail::toDegree(std::acos(val));
}

inline Degree atand(double val) noexcept {
  return detail::toDegree(std::atan(val));
}

inline Degree atan2d(double y, double x) noexcept {
  return detail::toDegree(std::atan2(y, x));
}

// Generic function template for value normalisation
// keeps a `value` of type `T` within the bound [0, `period`)
template <typename T>
inline T normalise(T value, T period) noexcept {
  return (value - (period * std::floor(value / period)));
}
}  // namespace eph::math