#include "ephemeris.hpp"

#include <cmath>

#include "constants.hpp"
#include "math_helpers.hpp"
#include "units.hpp"

namespace eph {
// Orbital elements - explicit specialisation for Sun
template <>
OrbitalElements<Planet::Sun> getOrbitalElements<Planet::Sun>(
    double dayNumber) noexcept {
  return OrbitalElements<Planet::Sun>{
      .longitudeOfAscendingNode = {0.0},
      .inclination = {0.0},
      .argumentOfPerihelion =
          math::normalise<Degree>(Degree{282.9404 + 4.70935E-5 * dayNumber},
                                  constants::kDegreesPerFullCircle),
      .semiMajorAxis = 1.0,
      .eccentricity = 0.016709 - 1.151E-9 * dayNumber,
      .meanAnomaly =
          math::normalise<Degree>(Degree{356.0470 + 0.9856002585 * dayNumber},
                                  constants::kDegreesPerFullCircle)};
}

// Orbital elements - explicit specialisation for Moon
template <>
OrbitalElements<Planet::Moon> getOrbitalElements<Planet::Moon>(
    double dayNumber) noexcept {
  return OrbitalElements<Planet::Moon>{
      .longitudeOfAscendingNode =
          math::normalise<Degree>(Degree{125.1228 - 0.0529538083 * dayNumber},
                                  constants::kDegreesPerFullCircle),
      .inclination = {5.1454},
      .argumentOfPerihelion =
          math::normalise<Degree>(Degree{318.0634 + 0.1643573223 * dayNumber},
                                  constants::kDegreesPerFullCircle),
      .semiMajorAxis = 60.2666,
      .eccentricity = 0.054900,
      .meanAnomaly =
          math::normalise<Degree>(Degree{115.3654 + 13.0649929509 * dayNumber},
                                  constants::kDegreesPerFullCircle)};
}

// Orbital elements - explicit specialisation for Mercury
template <>
OrbitalElements<Planet::Mercury> getOrbitalElements<Planet::Mercury>(
    double dayNumber) noexcept {
  return OrbitalElements<Planet::Mercury>{
      .longitudeOfAscendingNode =
          math::normalise<Degree>(Degree{48.3313 + 3.24587E-5 * dayNumber},
                                  constants::kDegreesPerFullCircle),
      .inclination =
          math::normalise<Degree>(Degree{7.0047 + 5.00E-8 * dayNumber},
                                  constants::kDegreesPerFullCircle),
      .argumentOfPerihelion =
          math::normalise<Degree>(Degree{29.1241 + 1.01444E-5 * dayNumber},
                                  constants::kDegreesPerFullCircle),
      .semiMajorAxis = 0.387098,
      .eccentricity = 0.205635 + 5.59E-10 * dayNumber,
      .meanAnomaly =
          math::normalise<Degree>(Degree{168.6562 + 4.0923344368 * dayNumber},
                                  constants::kDegreesPerFullCircle)};
}

// Orbital elements - explicit specialisation for Venus
template <>
OrbitalElements<Planet::Venus> getOrbitalElements<Planet::Venus>(
    double dayNumber) noexcept {
  return OrbitalElements<Planet::Venus>{
      .longitudeOfAscendingNode =
          math::normalise<Degree>(Degree{76.6799 + 2.46590E-5 * dayNumber},
                                  constants::kDegreesPerFullCircle),
      .inclination =
          math::normalise<Degree>(Degree{3.3946 + 2.75E-8 * dayNumber},
                                  constants::kDegreesPerFullCircle),
      .argumentOfPerihelion =
          math::normalise<Degree>(Degree{54.8910 + 1.38374E-5 * dayNumber},
                                  constants::kDegreesPerFullCircle),
      .semiMajorAxis = 0.72330,
      .eccentricity = 0.006773 - 1.302E-9 * dayNumber,
      .meanAnomaly =
          math::normalise<Degree>(Degree{48.0052 + 1.6021302244 * dayNumber},
                                  constants::kDegreesPerFullCircle)};
}

// Orbital elements - explicit specialisation for Mars
template <>
OrbitalElements<Planet::Mars> getOrbitalElements<Planet::Mars>(
    double dayNumber) noexcept {
  return OrbitalElements<Planet::Mars>{
      .longitudeOfAscendingNode =
          math::normalise<Degree>(Degree{49.5574 + 2.11081E-5 * dayNumber},
                                  constants::kDegreesPerFullCircle),
      .inclination =
          math::normalise<Degree>(Degree{1.8497 - 1.78E-8 * dayNumber},
                                  constants::kDegreesPerFullCircle),
      .argumentOfPerihelion =
          math::normalise<Degree>(Degree{286.5016 + 2.92961E-5 * dayNumber},
                                  constants::kDegreesPerFullCircle),
      .semiMajorAxis = 1.523688,
      .eccentricity = 0.093405 + 2.516E-9 * dayNumber,
      .meanAnomaly =
          math::normalise<Degree>(Degree{18.6021 + 0.5240207766 * dayNumber},
                                  constants::kDegreesPerFullCircle)};
}

// Orbital elements - explicit specialisation for Jupiter
template <>
OrbitalElements<Planet::Jupiter> getOrbitalElements<Planet::Jupiter>(
    double dayNumber) noexcept {
  return OrbitalElements<Planet::Jupiter>{
      .longitudeOfAscendingNode =
          math::normalise<Degree>(Degree{100.4542 + 2.76854E-5 * dayNumber},
                                  constants::kDegreesPerFullCircle),
      .inclination =
          math::normalise<Degree>(Degree{1.3030 - 1.557E-7 * dayNumber},
                                  constants::kDegreesPerFullCircle),
      .argumentOfPerihelion =
          math::normalise<Degree>(Degree{273.8777 + 1.64505E-5 * dayNumber},
                                  constants::kDegreesPerFullCircle),
      .semiMajorAxis = 5.20256,
      .eccentricity = 0.048498 + 4.469E-9 * dayNumber,
      .meanAnomaly =
          math::normalise<Degree>(Degree{19.8950 + 0.0830853001 * dayNumber},
                                  constants::kDegreesPerFullCircle)};
}

// Orbital elements - explicit specialisation for Saturn
template <>
OrbitalElements<Planet::Saturn> getOrbitalElements<Planet::Saturn>(
    double dayNumber) noexcept {
  return OrbitalElements<Planet::Saturn>{
      .longitudeOfAscendingNode =
          math::normalise<Degree>(Degree{113.6634 + 2.38980E-5 * dayNumber},
                                  constants::kDegreesPerFullCircle),
      .inclination =
          math::normalise<Degree>(Degree{2.4886 - 1.081E-7 * dayNumber},
                                  constants::kDegreesPerFullCircle),
      .argumentOfPerihelion =
          math::normalise<Degree>(Degree{339.3939 + 2.97661E-5 * dayNumber},
                                  constants::kDegreesPerFullCircle),
      .semiMajorAxis = 9.55475,
      .eccentricity = 0.055546 - 9.499E-9 * dayNumber,
      .meanAnomaly =
          math::normalise<Degree>(Degree{316.9670 + 0.0334442282 * dayNumber},
                                  constants::kDegreesPerFullCircle)};
}

// -- ORBITAL & EPHEMERIS CALCULATIONS --

Degree getEclipticObliquity(double dayNumber) noexcept {
  return (math::normalise<Degree>(Degree{23.4393 - 3.563E-7 * dayNumber},
                                  constants::kDegreesPerFullCircle));
}

template <Planet P>
Degree calculateMeanLongitude(const OrbitalElements<P>& orbit) noexcept {
  return (math::normalise<Degree>(
      (orbit.longitudeOfAscendingNode + orbit.argumentOfPerihelion
       + orbit.meanAnomaly),
      constants::kDegreesPerFullCircle));
}

template <Planet P>
Degree calculateFirstOrderEccentricAnomaly(
    const OrbitalElements<P>& orbit) noexcept {
  return (math::normalise<Degree>(
      orbit.meanAnomaly
      + constants::kDegreesPerRadian * orbit.eccentricity
            * math::sind(orbit.meanAnomaly)
            * (1.0 + orbit.eccentricity * math::cosd(orbit.meanAnomaly))));
}

template <Planet P>
Degree calculateEccentricAnomaly(const OrbitalElements<P>& orbit,
                                 double accuracy) noexcept {
  Degree firstOrderEccentricAnomaly{calculateFirstOrderEccentricAnomaly(orbit)};
  Degree eccentricAnomaly{firstOrderEccentricAnomaly};
  double difference{1.0};
  while (difference >= accuracy) {
    eccentricAnomaly = math::normalise<Degree>(
        firstOrderEccentricAnomaly
        - (firstOrderEccentricAnomaly
           - constants::kDegreesPerRadian * orbit.eccentricity
                 * math::sind(firstOrderEccentricAnomaly)
           - orbit.meanAnomaly)
              / (1.0
                 - orbit.eccentricity
                       * math::cosd(firstOrderEccentricAnomaly)));
    difference =
        std::abs((eccentricAnomaly - firstOrderEccentricAnomaly).value);
    firstOrderEccentricAnomaly = eccentricAnomaly;
  }

  return eccentricAnomaly;
}

template <Planet P>
OrbitalPlanePosition<P> calculateOrbitalPlanePosition(
    const OrbitalElements<P>& orbit, Degree eccentricAnomaly) noexcept {
  double xorb{orbit.semiMajorAxis
              * (math::cosd(eccentricAnomaly) - orbit.eccentricity)};
  double yorb{orbit.semiMajorAxis
              * std::sqrt(1.0 - orbit.eccentricity * orbit.eccentricity)
              * math::sind(eccentricAnomaly)};
  return OrbitalPlanePosition<P>{
      .x = xorb,
      .y = yorb,
      .r = std::sqrt(xorb * xorb + yorb * yorb),
      .trueAnomaly = math::atan2d(yorb, xorb)
      // .r = orbit.semiMajorAxis * (1.0 - orbit.eccentricity *
      // math::cosd(eccentricAnomaly)), .trueAnomaly =
      // math::atan2d(std::sqrt(1.0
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

Hour calculateLocalSiderealTime(
    Hour universalTime, Degree terrestrialLongitude,
    const OrbitalElements<Planet::Sun>& orbitSun) noexcept {
  const Hour meanLongitudeSun{
      calculateMeanLongitude<Planet::Sun>(orbitSun).toHour()};
  const Hour gmst0{math::normalise<Hour>(
      (meanLongitudeSun + constants::kHoursPerHalfDay),
      constants::kHoursPerDay)};  // sidereal time at Greenwich Meridian
                                  // at 0:00

  return math::normalise<Hour>(
      (gmst0 + universalTime + terrestrialLongitude.toHour()),
      constants::kHoursPerDay);
}

// Ecliptic longitude of the horizon descendant (west) point
// Ecliptic latitude is 0 degrees by definition
Degree calculateHorizonDescendantLongitude(
    Hour localSiderealTime, Degree eclipticObliquity,
    Degree terrestrialLatitude) noexcept {
  const Degree localSiderealTimeInDeg{localSiderealTime.toDegree()};
  const double numerator{-math::cosd(localSiderealTimeInDeg)};
  const double denominator{
      (math::sind(localSiderealTimeInDeg) * math::cosd(eclipticObliquity))
      + (math::tand(terrestrialLatitude) * math::sind(eclipticObliquity))};
  return math::normalise<Degree>(math::atan2d(numerator, denominator),
                                 constants::kDegreesPerFullCircle);
}

// Ecliptic longitude of the horizon ascendant (east) point
// Ecliptic latitude is 0 degrees by definition
Degree calculateHorizonAscendantLongitude(Hour localSiderealTime,
                                          Degree eclipticObliquity,
                                          Degree terrestrialLatitude) noexcept {
  const Degree horizonDescendantLongitude{calculateHorizonDescendantLongitude(
      localSiderealTime, eclipticObliquity, terrestrialLatitude)};
  return math::normalise<Degree>(
      (horizonDescendantLongitude + constants::kDegreesPerHalfCircle),
      constants::kDegreesPerFullCircle);  // the ascendant (east) and descendant
                                          // (west) points are 180 degrees apart
}

// -- FRAME & ORIGIN TRANSFORMATION --

template <Planet P, Origin O>
RectangularCoordinate<P, O, Frame::Equatorial> toEquatorial(
    const RectangularCoordinate<P, O, Frame::Ecliptic>& eclipticCoordinate,
    Degree eclipticObliquity) noexcept {
  return RectangularCoordinate<P, O, Frame::Equatorial>{
      .x = eclipticCoordinate.x,
      .y = eclipticCoordinate.y * math::cosd(eclipticObliquity)
           - eclipticCoordinate.z * math::sind(eclipticObliquity),
      .z = eclipticCoordinate.y * math::sind(eclipticObliquity)
           + eclipticCoordinate.z * math::cosd(eclipticObliquity)};
}

template <Planet P, Origin O>
RectangularCoordinate<P, O, Frame::Ecliptic> toEcliptic(
    const RectangularCoordinate<P, O, Frame::Equatorial>& equatorialCoordinate,
    Degree eclipticObliquity) noexcept {
  return RectangularCoordinate<P, O, Frame::Ecliptic>{
      .x = equatorialCoordinate.x,
      .y = equatorialCoordinate.y * math::cosd(-eclipticObliquity)
           - equatorialCoordinate.z * math::sind(-eclipticObliquity),
      .z = equatorialCoordinate.y * math::sind(-eclipticObliquity)
           + equatorialCoordinate.z * math::cosd(-eclipticObliquity)};
}

// -- PRECESSION & PERTURBATION TERMS --

Degree calculateLongitudePrecessionOffsetFromEpoch(double epochYear,
                                                   double dayNumber) noexcept {
  return (Degree{3.82394E-5} * (365.2422 * (epochYear - 2000.0) - dayNumber));
}

PerturbationTraits<Planet::Moon>::ResultType calculatePerturbation(
    const OrbitalElements<Planet::Moon>& orbitPrimary,
    const OrbitalElements<PerturbationTraits<Planet::Moon>::perturber>&
        orbitPerturber) noexcept {
  const Degree meanLongitudeMoon{
      calculateMeanLongitude<Planet::Moon>(orbitPrimary)};
  const Degree meanLongitudeSun{
      calculateMeanLongitude<PerturbationTraits<Planet::Moon>::perturber>(
          orbitPerturber)};
  const Degree meanElongationMoon{meanLongitudeMoon - meanLongitudeSun};
  const Degree argumentOfLatitudeMoon{meanLongitudeMoon
                                      - orbitPrimary.longitudeOfAscendingNode};

  // longituidinal perturbation terms in degrees
  const Degree lonTermEvection{
      -1.274 * math::sind(orbitPrimary.meanAnomaly - 2.0 * meanElongationMoon)};
  const Degree lonTermVariation{0.658 * math::sind(2.0 * meanElongationMoon)};
  const Degree lonTermYearlyEquation{-0.186
                                     * math::sind(orbitPerturber.meanAnomaly)};
  const Degree lonTerm3{
      -0.059
      * math::sind(2.0 * orbitPrimary.meanAnomaly - 2.0 * meanElongationMoon)};
  const Degree lonTerm4{-0.057
                        * math::sind(orbitPrimary.meanAnomaly
                                     - 2.0 * meanElongationMoon
                                     + orbitPerturber.meanAnomaly)};
  const Degree lonTerm5{
      0.053 * math::sind(orbitPrimary.meanAnomaly + 2.0 * meanElongationMoon)};
  const Degree lonTerm6{
      0.046
      * math::sind(2.0 * meanElongationMoon - orbitPerturber.meanAnomaly)};
  const Degree lonTerm7{
      0.041
      * math::sind(orbitPrimary.meanAnomaly - orbitPerturber.meanAnomaly)};
  const Degree lonTermParallacticEquation{-0.035
                                          * math::sind(meanElongationMoon)};
  const Degree lonTerm9{
      -0.031
      * math::sind(orbitPrimary.meanAnomaly + orbitPerturber.meanAnomaly)};
  const Degree lonTerm10{
      -0.015
      * math::sind(2.0 * argumentOfLatitudeMoon - 2.0 * meanElongationMoon)};
  const Degree lonTerm11{
      0.011 * math::sind(orbitPrimary.meanAnomaly - 4.0 * meanElongationMoon)};

  // latitudal perturbation terms in degrees
  const Degree latTerm0{
      -0.173 * math::sind(argumentOfLatitudeMoon - 2.0 * meanElongationMoon)};
  const Degree latTerm1{-0.055
                        * math::sind(orbitPrimary.meanAnomaly
                                     - argumentOfLatitudeMoon
                                     - 2.0 * meanElongationMoon)};
  const Degree latTerm2{-0.046
                        * math::sind(orbitPrimary.meanAnomaly
                                     + argumentOfLatitudeMoon
                                     - 2.0 * meanElongationMoon)};
  const Degree latTerm3{
      0.033 * math::sind(argumentOfLatitudeMoon + 2.0 * meanElongationMoon)};
  const Degree latTerm4{
      0.017
      * math::sind(2.0 * orbitPrimary.meanAnomaly + argumentOfLatitudeMoon)};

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
  const Degree helioLonTerm0{-0.332
                             * math::sind(2.0 * orbitPrimary.meanAnomaly
                                          - 5.0 * orbitPerturber.meanAnomaly
                                          - Degree{67.6})};
  const Degree helioLonTerm1{-0.056
                             * math::sind(2.0 * orbitPrimary.meanAnomaly
                                          - 2.0 * orbitPerturber.meanAnomaly
                                          + Degree{21.0})};
  const Degree helioLonTerm2{0.042
                             * math::sind(3.0 * orbitPrimary.meanAnomaly
                                          - 5.0 * orbitPerturber.meanAnomaly
                                          + Degree{21.0})};
  const Degree helioLonTerm3{-0.036
                             * math::sind(orbitPrimary.meanAnomaly
                                          - 2.0 * orbitPerturber.meanAnomaly)};
  const Degree helioLonTerm4{
      0.022
      * math::cosd(orbitPrimary.meanAnomaly - orbitPerturber.meanAnomaly)};
  const Degree helioLonTerm5{0.023
                             * math::sind(2.0 * orbitPrimary.meanAnomaly
                                          - 3.0 * orbitPerturber.meanAnomaly
                                          + Degree{52.0})};
  const Degree helioLonTerm6{-0.016
                             * math::sind(orbitPrimary.meanAnomaly
                                          - 5.0 * orbitPerturber.meanAnomaly
                                          - Degree{69.0})};

  return PerturbationTraits<Planet::Jupiter>::ResultType{
      .r = 0.0,
      .longitude = helioLonTerm0 + helioLonTerm1 + helioLonTerm2 + helioLonTerm3
                   + helioLonTerm4 + helioLonTerm5 + helioLonTerm6,
      .latitude = {0.0}};
}

PerturbationTraits<Planet::Saturn>::ResultType calculatePerturbation(
    const OrbitalElements<Planet::Saturn>& orbitPrimary,
    const OrbitalElements<PerturbationTraits<Planet::Saturn>::perturber>&
        orbitPerturber) noexcept {
  // heliocentric longitudinal perturbation terms in degrees
  const Degree helioLonTerm0{0.812
                             * math::sind(2.0 * orbitPerturber.meanAnomaly
                                          - 5.0 * orbitPrimary.meanAnomaly
                                          - Degree{67.6})};
  const Degree helioLonTerm1{-0.229
                             * math::cosd(2.0 * orbitPerturber.meanAnomaly
                                          - 4.0 * orbitPrimary.meanAnomaly
                                          - Degree{2.0})};
  const Degree helioLonTerm2{0.119
                             * math::sind(orbitPerturber.meanAnomaly
                                          - 2.0 * orbitPrimary.meanAnomaly
                                          - Degree{3.0})};
  const Degree helioLonTerm3{0.046
                             * math::sind(2.0 * orbitPerturber.meanAnomaly
                                          - 6.0 * orbitPrimary.meanAnomaly
                                          - Degree{69.0})};
  const Degree helioLonTerm4{0.014
                             * math::sind(orbitPerturber.meanAnomaly
                                          - 3.0 * orbitPrimary.meanAnomaly
                                          + Degree{32.0})};

  // heliocentric longitudinal perturbation terms in degrees
  const Degree helioLatTerm0{-0.020
                             * math::cosd(2.0 * orbitPerturber.meanAnomaly
                                          - 4.0 * orbitPrimary.meanAnomaly
                                          - Degree{2.0})};
  const Degree helioLatTerm1{0.018
                             * math::sind(2.0 * orbitPerturber.meanAnomaly
                                          - 6.0 * orbitPrimary.meanAnomaly
                                          - Degree{49.0})};

  return PerturbationTraits<Planet::Saturn>::ResultType{
      .r = 0.0,
      .longitude = helioLonTerm0 + helioLonTerm1 + helioLonTerm2 + helioLonTerm3
                   + helioLonTerm4,
      .latitude = helioLatTerm0 + helioLatTerm1};
}
}  // namespace eph
