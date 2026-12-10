set(_arch_suffixes)
if(WIN32)
    if(CMAKE_CXX_COMPILER_ARCHITECTURE_ID MATCHES "ARM64")
        set(_arch_suffixes arm64 ARM64)
    elseif(CMAKE_SIZEOF_VOID_P EQUAL 8)
        set(_arch_suffixes amd64)
    else()
        set(_arch_suffixes i386)
    endif()
endif()

find_path(FTD2XX_INCLUDE_DIR ftd2xx.h)
find_library(FTD2XX_LIBRARY NAMES ftd2xx PATH_SUFFIXES ${_arch_suffixes})

include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(FTD2XX
    REQUIRED_VARS FTD2XX_LIBRARY FTD2XX_INCLUDE_DIR)

if(FTD2XX_FOUND AND NOT TARGET FTDI::ftd2xx)
    add_library(FTDI::ftd2xx INTERFACE IMPORTED)
    target_include_directories(FTDI::ftd2xx INTERFACE "${FTD2XX_INCLUDE_DIR}")
    target_link_libraries(FTDI::ftd2xx INTERFACE "${FTD2XX_LIBRARY}")

    # The static library needs its system dependencies too
    if(FTD2XX_LIBRARY MATCHES "\\.a$")
        if(APPLE)
            target_link_libraries(FTDI::ftd2xx INTERFACE
                "-framework CoreFoundation" "-framework IOKit")
        elseif(UNIX)
            find_package(Threads REQUIRED)
            target_link_libraries(FTDI::ftd2xx INTERFACE
                Threads::Threads ${CMAKE_DL_LIBS})
        endif()
    endif()
endif()
