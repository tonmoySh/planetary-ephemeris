#pragma once

#include <compare>
#include <cstdint>

namespace eph::detail {

// Conversion constants
static constexpr double kDegreesPerHour{15.0};
}  // namespace eph::detail

namespace eph {

enum class Unit : std::uint8_t { Degree, Hour };

// Base unit struct declaring the storage value and handling operator overloads
template <Unit U, typename Derived>
struct BaseUnitStruct {
  double value{};

  // overload operator+ for binary addition (Derived + Derived)
  constexpr Derived operator+(const Derived& rhs) const noexcept {
    return Derived{value + rhs.value};
  }

  // overload operator- for binary subtraction (Derived - Derived)
  constexpr Derived operator-(const Derived& rhs) const noexcept {
    return Derived{value - rhs.value};
  }

  // overload operator- for unary negation (-Derived)
  constexpr Derived operator-() const noexcept { return Derived{-value}; }

  // overload operator* for scalar multiplication (Derived * double)
  constexpr Derived operator*(double scaleRhs) const noexcept {
    return Derived{value * scaleRhs};
  }

  // overload operator/ for scalar division (Derived / double)
  constexpr Derived operator/(double scaleRhs) const noexcept {
    return Derived{value / scaleRhs};
  }

  // no overload of operator* for binary multiplication (Derived * Derived)
  // as it would result in Derived^2 !!

  // overload operator/ for binary division (Derived / Derived)
  // returns dimensional-less quantity
  constexpr double operator/(const Derived& rhs) const noexcept {
    return value / rhs.value;
  }

  // overload operator* for binary scalar multiplication (double * Derived)
  // non-member hidden friend for double * Unit since a member function only
  // takes rhs
  friend constexpr Derived operator*(double scaleLhs,
                                     const Derived& rhs) noexcept {
    return Derived{scaleLhs * rhs.value};
  }

  // overload operator+= for compound addition (Derived += Derived)
  constexpr Derived& operator+=(const Derived& rhs) noexcept {
    value += rhs.value;
    return static_cast<Derived&>(*this);
  }

  // overload operator+= for compound subtraction (Derived -= Derived)
  constexpr Derived& operator-=(const Derived& rhs) noexcept {
    value -= rhs.value;
    return static_cast<Derived&>(*this);
  }

  // default non-member relational (<=>) and equality (==) comparisons for
  // BaseUnitStruct
  friend constexpr auto operator<=>(const BaseUnitStruct&,
                                    const BaseUnitStruct&) = default;
  friend constexpr bool operator==(const BaseUnitStruct&,
                                   const BaseUnitStruct&) = default;
};

// Primary template declaration
template <Unit U>
struct UnitStruct;

// Explicit template specialisation for Unit::Degree
template <>
struct UnitStruct<Unit::Degree>
    : BaseUnitStruct<Unit::Degree, UnitStruct<Unit::Degree>> {
  constexpr UnitStruct<Unit::Hour> toHour() const noexcept;
};

// Explicit template specialisation for Unit::Hour
template <>
struct UnitStruct<Unit::Hour>
    : BaseUnitStruct<Unit::Hour, UnitStruct<Unit::Hour>> {
  constexpr UnitStruct<Unit::Degree> toDegree() const noexcept;
};

constexpr UnitStruct<Unit::Hour> UnitStruct<Unit::Degree>::toHour()
    const noexcept {
  return UnitStruct<Unit::Hour>{value / detail::kDegreesPerHour};
}

constexpr UnitStruct<Unit::Degree> UnitStruct<Unit::Hour>::toDegree()
    const noexcept {
  return UnitStruct<Unit::Degree>{value * detail::kDegreesPerHour};
}

// Type aliases
using Degree = UnitStruct<Unit::Degree>;
using Hour = UnitStruct<Unit::Hour>;
}  // namespace eph