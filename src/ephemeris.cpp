#include "ephemeris.hpp"

#include <cmath>
#include <cstdint>

#include "constants.hpp"
#include "math_helpers.hpp"

namespace eph {
template <Planet P, Origin O>
SphericalCoordinate<P, O, Frame::Ecliptic>
RectangularCoordinate<P, O, Frame::Ecliptic>::toSpherical() const noexcept {
  return SphericalCoordinate<P, O, Frame::Ecliptic>{
      .r = std::sqrt(x * x + y * y + z * z),
      .longitude = math::atan2d(y, x),
      .latitude = math::atan2d(z, std::sqrt(x * x + y * y))};
}

template <Planet P, Origin O>
SphericalCoordinate<P, O, Frame::Equatorial>
RectangularCoordinate<P, O, Frame::Equatorial>::toSpherical() const noexcept {
  return SphericalCoordinate<P, O, Frame::Ecliptic>{
      .r = std::sqrt(x * x + y * y + z * z),
      .rightAscension = math::atan2d(y, x),
      .declination = math::atan2d(z, std::sqrt(x * x + y * y))};
}

template <Planet P, Origin O>
RectangularCoordinate<P, O, Frame::Ecliptic>
SphericalCoordinate<P, O, Frame::Ecliptic>::toRectangular() const noexcept {
  return RectangularCoordinate<P, O, Frame::Ecliptic>{
      .x = r * math::cosd(longitude) * math::cosd(latitude),
      .y = r * math::sind(longitude) * math::cosd(latitude),
      .z = r * math::sind(latitude)};
}

template <Planet P, Origin O>
RectangularCoordinate<P, O, Frame::Equatorial>
SphericalCoordinate<P, O, Frame::Equatorial>::toRectangular() const noexcept {
  return RectangularCoordinate<P, O, Frame::Equatorial>{
      .x = r * math::cosd(rightAscension) * math::cosd(declination),
      .y = r * math::sind(rightAscension) * math::cosd(declination),
      .z = r * math::sind(declination)};
}

// Orbital elements - explicit specialisation for Sun
template <>
OrbitalElements<Planet::Sun> getOrbitalElements<Planet::Sun>(
    double dayNumber) noexcept {
  return OrbitalElements<Planet::Sun>{
      .longitudeOfAscendingNode = 0,
      .inclination = 0,
      .argumentOfPerihelion =
          math::normaliseAngle360(282.9404 + 4.70935E-5 * dayNumber),
      .semiMajorAxis = 1.0,
      .eccentricity = 0.016709 - 1.151E-9 * dayNumber,
      .meanAnomaly =
          math::normaliseAngle360(356.0470 + 0.9856002585 * dayNumber)};
}

// Orbital elements - explicit specialisation for Moon
template <>
OrbitalElements<Planet::Moon> getOrbitalElements<Planet::Moon>(
    double dayNumber) noexcept {
  return OrbitalElements<Planet::Moon>{
      .longitudeOfAscendingNode =
          math::normaliseAngle360(125.1228 - 0.0529538083 * dayNumber),
      .inclination = 5.1454,
      .argumentOfPerihelion =
          math::normaliseAngle360(318.0634 + 0.1643573223 * dayNumber),
      .semiMajorAxis = 60.2666,
      .eccentricity = 0.054900,
      .meanAnomaly =
          math::normaliseAngle360(115.3654 + 13.0649929509 * dayNumber)};
}

// Orbital elements - explicit specialisation for Mercury
template <>
OrbitalElements<Planet::Mercury> getOrbitalElements<Planet::Mercury>(
    double dayNumber) noexcept {
  return OrbitalElements<Planet::Mercury>{
      .longitudeOfAscendingNode =
          math::normaliseAngle360(48.3313 + 3.24587E-5 * dayNumber),
      .inclination = math::normaliseAngle360(7.0047 + 5.00E-8 * dayNumber),
      .argumentOfPerihelion =
          math::normaliseAngle360(29.1241 + 1.01444E-5 * dayNumber),
      .semiMajorAxis = 0.387098,
      .eccentricity = 0.205635 + 5.59E-10 * dayNumber,
      .meanAnomaly =
          math::normaliseAngle360(168.6562 + 4.0923344368 * dayNumber)};
}

// Orbital elements - explicit specialisation for Venus
template <>
OrbitalElements<Planet::Venus> getOrbitalElements<Planet::Venus>(
    double dayNumber) noexcept {
  return OrbitalElements<Planet::Venus>{
      .longitudeOfAscendingNode =
          math::normaliseAngle360(76.6799 + 2.46590E-5 * dayNumber),
      .inclination = math::normaliseAngle360(3.3946 + 2.75E-8 * dayNumber),
      .argumentOfPerihelion =
          math::normaliseAngle360(54.8910 + 1.38374E-5 * dayNumber),
      .semiMajorAxis = 0.72330,
      .eccentricity = 0.006773 - 1.302E-9 * dayNumber,
      .meanAnomaly =
          math::normaliseAngle360(48.0052 + 1.6021302244 * dayNumber)};
}

// Orbital elements - explicit specialisation for Mars
template <>
OrbitalElements<Planet::Mars> getOrbitalElements<Planet::Mars>(
    double dayNumber) noexcept {
  return OrbitalElements<Planet::Mars>{
      .longitudeOfAscendingNode =
          math::normaliseAngle360(49.5574 + 2.11081E-5 * dayNumber),
      .inclination = math::normaliseAngle360(1.8497 - 1.78E-8 * dayNumber),
      .argumentOfPerihelion =
          math::normaliseAngle360(286.5016 + 2.92961E-5 * dayNumber),
      .semiMajorAxis = 1.523688,
      .eccentricity = 0.093405 + 2.516E-9 * dayNumber,
      .meanAnomaly =
          math::normaliseAngle360(18.6021 + 0.5240207766 * dayNumber)};
}

// Orbital elements - explicit specialisation for Jupiter
template <>
OrbitalElements<Planet::Jupiter> getOrbitalElements<Planet::Jupiter>(
    double dayNumber) noexcept {
  return OrbitalElements<Planet::Jupiter>{
      .longitudeOfAscendingNode =
          math::normaliseAngle360(100.4542 + 2.76854E-5 * dayNumber),
      .inclination = math::normaliseAngle360(1.3030 - 1.557E-7 * dayNumber),
      .argumentOfPerihelion =
          math::normaliseAngle360(273.8777 + 1.64505E-5 * dayNumber),
      .semiMajorAxis = 5.20256,
      .eccentricity = 0.048498 + 4.469E-9 * dayNumber,
      .meanAnomaly =
          math::normaliseAngle360(19.8950 + 0.0830853001 * dayNumber)};
}

// Orbital elements - explicit specialisation for Saturn
template <>
OrbitalElements<Planet::Saturn> getOrbitalElements<Planet::Saturn>(
    double dayNumber) noexcept {
  return OrbitalElements<Planet::Saturn>{
      .longitudeOfAscendingNode =
          math::normaliseAngle360(113.6634 + 2.38980E-5 * dayNumber),
      .inclination = math::normaliseAngle360(2.4886 - 1.081E-7 * dayNumber),
      .argumentOfPerihelion =
          math::normaliseAngle360(339.3939 + 2.97661E-5 * dayNumber),
      .semiMajorAxis = 9.55475,
      .eccentricity = 0.055546 - 9.499E-9 * dayNumber,
      .meanAnomaly =
          math::normaliseAngle360(316.9670 + 0.0334442282 * dayNumber)};
}

// -- ORBITAL & EPHEMERIS CALCULATIONS --

double getEclipticObliquity(double dayNumber) noexcept {
  return (math::normaliseAngle360(23.4393 - 3.563E-7 * dayNumber));
}

template <Planet P>
double calculateMeanLongitude(const OrbitalElements<P>& orbit) noexcept {
  return (math::normaliseAngle360(orbit.longitudeOfAscendingNode
                                  + orbit.argumentOfPerihelion
                                  + orbit.meanAnomaly));
}

template <Planet P>
double calculateFirstOrderEccentricAnomaly(
    const OrbitalElements<P>& orbit) noexcept {
  return (math::normaliseAngle360(
      orbit.meanAnomaly
      + (1.0 / math::kRadianPerDegree) * orbit.eccentricity
            * math::sind(orbit.meanAnomaly)
            * (1.0 + orbit.eccentricity * math::cosd(orbit.meanAnomaly))));
}

template <Planet P>
double calculateEccentricAnomaly(const OrbitalElements<P>& orbit,
                                 double accuracy) noexcept {
  double firstOrderEccentricAnomaly{calculateFirstOrderEccentricAnomaly(orbit)};
  double eccentricAnomaly{firstOrderEccentricAnomaly};
  double difference{1.0};
  while (difference >= accuracy) {
    eccentricAnomaly = math::normaliseAngle360(
        firstOrderEccentricAnomaly
        - (firstOrderEccentricAnomaly
           - (1.0 / math::kRadianPerDegree) * orbit.eccentricity
                 * math::sind(firstOrderEccentricAnomaly)
           - orbit.meanAnomaly)
              / (1.0 - orbit.eccentricity * math::cosd(orbit.meanAnomaly)));
    difference = std::abs(eccentricAnomaly - firstOrderEccentricAnomaly);
    firstOrderEccentricAnomaly = eccentricAnomaly;
  }

  return eccentricAnomaly;
}

template <Planet P>
OrbitalPlanePosition<P> calculateOrbitalPlanePosition(
    const OrbitalElements<P>& orbit, double eccentricAnomaly) noexcept {
  double xorb{orbit.semiMajorAxis
              * (math::cosd(eccentricAnomaly) + orbit.eccentricity)};
  double yorb{orbit.semiMajorAxis
              * math::sind(1.0 - orbit.eccentricity * orbit.eccentricity)};
  return OrbitalPlanePosition<P> {
    .x = xorb, .y = yorb, .r = std::sqrt(xorb * xorb + yorb * yorb),
    .trueAnomaly = math::atan2d(yorb, xorb);
    // .r = orbit.semiMajorAxis * (1.0 - orbit.eccentricity *
    // math::cosd(eccentricAnomaly)), .trueAnomaly = math::atan2d(std::sqrt(1.0
    // - orbit.eccentricity * orbit.eccentricity) *
    // math::sind(eccentricAnomaly), math::cosd(eccentricAnomaly) -
    // orbit.eccentricity)
  };
}

template <Planet P, Origin O>
RectangularCoordinate<P, O, Frame::Ecliptic> calculateEclipticCoordinate(
    const OrbitalElements<P>& orbit,
    const OrbitalPlanePosition<P>& orbitalPlane) noexcept {
  return RectangularCoordinate<P, O, Frame::Ecliptic>{
      .x = orbitalPlane.r
           * (math::cosd(orbit.longitudeOfAscendingNode)
                  * math::cosd(orbitalPlane.trueAnomaly
                               + orbit.argumentOfPerihelion)
              - math::sind(orbit.longitudeOfAscendingNode)
                    * math::sind(orbitalPlane.trueAnomaly
                                 + orbit.argumentOfPerihelion)
                    * math::cosd(orbit.inclination)),
      .y = orbitalPlane.r
           * (math::sind(orbit.longitudeOfAscendingNode)
                  * math::cosd(orbitalPlane.trueAnomaly
                               + orbit.argumentOfPerihelion)
              + math::cosd(orbit.longitudeOfAscendingNode)
                    * math::sind(orbitalPlane.trueAnomaly
                                 + orbit.argumentOfPerihelion)
                    * math::cosd(orbit.inclination)),
      .z = orbitalPlane.r
           * math::sind(orbitalPlane.trueAnomaly + orbit.argumentOfPerihelion)
           * math::sind(orbit.inclination)};
}

double calculateSiderealTime(
    double universalTime, double horizonLongitude,
    const OrbitalElements<Planet::Sun>& orbitSun) noexcept {
  const double meanLongitudeSunInHour{
      calculateMeanLongitude<Planet::Sun>(orbitSun)
      / constants::kDegreesPerHour};
  const double gmst0{math::normaliseHour(
      meanLongitudeSunInHour
      + constants::kHoursPerHalfDay)};  // sidereal time at Greenwich Meridian
                                        // at 0:00

  return math::normaliseHour(gmst0 + universalTime
                             + horizonLongitude / constants::kDegreesPerHour);
}

double calculateHorizonAscendantLongitude(double siderealTime,
                                          double eclipticObliquity,
                                          double horizonLatitude) noexcept {
  return math::normaliseAngle360(
      math::atan2d(
          -math::cosd(siderealTime * 15),
          (math::sind(siderealTime * 15) * math::cosd(eclipticObliquity))
              + (math::tand(horizonLatitude) * math::sind(eclipticObliquity)))
      + constants::kDegreesPerPiRadians);
}

// -- FRAME & ORIGIN TRANSFORMATION --

template <Planet P, Origin O>
RectangularCoordinate<P, O, Frame::Equatorial> toEquatorial(
    const RectangularCoordinate<P, O, Frame::Ecliptic>& eclipticCoordinate,
    double eclipticObliquity) noexcept {
  return RectangularCoordinate<P, O, Frame::Equatorial> {
    .x = eclipticCoordinate.x,
    .y = eclipticCoordinate.y * math::cosd(eclipticObliquity)
         - eclipticCoordinate.z * math::sind(eclipticObliquity),
    .z = eclipticCoordinate.y * math::sind(eclipticObliquity)
         + eclipticCoordinate.z * math::cosd(eclipticObliquity)
  }
}

template <Planet P, Origin O>
RectangularCoordinate<P, O, Frame::Ecliptic> toEcliptic(
    const RectangularCoordinate<P, O, Frame::Equatorial>& equatorialCoordinate,
    double eclipticObliquity) noexcept {
  return RectangularCoordinate<P, O, Frame::Ecliptic> {
    .x = equatorialCoordinate.x,
    .y = equatorialCoordinate.y * math::cosd(-eclipticObliquity)
         - equatorialCoordinate.z * math::sind(-eclipticObliquity),
    .z = equatorialCoordinate.y * math::sind(-eclipticObliquity)
         + equatorialCoordinate.z * math::cosd(-eclipticObliquity)
  }
}

// -- PRECESSION & PERTURBATION TERMS --

double calculatePrecession(double epochYear, double dayNumber) noexcept {
  return (3.82394E-5 * (365.2422 * (epochYear - 2000.0) - dayNumber));
}

PerturbationTraits<Planet::Moon>::ResultType calculatePerturbation(
    const OrbitalElements<Planet::Moon>& orbitPrimary,
    const OrbitalElements<PerturbationTraits<Planet::Moon>::perturber>&
        orbitPerturber) noexcept {
  const double meanLongitudeMoon{
      calculateMeanLongitude<Planet::Moon>(orbitPrimary)};
  const double meanLongitudeSun{
      calculateMeanLongitude<PerturbationTraits<Planet::Moon>::perturber>(
          orbitPerturber)};
  const double meanElongationMoon{meanLongitudeMoon - meanLongitudeSun};
  const double argumentOfLatitudeMoon{meanLongitudeMoon
                                      - orbitPrimary.longitudeOfAscendingNode};

  // longituidinal perturbation terms in degrees
  const double lonTermEvection{
      -1.274 * math::sind(orbitPrimary.meanAnomaly - 2 * meanElongationMoon)};
  const double lonTermVariation{0.658 * math::sind(2 * meanElongationMoon)};
  const double lonTermYearlyEquation{-0.186
                                     * math::sind(orbitPerturber.meanAnomaly)};
  const double lonTerm3{
      -0.059
      * math::sind(2 * orbitPrimary.meanAnomaly - 2 * meanElongationMoon)};
  const double lonTerm4{-0.057
                        * math::sind(orbitPrimary.meanAnomaly
                                     - 2 * meanElongationMoon
                                     + orbitPerturber.meanAnomaly)};
  const double lonTerm5{
      0.053 * math::sind(orbitPrimary.meanAnomaly + 2 * meanElongationMoon)};
  const double lonTerm6{
      0.046 * math::sind(2 * meanElongationMoon - orbitPerturber.meanAnomaly)};
  const double lonTerm7{
      0.041
      * math::sind(orbitPrimary.meanAnomaly - orbitPerturber.meanAnomaly)};
  const double lonTermParallacticEquation{-0.035
                                          * math::sind(meanElongationMoon)};
  const double lonTerm9{
      -0.031
      * math::sind(orbitPrimary.meanAnomaly + orbitPerturber.meanAnomaly)};
  const double lonTerm10{
      -0.015 * math::sind(2 * argumentOfLatitudeMoon - 2 * meanElongationMoon)};
  const double lonTerm11{
      0.011 * math::sind(orbitPrimary.meanAnomaly - 4 * meanElongationMoon)};

  // latitudal perturbation terms in degrees
  const double latTerm0{
      -0.173 * math::sind(argumentOfLatitudeMoon - 2.0 * meanElongationMoon)};
  const double latTerm1{-0.055
                        * math::sind(orbitPrimary.meanAnomaly
                                     - argumentOfLatitudeMoon
                                     - 2.0 * meanElongationMoon)};
  const double latTerm2{-0.046
                        * math::sind(orbitPrimary.meanAnomaly
                                     + argumentOfLatitudeMoon
                                     - 2.0 * meanElongationMoon)};
  const double latTerm3{argumentOfLatitudeMoon + 2.0 * meanElongationMoon};
  const double latTerm4{2.0 * orbitPrimary.meanAnomaly + meanElongationMoon};

  return PerturbationTraits<Planet::Moon>::ResultType{
      .r = 0.0,
      .longitude = lonTermEvection + lonTermVariation + lonTermYearlyEquation
                   + lonTerm3 + lonTerm4 + lonTerm5 + lonTerm6 + lonTerm7
                   + lonTermParallacticEquation + lonTerm9 + lonTerm10
                   + lonTerm11,
      .latitude = latTerm0 + latTerm1 + latTerm2 + latTerm3 + latTerm4};
}

PerturbationTraits<Planet::Jupiter>::ResultType calculatePerturbation(
    const OrbitalElements<Planet::Jupiter>& orbitPrimary,
    const OrbitalElements<PerturbationTraits<Planet::Jupiter>::perturber>&
        orbitPerturber) noexcept {
  // heliocentric longitudinal perturbation terms in degrees
  const double helioLonTerm0{-0.332
                             * math::sind(2.0 * orbitPrimary.meanAnomaly
                                          - 5.0 * orbitPerturber.meanAnomaly
                                          - 67.6)};
  const double helioLonTerm1{-0.056
                             * math::sind(2.0 * orbitPrimary.meanAnomaly
                                          - 2.0 * orbitPerturber.meanAnomaly
                                          + 21.0)};
  const double helioLonTerm2{0.042
                             * math::sind(3.0 * orbitPrimary.meanAnomaly
                                          - 5.0 * orbitPerturber.meanAnomaly
                                          + 21.0)};
  const double helioLonTerm3{-0.036
                             * math::sind(orbitPrimary.meanAnomaly
                                          - 2.0 * orbitPerturber.meanAnomaly)};
  const double helioLonTerm4{
      0.022
      * math::cosd(orbitPrimary.meanAnomaly - orbitPerturber.meanAnomaly)};
  const double helioLonTerm5{0.023
                             * math::sind(2.0 * orbitPrimary.meanAnomaly
                                          - 3.0 * orbitPerturber.meanAnomaly
                                          + 52.0)};
  const double helioLonTerm6{-0.016
                             * math::sind(orbitPrimary.meanAnomaly
                                          - 5.0 * orbitPerturber.meanAnomaly
                                          - 69.0)};

  return PerturbationTraits<Planet::Jupiter>::ResultType{
      .r = 0.0,
      .longitude = helioLonTerm0 + helioLonTerm1 + helioLonTerm2 + helioLonTerm3
                   + helioLonTerm4 + helioLonTerm5 + helioLonTerm6,
      .latitude = 0.0};
}

PerturbationTraits<Planet::Saturn>::ResultType calculatePerturbation(
    const OrbitalElements<Planet::Saturn>& orbitPrimary,
    const OrbitalElements<PerturbationTraits<Planet::Saturn>::perturber>&
        orbitPerturber) noexcept {
  // heliocentric longitudinal perturbation terms in degrees
  const double helioLonTerm0{0.812
                             * math::sind(2.0 * orbitPerturber.meanAnomaly
                                          - 5.0 * orbitPrimary.meanAnomaly
                                          - 67.6)};
  const double helioLonTerm1{-0.229
                             * math::cosd(2.0 * orbitPerturber.meanAnomaly
                                          - 4.0 * orbitPrimary.meanAnomaly
                                          - 2.0)};
  const double helioLonTerm2{0.119
                             * math::sind(orbitPerturber.meanAnomaly
                                          - 2.0 * orbitPrimary.meanAnomaly
                                          - 3.0)};
  const double helioLonTerm3{0.046
                             * math::sind(2.0 * orbitPerturber.meanAnomaly
                                          - 6.0 * orbitPrimary.meanAnomaly
                                          - 69.0)};
  const double helioLonTerm4{0.014
                             * math::sind(orbitPerturber.meanAnomaly
                                          - 3.0 * orbitPrimary.meanAnomaly
                                          + 32.0)};

  // heliocentric longitudinal perturbation terms in degrees
  const double helioLatTerm0{-0.020
                             * math::cosd(2.0 * orbitPerturber.meanAnomaly
                                          - 4.0 * orbitPrimary.meanAnomaly
                                          - 2.0)};
  const double helioLatTerm1{0.018
                             * math::sind(2.0 * orbitPerturber.meanAnomaly
                                          - 6.0 * orbitPrimary.meanAnomaly
                                          - 49.0)};

  return PerturbationTraits<Planet::Saturn>::ResultType{
      .r = 0.0,
      .longitude = helioLonTerm0 + helioLonTerm1 + helioLonTerm2 + helioLonTerm3
                   + helioLonTerm4,
      .latitude = helioLatTerm0 + helioLatTerm1};
}
}  // namespace eph
