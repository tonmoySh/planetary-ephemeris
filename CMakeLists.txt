cmake_minimum_required(VERSION 3.22)

project(planetary-ephemeris
  VERSION 0.1.0
  DESCRIPTION "C++23 static library for planetary ephemeris calculations"
  LANGUAGES CXX)

# Static library containing the ephemeris implementation
add_library(planetary_ephemeris STATIC
  src/ephemeris.cpp
)

# Public headers
target_include_directories(planetary_ephemeris PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

# Min. C++ standard
target_compile_features(planetary_ephemeris PUBLIC cxx_std_23)
set_target_properties(planetary_ephemeris PROPERTIES CXX_STANDARD_REQUIRED ON)

# Compiler warning flags
if (MSVC)
	target_compile_options(planetary_ephemeris PRIVATE /W4)
else()
  target_compile_options(planetary_ephemeris PRIVATE -Wall -Wextra -Wpedantic)
endif()