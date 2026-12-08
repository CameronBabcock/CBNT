# Header-only & ISO C++23 module source installation overlay for vcpkg.
# CBNT builds natively with Visual Studio MSBuild (CBNT.sln); no CMakeLists.txt is used.
set(VCPKG_BUILD_TYPE release)

vcpkg_from_github(
    OUT_SOURCE_PATH SOURCE_PATH
    REPO CameronBabcock/CBNT
    REF "v${VERSION}"
    SHA512 0
    HEAD_REF main
)

file(INSTALL "${SOURCE_PATH}/Include/" DESTINATION "${CURRENT_PACKAGES_DIR}/include/cbnt")
file(INSTALL "${SOURCE_PATH}/Audit/cbnt_audit_summary.json" DESTINATION "${CURRENT_PACKAGES_DIR}/share/${PORT}")
file(INSTALL "${SOURCE_PATH}/Audit/AUDIT_REPORT.md" DESTINATION "${CURRENT_PACKAGES_DIR}/share/${PORT}")
file(INSTALL "${SOURCE_PATH}/NOTICE.md" DESTINATION "${CURRENT_PACKAGES_DIR}/share/${PORT}" RENAME copyright)
