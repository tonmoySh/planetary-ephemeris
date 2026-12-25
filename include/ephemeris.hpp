#pragma once

#include <chrono>
#include <concepts>
#include <cstdint>
#include <optional>

#include <constants.hpp>

namespace eph {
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

template <Planet P>
struct OrbitalElements {
  double longitudeOfAscendingNode{};  // N
  double inclination{};               // i
  double argumentOfPerihelion{};      // w
  double semiMajorAxis{};             // a
  double eccentricity{};              // e
  double meanAnomaly{};               // M
};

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

  SphericalCoordinate<P, O, Frame::Ecliptic> toSpherical() const noexcept;
};

// Rectangular Coordinate - partial specialisation for Equatorial
template <Planet P, Origin O>
struct RectangularCoordinate<P, O, Frame::Equatorial> {
  double x{};
  double y{};
  double z{};

  SphericalCoordinate<P, O, Frame::Equatorial> toSpherical() const noexcept;
};

// Spherical Coordinate - partial specialisation for Ecliptic
template <Planet P, Origin O>
struct SphericalCoordinate<P, O, Frame::Ecliptic> {
  double r{};
  double longitude{};
  double latitude{};

  RectangularCoordinate<P, O, Frame::Ecliptic> toRectangular() const noexcept;
};

// Spherical Coordinate - partial specialisation for Equatorial
template <Planet P, Origin O>
struct SphericalCoordinate<P, O, Frame::Equatorial> {
  double r{};
  double rightAscension{};
  double declination{};

  RectangularCoordinate<P, O, Frame::Equatorial> toRectangular() const noexcept;
};

template <Planet P>
struct OrbitalPlanePosition {
  double x{};
  double y{};
  double r{};
  double trueAnomaly{};
};

// Orbital elements - primary template declaration
template <Planet P>
OrbitalElements<P> getOrbitalElements(double dayNumber) noexcept;

// Orbital elements - explicit specialisations
template <>
OrbitalElements<Planet::Sun> getOrbitalElements<Planet::Sun>(
    double dayNumber) noexcept;
template <>
OrbitalElements<Planet::Moon> getOrbitalElements<Planet::Moon>(
    double dayNumber) noexcept;
template <>
OrbitalElements<Planet::Mercury> getOrbitalElements<Planet::Mercury>(
    double dayNumber) noexcept;
template <>
OrbitalElements<Planet::Venus> getOrbitalElements<Planet::Venus>(
    double dayNumber) noexcept;
template <>
OrbitalElements<Planet::Mars> getOrbitalElements<Planet::Mars>(
    double dayNumber) noexcept;
template <>
OrbitalElements<Planet::Jupiter> getOrbitalElements<Planet::Jupiter>(
    double dayNumber) noexcept;
template <>
OrbitalElements<Planet::Saturn> getOrbitalElements<Planet::Saturn>(
    double dayNumber) noexcept;

// -- ORBITAL & EPHEMERIS CALCULATIONS --

// Day number since 1999 December 31, 00:00 UT (d = 0.0)
constexpr std::optional<double> getDayNumberUt(std::int32_t year,
                                               std::uint8_t month,
                                               std::uint8_t day,
                                               std::uint8_t hour,
                                               std::uint8_t minute) noexcept {
  std::chrono::year_month_day ymd{
      std::chrono::year{static_cast<int>(year)},
      std::chrono::month{static_cast<unsigned>(month)},
      std::chrono::day{static_cast<unsigned>(day)}};

  // reject invalid (non-calendar) date and time
  if (!ymd.ok() || hour > 23 || minute > 59) {
    return std::nullopt;
  }

  const double timeUT{hour + minute / constants::kMinutesPerHour};
  // the following formula is valid for the entire Gregorian Calendar
  // here the division operations must be integer divisions
  const long long dayNumberInteger{
      367 * static_cast<long long>(year)
      - 7
            * (static_cast<long long>(year)
               + (static_cast<long long>(month) + 9) / 12)
            / 4
      - 3
            * ((static_cast<long long>(year)
                + (static_cast<long long>(month) - 9) / 7)
                   / 100
               + 1)
            / 4
      + 275 * static_cast<long long>(month) / 9 + static_cast<long long>(day)
      - 730515};

  return (static_cast<double>(dayNumberInteger)
          + timeUT / constants::kHoursPerDay);
}

double getEclipticObliquity(double dayNumber) noexcept;

template <Planet P>
double calculateMeanLongitude(const OrbitalElements<P>& orbit) noexcept;

template <Planet P>
double calculateFirstOrderEccentricAnomaly(
    const OrbitalElements<P>& orbit) noexcept;

template <Planet P>
double calculateEccentricAnomaly(const OrbitalElements<P>& orbit,
                                 double accuracy) noexcept;

template <Planet P>
OrbitalPlanePosition<P> calculateOrbitalPlanePosition(
    const OrbitalElements<P>& orbit, double eccentricAnomaly) noexcept;

template <Planet P, Origin O>
RectangularCoordinate<P, O, Frame::Ecliptic> calculateEclipticCoordinate(
    const OrbitalElements<P>& orbit,
    const OrbitalPlanePosition<P>& orbitalPlane) noexcept;

