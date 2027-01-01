#pragma once

#include <cmath>
#include <cstdint>

#include "math_helpers.hpp"
#include "units.hpp"

namespace eph {

struct DateTime {
  std::int32_t year{1999};
  std::uint8_t month{12};
  std::uint8_t day{31};
  std::uint8_t hour{0};
  std::uint8_t minute{0};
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