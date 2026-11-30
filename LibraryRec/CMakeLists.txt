cmake_minimum_required(VERSION 3.25)
project(MyProject LANGUAGES C CXX)

if(DEFINED EXPECTED_CLANG_VERSION)
    if(NOT CMAKE_CXX_COMPILER_ID MATCHES "Clang" OR NOT CMAKE_CXX_COMPILER_VERSION VERSION_EQUAL "${EXPECTED_CLANG_VERSION}")
        message(FATAL_ERROR "Expected Clang ${EXPECTED_CLANG_VERSION}, but found ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")
    endif()
endif()

add_executable(LibraryRec
    LibFuncs.cpp
    Library.cpp
    LibFuncs.h
)