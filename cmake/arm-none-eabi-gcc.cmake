set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
set(CMAKE_TRY_COMPILE_PLATFORM_VARIABLES
    ARM_GCC_ROOT
    ARM_GCC_EXECUTABLE
    ARM_OBJCOPY_EXECUTABLE
    ARM_SIZE_EXECUTABLE
    ARM_GDB_EXECUTABLE
    ARM_GDB_PATH
    ARM_GCC_MIN_VERSION
    ARM_GDB_MIN_VERSION
)

set(ARM_GCC_MIN_VERSION "10.3" CACHE STRING "Minimum supported Arm GCC version")
set(ARM_GDB_MIN_VERSION "9" CACHE STRING "Minimum supported Arm GDB version")

set(_arm_tool_hints)
foreach(_root IN ITEMS "${ARM_GCC_ROOT}" "$ENV{ARM_GCC_ROOT}")
    if(NOT "${_root}" STREQUAL "")
        file(TO_CMAKE_PATH "${_root}" _normalized_root)
        list(APPEND _arm_tool_hints "${_normalized_root}")
    endif()
endforeach()

foreach(_gdb_candidate IN ITEMS "${ARM_GDB_PATH}" "$ENV{ARM_GDB_PATH}")
    if(NOT "${_gdb_candidate}" STREQUAL "" AND EXISTS "${_gdb_candidate}")
        set(ARM_GDB_EXECUTABLE "${_gdb_candidate}" CACHE FILEPATH "Arm GNU debugger" FORCE)
        break()
    endif()
endforeach()

if(WIN32)
    file(GLOB _renesas_tool_roots LIST_DIRECTORIES TRUE
        "C:/Renesas/Synergy/e2studio_*/toolchains/gcc_arm/*/bin"
    )
    list(SORT _renesas_tool_roots COMPARE NATURAL ORDER DESCENDING)
    list(APPEND _arm_tool_hints ${_renesas_tool_roots})
endif()

find_program(ARM_GCC_EXECUTABLE
    NAMES arm-none-eabi-gcc arm-none-eabi-gcc.exe
    HINTS ${_arm_tool_hints}
    DOC "Arm GNU C compiler"
)
find_program(ARM_OBJCOPY_EXECUTABLE
    NAMES arm-none-eabi-objcopy arm-none-eabi-objcopy.exe
    HINTS ${_arm_tool_hints}
    DOC "Arm GNU objcopy"
)
find_program(ARM_SIZE_EXECUTABLE
    NAMES arm-none-eabi-size arm-none-eabi-size.exe
    HINTS ${_arm_tool_hints}
    DOC "Arm GNU size"
)
find_program(ARM_GDB_EXECUTABLE
    NAMES arm-none-eabi-gdb arm-none-eabi-gdb.exe
    HINTS ${_arm_tool_hints}
    DOC "Arm GNU debugger"
)

foreach(_tool IN ITEMS ARM_GCC_EXECUTABLE ARM_OBJCOPY_EXECUTABLE ARM_SIZE_EXECUTABLE ARM_GDB_EXECUTABLE)
    if(NOT ${_tool})
        message(FATAL_ERROR
            "${_tool} was not found. Set ARM_GCC_ROOT to the toolchain bin directory, "
            "set ARM_GDB_PATH to the GDB executable if separate, or add the Arm tools to PATH.")
    endif()
endforeach()

execute_process(
    COMMAND "${ARM_GCC_EXECUTABLE}" -dumpfullversion -dumpversion
    OUTPUT_VARIABLE _arm_gcc_version
    OUTPUT_STRIP_TRAILING_WHITESPACE
    RESULT_VARIABLE _arm_gcc_result
)
if(NOT _arm_gcc_result EQUAL 0 OR _arm_gcc_version VERSION_LESS ARM_GCC_MIN_VERSION)
    message(FATAL_ERROR "Arm GCC >= ${ARM_GCC_MIN_VERSION} is required; found '${_arm_gcc_version}'.")
endif()

if(WIN32 AND DEFINED ENV{USERPROFILE} AND NOT DEFINED ENV{HOME})
    execute_process(
        COMMAND "${CMAKE_COMMAND}" -E env "HOME=$ENV{USERPROFILE}" "${ARM_GDB_EXECUTABLE}" --version
        OUTPUT_VARIABLE _arm_gdb_version_output
        OUTPUT_STRIP_TRAILING_WHITESPACE
        RESULT_VARIABLE _arm_gdb_result
    )
else()
    execute_process(
        COMMAND "${ARM_GDB_EXECUTABLE}" --version
        OUTPUT_VARIABLE _arm_gdb_version_output
        OUTPUT_STRIP_TRAILING_WHITESPACE
        RESULT_VARIABLE _arm_gdb_result
    )
endif()
string(REGEX MATCH "\\) ([0-9]+)\\.([0-9]+)(\\.[0-9]+)?" _arm_gdb_match "${_arm_gdb_version_output}")
if(NOT _arm_gdb_match)
    string(REGEX MATCH "([0-9]+)\\.([0-9]+)(\\.[0-9]+)?" _arm_gdb_match "${_arm_gdb_version_output}")
endif()
set(_arm_gdb_major "${CMAKE_MATCH_1}")
set(_arm_gdb_version "${CMAKE_MATCH_1}.${CMAKE_MATCH_2}${CMAKE_MATCH_3}")
if(NOT _arm_gdb_result EQUAL 0 OR NOT _arm_gdb_major OR _arm_gdb_major LESS ARM_GDB_MIN_VERSION)
    message(FATAL_ERROR "Arm GDB major version >= ${ARM_GDB_MIN_VERSION} is required; found '${_arm_gdb_version}'.")
endif()

set(CMAKE_C_COMPILER "${ARM_GCC_EXECUTABLE}" CACHE FILEPATH "Arm C compiler" FORCE)
set(CMAKE_OBJCOPY "${ARM_OBJCOPY_EXECUTABLE}" CACHE FILEPATH "Arm objcopy" FORCE)
set(CMAKE_SIZE "${ARM_SIZE_EXECUTABLE}" CACHE FILEPATH "Arm size" FORCE)
set(ARM_GDB_PATH "${ARM_GDB_EXECUTABLE}" CACHE FILEPATH "Arm GDB executable" FORCE)

message(STATUS "Arm GCC ${_arm_gcc_version}: ${ARM_GCC_EXECUTABLE}")
message(STATUS "Arm GDB ${_arm_gdb_version}: ${ARM_GDB_EXECUTABLE}")