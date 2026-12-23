# lib/libxview/CMakeLists.txt

cmake_minimum_required(VERSION 3.16)

# Canonical per-module source lists from Imake SRCS declarations.
include(${CMAKE_CURRENT_SOURCE_DIR}/sources.cmake)

list(APPEND XVIEW_SOURCES win/win_utf8.c panel/p_utf8.c)
set_source_files_properties(win/win_utf8.c panel/p_utf8.c PROPERTIES COMPILE_OPTIONS "-Wall;-Wextra;-Werror")

add_library(xview SHARED ${XVIEW_SOURCES})
add_library(xview_static STATIC ${XVIEW_SOURCES})

# Historical XView sources rely on tentative definitions being merged
# across translation units. Modern Clang defaults to -fno-common.
if(CMAKE_SYSTEM_NAME STREQUAL "FreeBSD")
    target_compile_options(xview PRIVATE -fcommon)
    target_compile_options(xview_static PRIVATE -fcommon)
endif()



if(CMAKE_SYSTEM_NAME STREQUAL "Linux")

    # Modern Linux uses libtirpc for <rpc/rpc.h>.
    find_path(TIRPC_INCLUDE_DIR
        NAMES rpc/rpc.h
        PATH_SUFFIXES tirpc
    )

    find_library(TIRPC_LIBRARY
        NAMES tirpc
    )

    if(NOT TIRPC_INCLUDE_DIR OR NOT TIRPC_LIBRARY)
        message(FATAL_ERROR
            "libtirpc not found (need rpc/rpc.h and -ltirpc).\n"
            "  Debian/Ubuntu: sudo apt install libtirpc-dev\n"
            "  Fedora/RHEL:   sudo dnf install libtirpc-devel\n"
            "  Arch:          sudo pacman -S libtirpc\n"
        )
    endif()

    message(STATUS "libtirpc include: ${TIRPC_INCLUDE_DIR}")
    message(STATUS "libtirpc library: ${TIRPC_LIBRARY}")

elseif(CMAKE_SYSTEM_NAME STREQUAL "FreeBSD")

    # FreeBSD provides SunRPC in the base system.
    message(STATUS "FreeBSD: using RPC from base system")

endif()


message(STATUS "libtirpc include: ${TIRPC_INCLUDE_DIR}")
message(STATUS "libtirpc library: ${TIRPC_LIBRARY}")

foreach(target xview xview_static)

    if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
        target_compile_definitions(${target}
            PRIVATE
                linux
                __amd64__
                NO_CAST_VATOAV
                _XV_API_BROKEN_64BIT
                _POSIX_C_SOURCE=199309L
                _POSIX_SOURCE
                _XOPEN_SOURCE
                _DEFAULT_SOURCE
                _LARGEFILE_SOURCE
                _FILE_OFFSET_BITS=64
        )

    elseif(CMAKE_SYSTEM_NAME STREQUAL "FreeBSD")
        target_compile_definitions(${target}
            PRIVATE
                NO_CAST_VATOAV
                _XV_API_BROKEN_64BIT
                _LARGEFILE_SOURCE
                _FILE_OFFSET_BITS=64
        )
    endif()

    target_include_directories(${target}
        PUBLIC
            ${PROJECT_SOURCE_DIR}/include
    )

    if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
        target_include_directories(${target}
            PUBLIC
                ${TIRPC_INCLUDE_DIR}
        )
    endif()

endforeach()


target_link_libraries(xview
    PUBLIC
        olgx
        ${X11_LIBRARIES}
        ${X11_Xrandr_LIB}
)

target_link_libraries(xview_static
    PUBLIC
        olgx_static
        ${X11_LIBRARIES}
        ${X11_Xrandr_LIB}
)

if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    target_link_libraries(xview
        PUBLIC
            ${TIRPC_LIBRARY}
    )

    target_link_libraries(xview_static
        PUBLIC
            ${TIRPC_LIBRARY}
    )
endif()


set_target_properties(xview PROPERTIES
    VERSION 1.0.0
    SOVERSION 1
    OUTPUT_NAME xview
)

set_target_properties(xview_static PROPERTIES
    OUTPUT_NAME xview
)

install(TARGETS xview
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
)

install(DIRECTORY ${PROJECT_SOURCE_DIR}/include/xview/
    DESTINATION include/xview COMPONENT Development EXCLUDE_FROM_ALL
)

install(DIRECTORY ${PROJECT_SOURCE_DIR}/include/xview_private/
    DESTINATION include/xview_private COMPONENT Development EXCLUDE_FROM_ALL
)

install(TARGETS xview_static ARCHIVE DESTINATION lib
    COMPONENT Development EXCLUDE_FROM_ALL)
