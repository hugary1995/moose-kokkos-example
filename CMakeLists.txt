cmake_minimum_required(VERSION 3.26)
project(moose-kokkos-example LANGUAGES CXX)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)
FetchContent_Declare(
  Kokkos
  URL https://github.com/kokkos/kokkos/archive/refs/tags/4.5.01.zip
)
FetchContent_MakeAvailable(Kokkos)

add_executable(test
  src/main.cxx
  src/SimpleKernel.cxx
  src/AnotherKernel.cxx
)
target_sources(test
  PUBLIC
  FILE_SET HEADERS
  BASE_DIRS include
  FILES
  include/KernelBase.h
  include/Residual.h
  include/SimpleKernel.h
)
target_link_libraries(test PRIVATE Kokkos::kokkos)
