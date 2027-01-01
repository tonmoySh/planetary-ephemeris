#pragma once

#include <chrono>
#include <cmath>
#include <cstdint>
#include <expected>

#include "math_helpers.hpp"
#include "units.hpp"

namespace eph::detail {

// Conversion constants
inline constexpr double kMinutesPerHour{60.0};
}  // namespace eph::detail

namespace eph {

enum class DateTimeError : std::uint8_t { InvalidCalendarDate, InvalidTime };

class DateTime {
 private:
  std::int32_t year_{};
  std::uint8_t month_{};
  std::uint8_t day_{};
  std::uint8_t hour_{};
  std::uint8_t minute_{};

  // private constructor
  constexpr DateTime(std::int32_t year, std::uint8_t month, std::uint8_t day,
                     std::uint8_t hour, std::uint8_t minute) noexcept
      : year_(year), month_(month), day_(day), hour_(hour), minute_(minute) {}

 public:
  // validates inputs before constructing a DateTime
  static constexpr std::expected<DateTime, DateTimeError> create(
      int year, unsigned month, unsigned day, unsigned hour,
      unsigned minute) noexcept {
    const std::chrono::year_month_day ymd{std::chrono::year{year},
                                          std::chrono::month{month},
                                          std::chrono::day{day}};

    // reject invalid (non-calendar) date and time
    if (!ymd.ok()) {
      return std::unexpected(DateTimeError::InvalidCalendarDate);
    }
    if (hour > 23 || minute > 59) {
      return std::unexpected(DateTimeError::InvalidTime);
    }

    return DateTime{
        year, static_cast<std::uint8_t>(month), static_cast<std::uint8_t>(day),
        static_cast<std::uint8_t>(hour), static_cast<std::uint8_t>(minute)};
  }

  // individual getters
  constexpr std::int32_t year() const noexcept { return year_; }
  constexpr std::int32_t month() const noexcept { return month_; }
  constexpr std::int32_t day() const noexcept { return day_; }
  constexpr std::int32_t hour() const noexcept { return hour_; }
  constexpr std::int32_t minute() const noexcept { return minute_; }

  // helper to convert hour_ and minute_ to eph::Hour
  constexpr Hour toFractionalHour() const noexcept {
    return Hour{static_cast<double>(hour_)
                + static_cast<double>(minute_) / detail::kMinutesPerHour};
  }
};

struct TerrestrialCoordinate {
  Degree longitude{};
  Degree latitude{};
};

enum class Planet : std::uint8_t {
  Sun,
  Moon,
  Mercury,
  Venus,
  Mars,
  Jupiter,
  Saturn,
  Count
};

enum class Frame : std::uint8_t { Ecliptic, Equatorial };

enum class Origin : std::uint8_t { Heliocentric, Geocentric };

// Rectangular Coordinate - primary template struct declaration
template <Planet P, Origin O, Frame F>
struct RectangularCoordinate;

// Spherica Coordinate - primary template struct declaration
template <Planet P, Origin O, Frame F>
struct SphericalCoordinate;

// Rectangular Coordinate - partial specialisation for Ecliptic
template <Planet P, Origin O>
struct RectangularCoordinate<P, O, Frame::Ecliptic> {
  double x{};
  double y{};
  double z{};

  SphericalCoordinate<P, O, Frame::Ecliptic> toSpherical() const noexcept {
    return SphericalCoordinate<P, O, Frame::Ecliptic>{
        .r = std::sqrt(x * x + y * y + z * z),
        .longitude = math::atan2d(y, x),
        .latitude = math::atan2d(z, std::sqrt(x * x + y * y))};
  }
};

// Rectangular Coordinate - partial specialisation for Equatorial
template <Planet P, Origin O>
struct RectangularCoordinate<P, O, Frame::Equatorial> {
  double x{};
  double y{};
  double z{};

  SphericalCoordinate<P, O, Frame::Equatorial> toSpherical() const noexcept {
    return SphericalCoordinate<P, O, Frame::Ecliptic>{
        .r = std::sqrt(x * x + y * y + z * z),
        .rightAscension = math::atan2d(y, x).toHour(),  // in Hour
        .declination = math::atan2d(z, std::sqrt(x * x + y * y))};
  }
};

// Spherical Coordinate - partial specialisation for Ecliptic
template <Planet P, Origin O>
struct SphericalCoordinate<P, O, Frame::Ecliptic> {
  double r{};
  Degree longitude{};
  Degree latitude{};

  RectangularCoordinate<P, O, Frame::Ecliptic> toRectangular() const noexcept {
    return RectangularCoordinate<P, O, Frame::Ecliptic>{
        .x = r * math::cosd(longitude).value * math::cosd(latitude).value,
        .y = r * math::sind(longitude).value * math::cosd(latitude).value,
        .z = r * math::sind(latitude).value};
  }
};

// Spherical Coordinate - partial specialisation for Equatorial
template <Planet P, Origin O>
struct SphericalCoordinate<P, O, Frame::Equatorial> {
  double r{};
  Hour rightAscension{};
  Degree declination{};

  RectangularCoordinate<P, O, Frame::Equatorial> toRectangular()
      const noexcept {
    return RectangularCoordinate<P, O, Frame::Equatorial>{
        .x = r * math::cosd(rightAscension.toDegree()).value
             * math::cosd(declination).value,
        .y = r * math::sind(rightAscension.toDegree()).value
             * math::cosd(declination).value,
        .z = r * math::sind(declination).value};
  }
};

template <Planet P>
struct OrbitalElements {
  Degree longitudeOfAscendingNode{};  // N
  Degree inclination{};               // i
  Degree argumentOfPerihelion{};      // w
  double semiMajorAxis{};             // a
  double eccentricity{};              // e
  Degree meanAnomaly{};               // M
};

template <Planet P>
struct OrbitalPlanePosition {
  double x{};
  double y{};
  double r{};
  Degree trueAnomaly{};
};
}  // namespace eph