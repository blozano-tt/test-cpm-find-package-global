# --------------------------------------------------------------------------
# third_party/CMakeLists.txt
#
# This is analogous to the third_party/ directory in tt-umd.
# It pulls in dependencies via CPM.
#
# KEY POINT: FIND_PACKAGE_ARGUMENTS "GLOBAL" is forwarded to find_package()
# when CPM_USE_LOCAL_PACKAGES is ON (or CPM_LOCAL_PACKAGES_ONLY is ON).
# --------------------------------------------------------------------------

# Bootstrap CPM ----------------------------------------------------------
set(CPM_DOWNLOAD_VERSION 0.40.8)
set(CPM_DOWNLOAD_LOCATION "${CMAKE_BINARY_DIR}/cmake/CPM_${CPM_DOWNLOAD_VERSION}.cmake")

if(NOT EXISTS ${CPM_DOWNLOAD_LOCATION})
    message(STATUS "Downloading CPM.cmake v${CPM_DOWNLOAD_VERSION}")
    file(
        DOWNLOAD
        https://github.com/cpm-cmake/CPM.cmake/releases/download/v${CPM_DOWNLOAD_VERSION}/CPM.cmake
        ${CPM_DOWNLOAD_LOCATION}
    )
endif()

include(${CPM_DOWNLOAD_LOCATION})
# -----------------------------------------------------------------------

# -----------------------------------------------------------------------
# Add fmt via CPM.
#
# When CPM_USE_LOCAL_PACKAGES=ON and the system provides fmt,
# CPM will call:
#
#     find_package(fmt <version> GLOBAL QUIET)
#
# The GLOBAL keyword (CMake >= 3.24) promotes the resulting IMPORTED
# targets so they are visible in ALL directory scopes — not just here.
# -----------------------------------------------------------------------
# NOTE: When testing with system packages (CPM_USE_LOCAL_PACKAGES=ON), the
# VERSION here must be <= the system-installed version for find_package to
# succeed.  On Ubuntu 22.04 libfmt-dev is 8.1.1; adjust as needed for your
# distro.  When CPM downloads from source this is the exact version fetched.
CPMAddPackage(
    NAME fmt
    GITHUB_REPOSITORY fmtlib/fmt
    GIT_TAG 8.1.1
    VERSION 8.1.1
    SYSTEM YES
    FIND_PACKAGE_ARGUMENTS "GLOBAL"
)

# ---- Diagnostic output ------------------------------------------------
if(TARGET fmt::fmt)
    get_target_property(_type fmt::fmt TYPE)
    get_target_property(_imported fmt::fmt IMPORTED)
    get_target_property(_global fmt::fmt IMPORTED_GLOBAL)
    message(STATUS "[third_party] fmt::fmt  TYPE=${_type}  IMPORTED=${_imported}  IMPORTED_GLOBAL=${_global}")
else()
    message(WARNING "[third_party] fmt::fmt target does not exist!")
endif()

if(TARGET fmt::fmt-header-only)
    message(STATUS "[third_party] fmt::fmt-header-only target exists")
else()
    message(STATUS "[third_party] fmt::fmt-header-only target does NOT exist")
endif()
