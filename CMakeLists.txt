cmake_minimum_required(VERSION 3.15)
project(DataStructuresAndAlgorithms)

set(CMAKE_CXX_STANDARD 14)

if(MSVC)
    add_compile_options(/utf-8)
elseif(MINGW)
    add_compile_options(
        -finput-charset=UTF-8
        -fexec-charset=UTF-8
        -include
        "${CMAKE_CURRENT_SOURCE_DIR}/ConsoleUtf8.h"
    )
endif()

add_executable(Test Test.cpp)
add_executable(FourInARow FourInARow.cpp)
add_executable(SchoolGuide SchoolGuide.cpp)
add_executable(StudentInformationManagement StudentInformationManagement.cpp)
add_executable(BinaryConversion BinaryConversion.cpp)
add_executable(ParenthesisMatching ParenthesisMatching.cpp)
add_executable(BinarySortTreeOperation BinarySortTreeOperation.cpp)
add_executable(InsertTest InsertTest.c)
add_executable(CppJsonParser CppJsonParser.cpp)
add_executable(InsertNodeAtBeginning InsertNodeAtBeginning.c)
add_executable(InsertNodeAtPosition InsertNodeAtPosition.cpp)
add_executable(ForkFunctionTest ForkFunctionTest.c)
