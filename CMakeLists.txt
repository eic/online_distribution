cmake_minimum_required(VERSION 3.14)
project(online_distribution CXX)

# Builds and installs the eventlibraries and pmonitor in one go:
#
#   cmake -S . -B build -DCMAKE_INSTALL_PREFIX=$ONLINE_MAIN
#   cmake --build build -j8
#   cmake --install build
#
# Each of the two can still be built on its own with CMake (from its own
# directory), or with Automake.

add_subdirectory(eventlibraries)
# pmonitor is the ROOT-based part; without ROOT only the eventlibraries are built
find_package(ROOT QUIET)
if(ROOT_FOUND)
  add_subdirectory(pmonitor)
else()
  message(STATUS "ROOT not found - pmonitor is not built")
endif()