double calculateSiderealTime(
    double universalTime, double horizonLongitude,
    const OrbitalElements<Planet::Sun>& orbitSun) noexcept;

double calculateHorizonAscendantLongitude(double siderealTime,
                                          double eclipticObliquity,
                                          double horizonLatitude) noexcept;

// -- FRAME & ORIGIN TRANSFORMATION --

template <Planet P, Origin O>
RectangularCoordinate<P, O, Frame::Equatorial> toEquatorial(
    const RectangularCoordinate<P, O, Frame::Ecliptic>& eclipticCoordinate,
    double eclipticObliquity) noexcept;

template <Planet P, Origin O>
RectangularCoordinate<P, O, Frame::Ecliptic> toEcliptic(
    const RectangularCoordinate<P, O, Frame::Equatorial>& equatorialCoordinate,
    double eclipticObliquity) noexcept;

// restrict geocentric <-> heliocentric conversions strictly to Me, Ve, Ma, Ju,
// Sa
template <Planet P>
concept OriginShiftablePlanet =
    (P == Planet::Mercury) || (P == Planet::Venus) || (P == Planet::Mars)
    || (P == Planet::Jupiter) || (P == Planet::Saturn);

template <Planet P, Frame F>
  requires OriginShiftablePlanet<P>
inline constexpr RectangularCoordinate<P, Origin::Heliocentric, F>
toHeliocentric(
    const RectangularCoordinate<P, Origin::Geocentric, F>& geocentricPlanet,
    const RectangularCoordinate<Planet::Sun, Origin::Geocentric, F>&
        geocentricSun) noexcept {
  return RectangularCoordinate<P, Origin::Heliocentric, F>{
      .x = geocentricPlanet.x - geocentricSun.x,
      .y = geocentricPlanet.y - geocentricSun.y,
      .z = geocentricPlanet.z - geocentricSun.z};
}

template <Planet P, Frame F>
  requires OriginShiftablePlanet<P>
inline constexpr RectangularCoordinate<P, Origin::Geocentric, F> toGeocentric(
    const RectangularCoordinate<P, Origin::Heliocentric, F>& heliocentricPlanet,
    const RectangularCoordinate<Planet::Sun, Origin::Geocentric, F>&
        geocentricSun) noexcept {
  return RectangularCoordinate<P, Origin::Geocentric, F>{
      .x = heliocentricPlanet.x + geocentricSun.x,
      .y = heliocentricPlanet.y + geocentricSun.y,
      .z = heliocentricPlanet.z + geocentricSun.z};
}

// -- PRECESSION & PERTURBATION TERMS --

double calculatePrecession(double epochYear, double dayNumber) noexcept;

// Type trait - primary declaration
template <Planet P>
struct PerturbationTraits;

// Type trait - explicit specialisation for Moon
template <>
struct PerturbationTraits<Planet::Moon> {
  static constexpr Planet perturber{Planet::Sun};
  using ResultType =
      SphericalCoordinate<Planet::Moon, Origin::Geocentric, Frame::Ecliptic>;
};

// Type trait - explicit specialisation for Jupiter
template <>
struct PerturbationTraits<Planet::Jupiter> {
  static constexpr Planet perturber{Planet::Saturn};
  using ResultType = SphericalCoordinate<Planet::Jupiter, Origin::Heliocentric,
                                         Frame::Ecliptic>;
};

// Type trait - explicit specialisation for Saturn
template <>
struct PerturbationTraits<Planet::Saturn> {
  static constexpr Planet perturber{Planet::Jupiter};
  using ResultType = SphericalCoordinate<Planet::Saturn, Origin::Heliocentric,
                                         Frame::Ecliptic>;
};

// Pertubation calculation - primary declaration
template <Planet P>
// as of C++20/23, `typename` remains required here because ResultType
// dependents on non-type template parameter `P`, which may be specialised
typename PerturbationTraits<P>::ResultType calculatePerturbation(
    const OrbitalElements<P>& orbitPrimary,
    const OrbitalElements<PerturbationTraits<P>::perturber>&
        orbitPerturber) noexcept;

// Pertubation calculation - explicit specialisation for Moon
template <>
PerturbationTraits<Planet::Moon>::ResultType calculatePerturbation(
    const OrbitalElements<Planet::Moon>& orbitPrimary,
    const OrbitalElements<PerturbationTraits<Planet::Moon>::perturber>&
        orbitPerturber) noexcept;

// Pertubation calculation - explicit specialisation for Jupiter
template <>
PerturbationTraits<Planet::Jupiter>::ResultType calculatePerturbation(
    const OrbitalElements<Planet::Jupiter>& orbitPrimary,
    const OrbitalElements<PerturbationTraits<Planet::Jupiter>::perturber>&
        orbitPerturber) noexcept;

// Pertubation calculation - explicit specialisation for Saturn
template <>
PerturbationTraits<Planet::Saturn>::ResultType calculatePerturbation(
    const OrbitalElements<Planet::Saturn>& orbitPrimary,
    const OrbitalElements<PerturbationTraits<Planet::Saturn>::perturber>&
        orbitPerturber) noexcept;
}  // namespace eph