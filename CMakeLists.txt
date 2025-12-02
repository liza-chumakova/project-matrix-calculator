# cmake_minimum_required(VERSION 3.14)
# project(projectCalculator)

# # GoogleTest requires at least C++14
# set(CMAKE_CXX_STANDARD 14)
# set(CMAKE_CXX_STANDARD_REQUIRED ON)

# include(FetchContent)
# FetchContent_Declare(
#   googletest
#   URL /home/lisac/projects/gtest-first/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
# )
# # For Windows: Prevent overriding the parent project's compiler/linker settings
# set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
# FetchContent_MakeAvailable(googletest)

# enable_testing()

# add_executable(
#   calculator
#   src/main.cpp
# )
# target_link_libraries(
#   calculator
#   PRIVATE
#     Matrix
# )

# add_executable(
#   test_calc
#   tests/testVector.cc
#   tests/tests.cc
# )
# target_link_libraries(
#   test_calc
#   GTest::gtest_main
#   TVector
#   MathVector
#   Matrix
#   TriangleMatrix
# )
# add_library(TVector
#     STATIC
#     lib/vector.cpp
# )
# add_library(MathVector
#     STATIC
#     lib/mathVector.cpp
# )
# add_library(Matrix
#     STATIC
#     lib/matrix.cpp
# )
# add_library(TriangleMatrix
#     STATIC
#     lib/triangleMatrix.cpp
# )

# target_include_directories(TVector
#     PUBLIC
#         lib
# )
# target_include_directories(MathVector
#     PUBLIC
#         lib
# )
# target_include_directories(Matrix
#     PUBLIC
#         lib
# )
# target_include_directories(TriangleMatrix
#     PUBLIC
#         lib
# )


# # target_include_directories(
# #   hello_test
# #   PRIVATE
# #     .
# # )

# include(GoogleTest)
# gtest_discover_tests(test_calc)

# указывайте последнюю доступную вам версию CMake

cmake_minimum_required(VERSION 3.14)
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# название проекта
project(Matrix-calculator)

# затем следует список инструкций для подключения проектов из подкаталогов

include(cmake/function.cmake)         # подхватываем функции, реализованные в файле function.cmake
                                      # для простоты мы объединили наборы команд для создания статической библиотеки
								      # и для создания исполняемого проекта в отдельные функции

add_subdirectory(lib)    # подключаем дополнительный CMakeLists.txt из подкаталога с именем lib_easy_example

add_subdirectory(main)                # подключаем дополнительный CMakeLists.txt из подкаталога с именем main

option(BTEST "build test?" ON)        # указываем подключаем ли google-тесты (ON или YES) или нет (OFF или NO)

if(BTEST)                             # если тесты подключены         
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    add_subdirectory("third_party/gtest" EXCLUDE_FROM_ALL)
    enable_testing()
    add_subdirectory(tests)
endif()


