cmake_minimum_required(VERSION 3.20)
project(DRT LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG")

add_compile_options(-Wall -Wextra -Wpedantic)

find_package(Threads REQUIRED)

# Biblioteka z całą logiką (src/*.cpp poza main_*.cpp)
file(GLOB DRT_LIB_SOURCES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/src/*.cpp)
list(FILTER DRT_LIB_SOURCES EXCLUDE REGEX ".*/main_[^/]*\\.cpp$")
add_library(drt STATIC ${DRT_LIB_SOURCES})
target_include_directories(drt PUBLIC ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(drt PUBLIC Threads::Threads)
# katalog z danymi (tablice odcięć itp.) – domyślnie <repo>/data
target_compile_definitions(drt PUBLIC DRT_DATA_DIR="${CMAKE_SOURCE_DIR}/data")

# Programy CLI: src/main_<nazwa>.cpp -> drt_<nazwa>
file(GLOB DRT_MAINS CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/src/main_*.cpp)
foreach(m ${DRT_MAINS})
  get_filename_component(n ${m} NAME_WE)
  string(REPLACE "main_" "drt_" exe ${n})
  add_executable(${exe} ${m})
  target_link_libraries(${exe} PRIVATE drt)
endforeach()

# Testy: tests/test_<nazwa>.cpp -> osobny plik wykonywalny + CTest
enable_testing()
file(GLOB DRT_TESTS CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/tests/test_*.cpp)
foreach(t ${DRT_TESTS})
  get_filename_component(n ${t} NAME_WE)
  add_executable(${n} ${t})
  target_include_directories(${n} PRIVATE ${CMAKE_SOURCE_DIR}/tests)
  target_link_libraries(${n} PRIVATE drt)
  add_test(NAME ${n} COMMAND ${n})
  set_tests_properties(${n} PROPERTIES TIMEOUT 3600)
endforeach()
