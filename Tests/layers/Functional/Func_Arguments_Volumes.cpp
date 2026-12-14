/// @file Func_Arguments_Volumes.cpp
/// @brief Relate local volume paths, mount points, allocation units and file metadata.
#include <gtest/gtest.h>
#include <Layers/KernelBaseExports.h>
#include <Layers/Kernel32Exports.h>
#include <TestFixtures.h>
#include <array>
#include <algorithm>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace
{
namespace Base = CbNt::Layers::KernelBase;
namespace Kernel = CbNt::Layers::Kernel32;
using Count = std::uint32_t;

std::string ToAnsi(std::wstring_view input)
{
    if (input.empty())
        return {};
    const int units = static_cast<int>(input.size());
    const int count = ::WideCharToMultiByte(CP_ACP, 0, input.data(), units, nullptr, 0, nullptr, nullptr);
    EXPECT_GT(count, 0);
    if (count <= 0)
        return {};
    std::string encoded(static_cast<std::size_t>(count), '\0');
    EXPECT_EQ(::WideCharToMultiByte(CP_ACP, 0, input.data(), units, encoded.data(), count, nullptr, nullptr), count);
    return encoded;
}

class Func_Arguments_Volumes : public ::testing::Test
{
protected:
    void SetUp() override
    {
        std::array<wchar_t, MAX_PATH + 1> directory{};
        const auto size = ::GetWindowsDirectoryW(directory.data(), MAX_PATH);
        ASSERT_GT(size, 3U);
        ASSERT_LT(size, static_cast<UINT>(MAX_PATH));
        ASSERT_EQ(directory[1], L':');
        ASSERT_EQ(directory[2], L'\\');
        windows.assign(directory.data(), size);
        root.assign(directory.data(), 3);
        rootA.assign({ static_cast<char>(root[0]), ':', '\\' });
        std::array<wchar_t, 64> name{};
        ASSERT_EQ(::GetVolumeNameForVolumeMountPointW(root.c_str(), name.data(), 64), TRUE);
        guid = name.data();
        ASSERT_TRUE(guid.starts_with(L"\\\\?\\Volume{"));
        ASSERT_TRUE(guid.ends_with(L"}\\"));
        ASSERT_EQ(guid.size(), 49U);
        for (const wchar_t ch : guid)
        {
            ASSERT_LT(static_cast<unsigned>(ch), 128U);
            guidA.push_back(static_cast<char>(ch));
        }
        DWORD sizeNeeded = 0;
        ASSERT_EQ(::GetVolumePathNamesForVolumeNameW(guid.c_str(), nullptr, 0, &sizeNeeded), FALSE);
        ASSERT_GE(sizeNeeded, 5U);
        ASSERT_LE(sizeNeeded, 65536U);
        mounts.resize(sizeNeeded);
        DWORD copied = 0;
        ASSERT_EQ(::GetVolumePathNamesForVolumeNameW(guid.c_str(), mounts.data(), sizeNeeded, &copied), TRUE);
        ASSERT_EQ(copied, sizeNeeded);
    }

    std::wstring windows;
    std::wstring mounts;
    std::wstring root;
    std::string rootA;
    std::wstring guid;
    std::string guidA;
};

template <typename Char, typename Query>
void DriveType(const Query& query, const std::basic_string<Char>& root, const DWORD expectedCurrent)
{
    EXPECT_EQ(query(root.c_str()).value(), DRIVE_FIXED);
    EXPECT_EQ(query(nullptr).value(), expectedCurrent);
    const Char absent[] = { Char('?'), Char(':'), Char('\\'), Char{} };
    EXPECT_EQ(query(absent).value(), DRIVE_NO_ROOT_DIR);
}

TEST_F(Func_Arguments_Volumes, DriveTypes)
{
    const auto current = ::GetDriveTypeW(nullptr);
    ASSERT_GE(current, static_cast<UINT>(DRIVE_REMOVABLE));
    ASSERT_LE(current, static_cast<UINT>(DRIVE_RAMDISK));
    DriveType(Base::InvokeGetDriveTypeW, root, current);
    DriveType(Base::InvokeGetDriveTypeA, rootA, current);
    DriveType(Kernel::InvokeGetDriveTypeW, root, current);
    DriveType(Kernel::InvokeGetDriveTypeA, rootA, current);
}

template <typename Char, typename Query>
void DriveStrings(const Query& query, Count mask)
{
    const auto required = query(0U, nullptr).value();
    ASSERT_GT(required, 4U);
    ASSERT_LE(required, 26U * 4U + 1U);
    std::vector<Char> drives(required + 2U, Char('#'));
    EXPECT_EQ(query(1U, drives.data() + 1).value(), required);
    EXPECT_EQ(drives[2], Char('#'));
    ASSERT_EQ(query(required, drives.data() + 1).value(), required - 1U);
    EXPECT_EQ(drives.front(), Char('#'));
    EXPECT_EQ(drives.back(), Char('#'));
    EXPECT_EQ(drives[required], Char{});
    ASSERT_EQ((required - 1U) % 4U, 0U);
    Count rebuilt = 0U;
    for (Count i = 1; i < required; i += 4U)
    {
        ASSERT_GE(drives[i], Char('A'));
        ASSERT_LE(drives[i], Char('Z'));
        EXPECT_EQ(drives[i + 1U], Char(':'));
        EXPECT_EQ(drives[i + 2U], Char('\\'));
        EXPECT_EQ(drives[i + 3U], Char{});
        const auto bit = 1U << static_cast<unsigned>(drives[i] - Char('A'));
        EXPECT_EQ(rebuilt & bit, 0U);
        rebuilt |= bit;
    }
    EXPECT_EQ(rebuilt, mask);
}

TEST_F(Func_Arguments_Volumes, DriveList)
{
    const Count mask = Base::InvokeGetLogicalDrives().value();
    ASSERT_NE(mask, 0U);
    EXPECT_EQ(Kernel::InvokeGetLogicalDrives().value(), mask);
    ASSERT_GE(root[0], L'A');
    ASSERT_LE(root[0], L'Z');
    EXPECT_NE(mask & (1U << static_cast<unsigned>(root[0] - L'A')), 0U);
    DriveStrings<wchar_t>(Base::InvokeGetLogicalDriveStringsW, mask);
    DriveStrings<wchar_t>(Kernel::InvokeGetLogicalDriveStringsW, mask);
    DriveStrings<char>(Kernel::InvokeGetLogicalDriveStringsA, mask);
    EXPECT_EQ(Base::InvokeGetLogicalDrives().value(), mask);
    EXPECT_EQ(Kernel::InvokeGetLogicalDrives().value(), mask);
}

template <typename Char, typename Identify, typename Enumerate, typename Resolve>
void VolumePaths(const Identify& identify, const Enumerate& enumerate, const Resolve& resolve,
                 const std::basic_string<Char>& root, const std::basic_string<Char>& guid,
                 const std::basic_string<Char>& expected, const Count reported)
{
    std::array<Char, 64> name{};
    name.fill(Char('#'));
    ::SetLastError(ERROR_SUCCESS);
    const auto shortName = identify(root.c_str(), name.data(), 2U);
    const auto nameError = ::GetLastError();
    EXPECT_EQ(shortName.value(), FALSE);
    EXPECT_EQ(nameError, ERROR_FILENAME_EXCED_RANGE);
    EXPECT_EQ(name[2], Char('#'));
    const Count nameSize = static_cast<Count>(guid.size()) + 1U;
    ASSERT_EQ(identify(root.c_str(), name.data(), nameSize).value(), TRUE);
    EXPECT_TRUE(std::equal(guid.begin(), guid.end(), name.data()));
    EXPECT_EQ(name[guid.size()], Char{});
    EXPECT_EQ(name[nameSize], Char('#'));

    Count size = 0U;
    ::SetLastError(ERROR_SUCCESS);
    const auto request = enumerate(guid.c_str(), nullptr, 0U, &size);
    const auto requestError = ::GetLastError();
    ASSERT_EQ(request.value(), FALSE);
    EXPECT_EQ(requestError, ERROR_MORE_DATA);
    ASSERT_EQ(size, reported);
    ASSERT_GE(size, 5U);
    ASSERT_LE(size, 65536U);
    std::vector<Char> list(size + 1U, Char('#'));
    Count written = 0U;
    ::SetLastError(ERROR_SUCCESS);
    const auto partial = enumerate(guid.c_str(), list.data(), 1U, &written);
    const auto partialError = ::GetLastError();
    EXPECT_EQ(partial.value(), FALSE);
    EXPECT_EQ(partialError, ERROR_MORE_DATA);
    EXPECT_EQ(written, size);
    EXPECT_EQ(list[1], Char('#'));
    ASSERT_EQ(enumerate(guid.c_str(), list.data(), size, &written).value(), TRUE);
    ASSERT_EQ(written, expected.size());
    ASSERT_LE(written, size);
    EXPECT_TRUE(std::equal(expected.begin(), expected.end(), list.begin()));
    EXPECT_EQ(list[written - 1U], Char{});
    EXPECT_EQ(list[written - 2U], Char{});
    EXPECT_EQ(list.back(), Char('#'));
    const auto end = list.begin() + written - 1U;
    bool found = false;
    for (auto it = list.begin(); it < end;)
    {
        const auto stop = std::find(it, end, Char{});
        ASSERT_NE(stop, end);
        ASSERT_GT(stop, it);
        if (std::equal(it, stop, root.begin(), root.end()))
            found = true;
        it = stop + 1;
    }
    EXPECT_TRUE(found);
    std::array<Char, MAX_PATH + 1U> path{};
    path.fill(Char('#'));
    ::SetLastError(ERROR_SUCCESS);
    const auto small = resolve(root.c_str(), path.data(), 1U);
    const DWORD pathError = ::GetLastError();
    EXPECT_EQ(small.value(), FALSE);
    EXPECT_EQ(pathError, ERROR_FILENAME_EXCED_RANGE);
    EXPECT_EQ(path[1], Char('#'));
    ASSERT_EQ(resolve(root.c_str(), path.data(), 4U).value(), TRUE);
    EXPECT_TRUE(std::equal(root.begin(), root.end(), path.data()));
    EXPECT_EQ(path[3], Char{});
    EXPECT_EQ(path[4], Char('#'));
    std::basic_string<Char> child(root);
    for (const char ch : std::string_view("CBNT_missing_component\\child.txt"))
        child.push_back(static_cast<Char>(ch));
    path.fill(Char('#'));
    ASSERT_EQ(resolve(child.c_str(), path.data(), MAX_PATH).value(), TRUE);
    EXPECT_TRUE(std::equal(root.begin(), root.end(), path.data()));
    EXPECT_EQ(path[3], Char{});
    EXPECT_EQ(path.back(), Char('#'));
}

TEST_F(Func_Arguments_Volumes, MountPoints)
{
    VolumePaths(Base::InvokeGetVolumeNameForVolumeMountPointW, Base::InvokeGetVolumePathNamesForVolumeNameW,
                Base::InvokeGetVolumePathNameW, root, guid, mounts, static_cast<Count>(mounts.size()));
    VolumePaths(Kernel::InvokeGetVolumeNameForVolumeMountPointW, Kernel::InvokeGetVolumePathNamesForVolumeNameW,
                Kernel::InvokeGetVolumePathNameW, root, guid, mounts, static_cast<Count>(mounts.size()));
    // The ANSI sizing path reserves two bytes per UTF-16 unit. On success
    // the length is the actual number of bytes in the converted MULTI_SZ.
    VolumePaths(Kernel::InvokeGetVolumeNameForVolumeMountPointA, Kernel::InvokeGetVolumePathNamesForVolumeNameA,
                Kernel::InvokeGetVolumePathNameA, rootA, guidA, ToAnsi(mounts), static_cast<Count>(mounts.size() * 2U));
}

struct VolumeIdentity final
{
    DWORD serial{}, longestComponent{}, flags{};
    std::array<wchar_t, MAX_PATH + 1U> label{};
    std::array<wchar_t, MAX_PATH + 1U> fileSystem{};
};

template <typename Char, typename Query>
void CheckVolumeInfo(const Query& query, const VolumeIdentity& volume, const std::basic_string<Char>& label,
                     const std::basic_string<Char>& fileSystem)
{
    std::array<Char, MAX_PATH + 1U> name{};
    std::array<Char, MAX_PATH + 1U> format{};
    name.fill(Char('#'));
    format.fill(Char('#'));
    Count serial = 0, component = 0, flags = 0;
    ASSERT_EQ(query(name.data(), MAX_PATH, &serial, &component, &flags, format.data(), MAX_PATH).value(), TRUE);
    EXPECT_EQ(volume.serial, serial);
    EXPECT_EQ(volume.longestComponent, component);
    EXPECT_EQ(volume.flags, flags);
    ASSERT_LT(label.size(), name.size());
    EXPECT_TRUE(std::equal(label.begin(), label.end(), name.begin()));
    EXPECT_EQ(name[label.size()], Char{});
    ASSERT_LT(fileSystem.size(), format.size());
    EXPECT_TRUE(std::equal(fileSystem.begin(), fileSystem.end(), format.begin()));
    EXPECT_EQ(format[fileSystem.size()], Char{});
    EXPECT_EQ(name.back(), Char('#'));
    EXPECT_EQ(format.back(), Char('#'));

    ASSERT_EQ(query(nullptr, 0U, nullptr, nullptr, nullptr, nullptr, 0U).value(), TRUE);
    serial = ~volume.serial;
    ASSERT_EQ(query(nullptr, 0U, &serial, nullptr, nullptr, nullptr, 0U).value(), TRUE);
    EXPECT_EQ(serial, volume.serial);

    ASSERT_GT(fileSystem.size(), 1U);
    format.fill(Char('#'));
    ::SetLastError(ERROR_SUCCESS);
    const auto partial = query(nullptr, 0U, nullptr, nullptr, nullptr, format.data(), 1U);
    const auto error = ::GetLastError();
    EXPECT_EQ(partial.value(), FALSE);
    EXPECT_EQ(error, ERROR_MORE_DATA);
    EXPECT_EQ(format[1], Char('#'));
}

template <typename Char, typename Query>
void CheckByRoot(const Query& query, const std::basic_string<Char>& root, const std::basic_string<Char>& windows,
                 const VolumeIdentity& volume, const std::basic_string<Char>& label,
                 const std::basic_string<Char>& fileSystem)
{
    CheckVolumeInfo([&](auto... args) { return query(root.c_str(), args...); }, volume, label, fileSystem);
    DWORD expected = 0;
    ASSERT_EQ(::GetVolumeInformationW(nullptr, nullptr, 0, &expected, nullptr, nullptr, nullptr, 0), TRUE);
    Count serial = ~expected;
    ASSERT_EQ(query(nullptr, nullptr, 0U, &serial, nullptr, nullptr, nullptr, 0U).value(), TRUE);
    EXPECT_EQ(serial, expected);
    const auto nested = windows + Char('\\');
    ::SetLastError(ERROR_SUCCESS);
    const auto wrong = query(nested.c_str(), nullptr, 0U, &serial, nullptr, nullptr, nullptr, 0U);
    const auto error = ::GetLastError();
    EXPECT_EQ(wrong.value(), FALSE);
    EXPECT_EQ(error, ERROR_DIR_NOT_ROOT);
}

template <typename Query>
void CheckByHandle(const Query& query, HANDLE file, const VolumeIdentity& volume,
                   const std::wstring& label, const std::wstring& fileSystem)
{
    CheckVolumeInfo([&](auto... args) { return query(file, args...); }, volume, label, fileSystem);
    Count serial = 0;
    ::SetLastError(ERROR_SUCCESS);
    const auto missing = query(nullptr, nullptr, 0U, &serial, nullptr, nullptr, nullptr, 0U);
    const auto error = ::GetLastError();
    EXPECT_EQ(missing.value(), FALSE);
    EXPECT_EQ(error, ERROR_INVALID_HANDLE);
}

TEST_F(Func_Arguments_Volumes, VolumeInformation)
{
    VolumeIdentity volume{};
    ASSERT_EQ(::GetVolumeInformationW(root.c_str(), volume.label.data(), MAX_PATH, &volume.serial,
                                    &volume.longestComponent, &volume.flags, volume.fileSystem.data(), MAX_PATH), TRUE);
    const std::wstring label(volume.label.data());
    const std::wstring fileSystem(volume.fileSystem.data());
    ASSERT_FALSE(fileSystem.empty());
    CheckByRoot(Base::InvokeGetVolumeInformationW, root, windows, volume, label, fileSystem);
    CheckByRoot(Kernel::InvokeGetVolumeInformationW, root, windows, volume, label, fileSystem);
    CheckByRoot(Base::InvokeGetVolumeInformationA, rootA, ToAnsi(windows), volume, ToAnsi(label), ToAnsi(fileSystem));
    CheckByRoot(Kernel::InvokeGetVolumeInformationA, rootA, ToAnsi(windows), volume, ToAnsi(label), ToAnsi(fileSystem));

    CbNt::Testing::ScopedWinHandle handle(::CreateFileW(windows.c_str(), FILE_READ_ATTRIBUTES,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, nullptr));
    ASSERT_TRUE(handle.Valid());
    CheckByHandle(Base::InvokeGetVolumeInformationByHandleW, handle.Get(), volume, label, fileSystem);
    CheckByHandle(Kernel::InvokeGetVolumeInformationByHandleW, handle.Get(), volume, label, fileSystem);
}

struct Space final
{
    DWORD sectors{}, sectorBytes{}, freeClusters{}, totalClusters{};
    ULARGE_INTEGER available{}, bytes{}, freeBytes{};
};

void ReadSpace(const wchar_t* directory, Space& result)
{
    ASSERT_EQ(::GetDiskFreeSpaceW(directory, &result.sectors, &result.sectorBytes, &result.freeClusters,
                                 &result.totalClusters), TRUE);
    ASSERT_EQ(::GetDiskFreeSpaceExW(directory, &result.available, &result.bytes, &result.freeBytes), TRUE);
    ASSERT_NE(result.sectors, 0U);
    ASSERT_NE(result.sectorBytes, 0U);
    ASSERT_NE(result.totalClusters, 0U);
    ASSERT_NE(result.bytes.QuadPart, 0ULL);
}

template <typename Char, typename Geometry, typename Bytes>
void Capacity(const Geometry& geometry, const Bytes& bytes, const std::basic_string<Char>& root,
              const Space& system, const Space& current, const std::basic_string<Char>& missing)
{
    auto check = [&](const Char* path, const Space& expected)
    {
        Count sectors = 0, sectorBytes = 0, unused = ~0U, total = 0;
        ASSERT_EQ(geometry(path, &sectors, &sectorBytes, &unused, &total).value(), TRUE);
        EXPECT_EQ(sectors, expected.sectors);
        EXPECT_EQ(sectorBytes, expected.sectorBytes);
        EXPECT_EQ(total, expected.totalClusters);
        EXPECT_LE(unused, total);
        ULARGE_INTEGER available{}, capacity{}, freeBytes{};
        ASSERT_EQ(bytes(path, &available, &capacity, &freeBytes).value(), TRUE);
        EXPECT_EQ(capacity.QuadPart, expected.bytes.QuadPart);
        EXPECT_LE(available.QuadPart, capacity.QuadPart);
        EXPECT_LE(available.QuadPart, freeBytes.QuadPart);
        // Free space can change between calls. Check the measured allocation
        // unit and the exact total separately from volatile free counts.
        const std::uint64_t cluster = static_cast<std::uint64_t>(sectors) * sectorBytes;
        ASSERT_GT(cluster, 0ULL);
        EXPECT_EQ(freeBytes.QuadPart % cluster, 0ULL);
        EXPECT_EQ(available.QuadPart % cluster, 0ULL);
    };
    check(root.c_str(), system);
    check(nullptr, current);
    ULARGE_INTEGER capacity{};
    ASSERT_EQ(bytes(root.c_str(), nullptr, &capacity, nullptr).value(), TRUE);
    EXPECT_EQ(capacity.QuadPart, system.bytes.QuadPart);
    ULARGE_INTEGER freeBytes{};
    ASSERT_EQ(bytes(root.c_str(), nullptr, nullptr, &freeBytes).value(), TRUE);
    EXPECT_EQ(freeBytes.QuadPart % system.sectorBytes, 0ULL);
    Count sectors{}, sectorBytes{}, unused{}, total{};
    ::SetLastError(ERROR_SUCCESS);
    const auto absent = geometry(missing.c_str(), &sectors, &sectorBytes, &unused, &total);
    const auto error = ::GetLastError();
    EXPECT_EQ(absent.value(), FALSE);
    EXPECT_EQ(error, ERROR_PATH_NOT_FOUND);
    ::SetLastError(ERROR_SUCCESS);
    const auto absentEx = bytes(missing.c_str(), nullptr, &capacity, nullptr);
    const auto errorEx = ::GetLastError();
    EXPECT_EQ(absentEx.value(), FALSE);
    EXPECT_EQ(errorEx, ERROR_PATH_NOT_FOUND);
}

TEST_F(Func_Arguments_Volumes, GeometryAndSpace)
{
    CbNt::Testing::ScopedTempDir dir;
    ASSERT_TRUE(dir.Valid());
    const auto missing = dir.ChildPath(L"absent\\nested\\");
    Space system{}, current{};
    ASSERT_NO_FATAL_FAILURE(ReadSpace(root.c_str(), system));
    ASSERT_NO_FATAL_FAILURE(ReadSpace(nullptr, current));
    Capacity(Base::InvokeGetDiskFreeSpaceW, Base::InvokeGetDiskFreeSpaceExW, root, system, current, missing);
    Capacity(Kernel::InvokeGetDiskFreeSpaceW, Kernel::InvokeGetDiskFreeSpaceExW, root, system, current, missing);
    Capacity(Base::InvokeGetDiskFreeSpaceA, Base::InvokeGetDiskFreeSpaceExA, rootA, system, current, ToAnsi(missing));
    Capacity(Kernel::InvokeGetDiskFreeSpaceA, Kernel::InvokeGetDiskFreeSpaceExA, rootA, system, current, ToAnsi(missing));
}

} // namespace
