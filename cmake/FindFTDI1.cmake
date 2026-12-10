# cmake/FindFTDI1.cmake
find_package(PkgConfig QUIET)
if(PkgConfig_FOUND)
    pkg_check_modules(PC_FTDI1 QUIET IMPORTED_TARGET libftdi1)
endif()

# Fallback for systems without pkg-config (typically Windows)
find_path(FTDI1_INCLUDE_DIR ftdi.h
    HINTS ${PC_FTDI1_INCLUDE_DIRS}
    PATH_SUFFIXES libftdi1)
find_library(FTDI1_LIBRARY NAMES ftdi1 libftdi1
    HINTS ${PC_FTDI1_LIBRARY_DIRS})

include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(FTDI1
    REQUIRED_VARS FTDI1_LIBRARY FTDI1_INCLUDE_DIR)

if(FTDI1_FOUND AND NOT TARGET FTDI::ftdi1)
    add_library(FTDI::ftdi1 INTERFACE IMPORTED)
    if(TARGET PkgConfig::PC_FTDI1)
        target_link_libraries(FTDI::ftdi1 INTERFACE PkgConfig::PC_FTDI1)
    else()
        target_include_directories(FTDI::ftdi1 INTERFACE "${FTDI1_INCLUDE_DIR}")
        target_link_libraries(FTDI::ftdi1 INTERFACE "${FTDI1_LIBRARY}")
    endif()
endif()
