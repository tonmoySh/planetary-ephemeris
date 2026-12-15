#pragma once

#include <utility>

#include "ephemeris.hpp"

namespace eph {

// Holds per planet values (such as orbital elements or coordinates) using a
// template parameterised on Planet
template <template <Planet> class FieldTemplate>
struct PlanetFields {
  FieldTemplate<Planet::Sun> sun{};
  FieldTemplate<Planet::Moon> moon{};
  FieldTemplate<Planet::Mercury> mercury{};
  FieldTemplate<Planet::Venus> venus{};
  FieldTemplate<Planet::Mars> mars{};
  FieldTemplate<Planet::Jupiter> jupiter{};
  FieldTemplate<Planet::Saturn> saturn{};
};

// Populates a PlanetFields instance for each Planet and forwarding args to
// every call
template <template <Planet> class FieldTemplate, typename Func,
          typename... Args>
inline constexpr PlanetFields<FieldTemplate> populatePlanetFields(
    Func&& f, Args&&... args) {
  return PlanetFields<FieldTemplate> {
    .sun = f.template operator()<Planet::Sun>(std::forward<Args>(args)...),
    .moon = f.template operator()<Planet::Moon>(std::forward<Args>(args)...),
    .mercury =
        f.template operator()<Planet::Mercury>(std::forward<Args>(args)...),
    .venus = f.template operator()<Planet::Venus>(std::forward<Args>(args)...),
    .mars = f.template operator()<Planet::Mars>(std::forward<Args>(args)...),
    .jupiter =
        f.template operator()<Planet::Jupiter>(std::forward<Args>(args)...),
    .saturn = f.template operator()<Planet::Saturn>(std::forward<Args>(args)...)
  };
}

// Returns a copy of the field stored in PlanetFields for a Planet P
template <Planet P, template <Planet> class FieldTemplate>
inline constexpr FieldTemplate<P> getField(
    const PlanetFields<FieldTemplate>& planetFields) noexcept {
  if constexpr (P == Planet::Sun) {
    return planetFields.sun;
  }
  if constexpr (P == Planet::Moon) {
    return planetFields.moon;
  }
  if constexpr (P == Planet::Mercury) {
    return planetFields.mercury;
  }
  if constexpr (P == Planet::Venus) {
    return planetFields.venus;
  }
  if constexpr (P == Planet::Mars) {
    return planetFields.mars;
  }
  if constexpr (P == Planet::Jupiter) {
    return planetFields.jupiter;
  }
  if constexpr (P == Planet::Saturn) {
    return planetFields.saturn;
  }
}

// Holds values of type T for each planet
template <typename T = double>
struct PlanetValues {
  T sun{};
  T moon{};
  T mercury{};
  T venus{};
  T mars{};
  T jupiter{};
  T saturn{};
};

// Populates a PlanetValues instance for each Planet and forwarding args to
// every call
template <typename T = double, typename Func, typename... Args>
inline constexpr PlanetValues<T> populatePlanetValues(Func&& f,
                                                      Args&&... args) {
  return PlanetValues<T> {
    .sun = f.template operator()<Planet::Sun>(std::forward<Args>(args)...),
    .moon = f.template operator()<Planet::Moon>(std::forward<Args>(args)...),
    .mercury =
        f.template operator()<Planet::Mercury>(std::forward<Args>(args)...),
    .venus = f.template operator()<Planet::Venus>(std::forward<Args>(args)...),
    .mars = f.template operator()<Planet::Mars>(std::forward<Args>(args)...),
    .jupiter =
        f.template operator()<Planet::Jupiter>(std::forward<Args>(args)...),
    .saturn = f.template operator()<Planet::Saturn>(std::forward<Args>(args)...)
  };
}

// Returns a copy of the value stored in PlanetValues for a Planet P
template <Planet P, typename T>
inline constexpr T getValues(const PlanetValues<T>& planetValues) noexcept {
  if constexpr (P == Planet::Sun) {
    return planetValues.sun;
  }
  if constexpr (P == Planet::Moon) {
    return planetValues.moon;
  }
  if constexpr (P == Planet::Mercury) {
    return planetValues.mercury;
  }
  if constexpr (P == Planet::Venus) {
    return planetValues.venus;
  }
  if constexpr (P == Planet::Mars) {
    return planetValues.mars;
  }
  if constexpr (P == Planet::Jupiter) {
    return planetValues.jupiter;
  }
  if constexpr (P == Planet::Saturn) {
    return planetValues.saturn;
  }
}

// Apply perturbation correction to a rectangular ecliptic coordinate for
// eligible (Planet, Origin) pairs
template <Planet P, Origin O>
concept CorrectablePlanet =
    (P == Planet::Moon && O == Origin::Geocentric)
    || (P == Planet::Jupiter && O == Origin::Heliocentric)
    || (P == Planet::Saturn && O == Origin::Heliocentric);

template <Planet P, Origin O>
  requires CorrectablePlanet<P, O>
inline RectangularCoordinate<P, O, Frame::Ecliptic> correctPerturbationTerms(
    const RectangularCoordinate<P, O, Frame::Ecliptic>& rectEclipticPlanet,
    const OrbitalElements<P>& orbitPlanet,
    const OrbitalElements<PerturbationTraits<P>::perturber>&
        orbitPerturber) noexcept {
  SphericalCoordinate<P, O, Frame::Ecliptic> sphrEclipticPlanet{
      rectEclipticPlanet.toSpherical()};
  SphericalCoordinate<P, O, Frame::Ecliptic> sphrEclipticPerturbationPlanet{
      calculatePerturbation<P>(orbitPlanet, orbitPerturber)};
  RectangularCoordinate<P, O, Frame::Ecliptic> rectEclipticPerturbationPlanet{
      sphrEclipticPerturbationPlanet.toRectangular()};

  return RectangularCoordinate<P, O, Frame::Ecliptic> {
    .x = rectEclipticPlanet.x + rectEclipticPerturbationPlanet.x,
    .y = rectEclipticPlanet.y + rectEclipticPerturbationPlanet.y,
    .z = rectEclipticPlanet.z + rectEclipticPerturbationPlanet.z
  }
}
}  // namespace eph