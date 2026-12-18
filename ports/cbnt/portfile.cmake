# Header-only & ISO C++23 module source installation overlay for vcpkg.
# CBNT builds natively with Visual Studio MSBuild (CBNT.sln); no CMakeLists.txt is used.
# Note: For release publication, pin REF to the tagged commit and set SHA512 to the verified
# GitHub archive hash (use `vcpkg install cbnt --head` for bleeding-edge `main` overlay installs).
set(VCPKG_BUILD_TYPE release)

vcpkg_from_github(
    OUT_SOURCE_PATH SOURCE_PATH
    REPO CameronBabcock/CBNT
    REF "v${VERSION}"
    SHA512 0
    HEAD_REF main
)

# Install headers directly into `${CURRENT_PACKAGES_DIR}/include` so
# `#include <CBNT.h>`, `#include <Native/WindowsNative.h>`, and
# `#include <Layers/WindowsLayers.h>` resolve cleanly without a `cbnt/` prefix.
file(INSTALL "${SOURCE_PATH}/Include/" DESTINATION "${CURRENT_PACKAGES_DIR}/include")
if(EXISTS "${SOURCE_PATH}/Build/CBNT.props")
    file(INSTALL "${SOURCE_PATH}/Build/CBNT.props" DESTINATION "${CURRENT_PACKAGES_DIR}/share/${PORT}")
endif()
if(EXISTS "${SOURCE_PATH}/Build/CBNT.Consume.props")
    file(INSTALL "${SOURCE_PATH}/Build/CBNT.Consume.props" DESTINATION "${CURRENT_PACKAGES_DIR}/share/${PORT}")
endif()
file(INSTALL "${SOURCE_PATH}/Audit/cbnt_audit_summary.json" DESTINATION "${CURRENT_PACKAGES_DIR}/share/${PORT}")
file(INSTALL "${SOURCE_PATH}/Audit/AUDIT_REPORT.md" DESTINATION "${CURRENT_PACKAGES_DIR}/share/${PORT}")
file(INSTALL "${SOURCE_PATH}/NOTICE.md" DESTINATION "${CURRENT_PACKAGES_DIR}/share/${PORT}" RENAME copyright)
