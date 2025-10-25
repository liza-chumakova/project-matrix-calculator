cmake_minimum_required(VERSION 3.14)
project(projectCalculator)

# GoogleTest requires at least C++14
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL /home/lisac/projects/gtest-first/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(
  calculator
  src/main.cpp
)
target_link_libraries(
  calculator
  PRIVATE
    Matrix
)

add_executable(
  test_calc
  tests/testVector.cc
  tests/tests.cc
)
target_link_libraries(
  test_calc
  GTest::gtest_main
  TVector
  MathVector
  Matrix
  TriangleMatrix
)
add_library(TVector
    STATIC
    lib/vector.cpp
)
add_library(MathVector
    STATIC
    lib/mathVector.cpp
)
add_library(Matrix
    STATIC
    lib/matrix.cpp
)
add_library(TriangleMatrix
    STATIC
    lib/triangleMatrix.cpp
)

target_include_directories(TVector
    PUBLIC
        lib
)
target_include_directories(MathVector
    PUBLIC
        lib
)
target_include_directories(Matrix
    PUBLIC
        lib
)
target_include_directories(TriangleMatrix
    PUBLIC
        lib
)


# target_include_directories(
#   hello_test
#   PRIVATE
#     .
# )

include(GoogleTest)
gtest_discover_tests(test_calc)