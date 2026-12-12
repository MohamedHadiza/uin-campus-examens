cmake_minimum_required(VERSION 3.20)
project(uin_campus_examens LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

function(activer_avertissements cible)
    if(MSVC)
        target_compile_options(${cible} PRIVATE /W4)
    else()
        target_compile_options(${cible} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endfunction()

file(GLOB_RECURSE SOURCES_EXAMENS CONFIGURE_DEPENDS
    src/common/*.cpp
    src/domaine/*.cpp
    src/service/*.cpp
    src/interface/*.cpp)

add_library(examens ${SOURCES_EXAMENS})
target_include_directories(examens PUBLIC include)
activer_avertissements(examens)

add_executable(uin-examens src/main.cpp)
target_link_libraries(uin-examens PRIVATE examens)
activer_avertissements(uin-examens)

add_executable(verification tests/verification.cpp)
target_link_libraries(verification PRIVATE examens)
activer_avertissements(verification)
