cmake_minimum_required(VERSION 3.25)
project(UINCampusBourses VERSION 0.1.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_library(uincampus_bourses
    src/PersistanceJson.cpp
    src/ProgrammeBourse.cpp
    src/DemandeBourse.cpp
    src/GestionnaireBourses.cpp
    src/StatistiquesBourses.cpp
)
target_include_directories(uincampus_bourses PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
if(TARGET uincampus_options)
    target_link_libraries(uincampus_bourses PUBLIC uincampus_options)
endif()
if(TARGET uincampus_core)
    target_link_libraries(uincampus_bourses PUBLIC uincampus_core)
endif()
include(CTest)
if(BUILD_TESTING)
    add_executable(test_bourses tests/test_bourses.cpp)
    target_link_libraries(test_bourses PRIVATE uincampus_bourses)
    add_test(NAME test_bourses COMMAND test_bourses)
endif()
