set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
cmake_minimum_required(VERSION 3.15)

# ─── Project Configuration ───
if(NOT POC_NAME)
    set(POC_NAME "poc")
endif()

# PROJECT_TYPE can be: ELF, SO, LOADER
if(NOT PROJECT_TYPE)
    set(PROJECT_TYPE "ELF")
endif()
string(TOUPPER ${PROJECT_TYPE} PROJECT_TYPE)

# Detect Architecture
if(NOT ARCH)
    set(ARCH "x64")
endif()

# ─── Architecture Flags ───
if(ARCH STREQUAL "x64")
    set(ARCH_FLAGS "-m64")
    set(NASM_FLAGS "-felf64")
    set(BIN_ARCH "x64")
elseif(ARCH STREQUAL "x86")
    set(ARCH_FLAGS "-m32")
    set(NASM_FLAGS "-felf32")
    set(BIN_ARCH "x86")
endif()

project(${POC_NAME} LANGUAGES C CXX ASM_NASM)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ─── Output Infrastructure ───
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_SOURCE_DIR}/bin/${BIN_ARCH}/${CMAKE_BUILD_TYPE}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${PROJECT_SOURCE_DIR}/bin/${BIN_ARCH}/${CMAKE_BUILD_TYPE}")

# ─── Source Discovery ───
file(GLOB COMMON_SOURCES src/common/*.cpp)

if(PROJECT_TYPE STREQUAL "ELF")
    set(TARGET_SOURCES src/elf/main.cpp)
    set(TARGET_KIND "EXECUTABLE")
    set(ACTUAL_NAME ${POC_NAME})
elseif(PROJECT_TYPE STREQUAL "SO")
    set(TARGET_SOURCES src/so/somain.cpp)
    set(TARGET_KIND "LIBRARY_SHARED")
    set(ACTUAL_NAME ${POC_NAME})
elseif(PROJECT_TYPE STREQUAL "LOADER")
    set(TARGET_SOURCES src/loader/main.cpp)
    set(TARGET_KIND "EXECUTABLE")
    set(ACTUAL_NAME "loader")
endif()

file(GLOB ASM_FILES asm/*.asm)

# ─── Target Definition ───
if(TARGET_KIND STREQUAL "EXECUTABLE")
    add_executable(${ACTUAL_NAME} ${TARGET_SOURCES} ${COMMON_SOURCES} ${ASM_FILES})
else()
    add_library(${ACTUAL_NAME} SHARED ${TARGET_SOURCES} ${COMMON_SOURCES} ${ASM_FILES})
    set_target_properties(${ACTUAL_NAME} PROPERTIES POSITION_INDEPENDENT_CODE ON)
endif()

# ─── Compiler & Linker Settings ───
target_compile_options(${ACTUAL_NAME} PRIVATE 
    $<$<OR:$<COMPILE_LANGUAGE:C>,$<COMPILE_LANGUAGE:CXX>>:${ARCH_FLAGS} -Wall -Wextra -Wno-unused-parameter>
)
target_link_options(${ACTUAL_NAME} PRIVATE ${ARCH_FLAGS})
set_target_properties(${ACTUAL_NAME} PROPERTIES ASM_NASM_FLAGS "${NASM_FLAGS}")

target_link_libraries(${ACTUAL_NAME} PRIVATE dl pthread)
target_include_directories(${ACTUAL_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
