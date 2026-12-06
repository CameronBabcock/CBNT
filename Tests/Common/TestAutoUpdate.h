#pragma once

/// @file TestAutoUpdate.h
/// @brief Shared clean-room C++23 utility for opt-in in-place Google Test contract table
///        auto-updating (`--update-tests`, `--update-baselines`, `--update-dry-run`).
/// @note Strict by default: never modifies source files unless explicitly requested via CLI
///       flag or `CBNT_UPDATE_TESTS=1`.

#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <format>
#include <fstream>
#include <optional>
#include <string>
#include <string_view>
#include <system_error>
#include <vector>

namespace CbNt::TestSupport
{
/// @brief Single column mutation applied to a one-line C++ aggregate descriptor row.
struct RowColumnPatch
{
    std::size_t columnIndex{ 0U };
    std::string fieldName{};
    std::string newLiteral{};
};

/// @brief Match key + column patches targeting one aggregate literal line in a generated `.cpp` file.
struct RowPatchRequest
{
    std::size_t keyCol0{ 0U };
    std::string keyVal0{};
    std::optional<std::size_t> keyCol1{};
    std::string keyVal1{};
    std::optional<std::size_t> keyCol2{};
    std::string keyVal2{};
    std::vector<RowColumnPatch> patches{};
};

/// @brief Summary counters returned after patching a single `.cpp` descriptor table file.
struct FilePatchSummary
{
    std::size_t rowsMatched{ 0U };
    std::size_t fieldsChanged{ 0U };
    bool fileWritten{ false };
    bool ioError{ false };
};

/// @brief Checks whether `CBNT_UPDATE_TESTS` is set to a truthy value.
[[nodiscard]] inline bool IsAutoUpdateEnvEnabled() noexcept
{
    const auto checkVar = [](const char* const name) noexcept -> bool
    {
        char* raw = nullptr;
        std::size_t len = 0U;
        if (_dupenv_s(&raw, &len, name) != 0 || raw == nullptr)
        {
            return false;
        }
        const std::string_view sv{ raw };
        const bool truthy = (sv == "1" || sv == "true" || sv == "TRUE" || sv == "yes" || sv == "YES");
        std::free(raw);
        return truthy;
    };
    return checkVar("CBNT_UPDATE_TESTS");
}

/// @brief Walks upward from `startDir` (and current working directory) to locate `relSubdir/sentinelFile`.
[[nodiscard]] inline std::filesystem::path DiscoverTestsDirectory(
    const std::string_view explicitPath,
    const std::string_view argv0,
    const std::string_view relSubdir,
    const std::string_view sentinelFile)
{
    std::error_code ec{};
    if (!explicitPath.empty())
    {
        const std::filesystem::path p{ explicitPath };
        if (std::filesystem::exists(p / sentinelFile, ec))
        {
            return p;
        }
        if (std::filesystem::exists(p / relSubdir / sentinelFile, ec))
        {
            return p / relSubdir;
        }
        return p;
    }

    std::vector<std::filesystem::path> roots{};
    const auto cwd = std::filesystem::current_path(ec);
    if (!ec && !cwd.empty())
    {
        roots.push_back(cwd);
    }
    if (!argv0.empty())
    {
        const auto exePath = std::filesystem::weakly_canonical(std::filesystem::path{ argv0 }, ec);
        if (!ec && exePath.has_parent_path())
        {
            roots.push_back(exePath.parent_path());
        }
    }

    for (const auto& start : roots)
    {
        std::filesystem::path cur = start;
        for (int depth = 0; depth < 8; ++depth)
        {
            const auto direct = cur / sentinelFile;
            if (std::filesystem::exists(direct, ec))
            {
                return cur;
            }
            const auto nested = cur / relSubdir / sentinelFile;
            if (std::filesystem::exists(nested, ec))
            {
                return cur / relSubdir;
            }
            if (!cur.has_parent_path() || cur.parent_path() == cur)
            {
                break;
            }
            cur = cur.parent_path();
        }
    }
    return {};
}

/// @brief Splits the interior of a C++ `{ ... }` initializer row on top-level commas.
[[nodiscard]] inline std::vector<std::string_view> SplitTopLevelColumns(const std::string_view inner)
{
    std::vector<std::string_view> cols{};
    int depth = 0;
    bool inStr = false;
    bool esc = false;
    std::size_t start = 0U;

    for (std::size_t i = 0U; i < inner.size(); ++i)
    {
        const char ch = inner[i];
        if (inStr)
        {
            if (esc)
            {
                esc = false;
            }
            else if (ch == '\\')
            {
                esc = true;
            }
            else if (ch == '"')
            {
                inStr = false;
            }
            continue;
        }
        if (ch == '"')
        {
            inStr = true;
        }
        else if (ch == '{' || ch == '(' || ch == '[')
        {
            ++depth;
        }
        else if (ch == '}' || ch == ')' || ch == ']')
        {
            if (depth > 0)
            {
                --depth;
            }
        }
        else if (ch == ',' && depth == 0)
        {
            cols.push_back(inner.substr(start, i - start));
            start = i + 1U;
        }
    }
    cols.push_back(inner.substr(start));
    return cols;
}

/// @brief Trims ASCII spaces/tabs from both ends of a token.
[[nodiscard]] inline std::string_view TrimAscii(std::string_view sv) noexcept
{
    while (!sv.empty() && (sv.front() == ' ' || sv.front() == '\t'))
    {
        sv.remove_prefix(1U);
    }
    while (!sv.empty() && (sv.back() == ' ' || sv.back() == '\t'))
    {
        sv.remove_suffix(1U);
    }
    return sv;
}

/// @brief Unquotes a simple C string literal token if enclosed in double quotes.
[[nodiscard]] inline std::string_view UnquoteSimple(const std::string_view tok) noexcept
{
    const std::string_view t = TrimAscii(tok);
    if (t.size() >= 2U && t.front() == '"' && t.back() == '"')
    {
        return t.substr(1U, t.size() - 2U);
    }
    return t;
}

/// @brief Atomically patches matching one-line C++ descriptor rows inside `filePath`,
///        preserving exact original EOL (`\r\n` or `\n`) and formatting whitespace.
[[nodiscard]] inline FilePatchSummary ApplyRowPatchesToCppFile(
    const std::filesystem::path& filePath,
    const std::vector<RowPatchRequest>& requests,
    const bool dryRun)
{
    FilePatchSummary summary{};
    if (requests.empty())
    {
        return summary;
    }

    std::ifstream ifs{ filePath, std::ios::binary };
    if (!ifs.is_open())
    {
        std::fprintf(stderr, "[AutoUpdate] Unable to open file: %s\n", filePath.string().c_str());
        summary.ioError = true;
        return summary;
    }
    const std::string raw{ std::istreambuf_iterator<char>{ ifs }, std::istreambuf_iterator<char>{} };
    ifs.close();

    const bool hasCrlf = (raw.find("\r\n") != std::string::npos);
    const std::string_view eol = hasCrlf ? "\r\n" : "\n";

    std::vector<std::string> lines{};
    lines.reserve(4096U);
    std::size_t pos = 0U;
    while (pos < raw.size())
    {
        const std::size_t nl = raw.find('\n', pos);
        if (nl == std::string::npos)
        {
            std::string ln = raw.substr(pos);
            if (!ln.empty() && ln.back() == '\r')
            {
                ln.pop_back();
            }
            lines.push_back(std::move(ln));
            break;
        }
        std::size_t end = nl;
        if (end > pos && raw[end - 1U] == '\r')
        {
            --end;
        }
        lines.push_back(raw.substr(pos, end - pos));
        pos = nl + 1U;
    }
    const bool trailingNewline = !raw.empty() && raw.back() == '\n';
    const std::string baseName = filePath.filename().string();

    for (std::size_t li = 0U; li < lines.size(); ++li)
    {
        const std::string& ln = lines[li];
        const std::string_view trimmed = TrimAscii(ln);
        if (trimmed.size() < 6U || trimmed.front() != '{')
        {
            continue;
        }
        const std::size_t openBrace = ln.find('{');
        const std::size_t closeBrace = ln.rfind('}');
        if (openBrace == std::string::npos || closeBrace == std::string::npos || closeBrace <= openBrace + 1U)
        {
            continue;
        }

        const std::string_view inner = std::string_view{ ln }.substr(openBrace + 1U, closeBrace - openBrace - 1U);
        const auto cols = SplitTopLevelColumns(inner);
        if (cols.size() < 4U)
        {
            continue;
        }

        const RowPatchRequest* matched = nullptr;
        for (const auto& req : requests)
        {
            if (req.keyCol0 >= cols.size() || UnquoteSimple(cols[req.keyCol0]) != req.keyVal0)
            {
                continue;
            }
            if (req.keyCol1.has_value())
            {
                if (*req.keyCol1 >= cols.size() || UnquoteSimple(cols[*req.keyCol1]) != req.keyVal1)
                {
                    continue;
                }
            }
            if (req.keyCol2.has_value())
            {
                if (*req.keyCol2 >= cols.size() || UnquoteSimple(cols[*req.keyCol2]) != req.keyVal2)
                {
                    continue;
                }
            }
            matched = &req;
            break;
        }
        if (matched == nullptr)
        {
            continue;
        }

        ++summary.rowsMatched;
        std::vector<std::string> rebuilt{};
        rebuilt.reserve(cols.size());
        for (const auto c : cols)
        {
            rebuilt.emplace_back(c);
        }

        bool lineChanged = false;
        for (const auto& patch : matched->patches)
        {
            if (patch.columnIndex >= rebuilt.size())
            {
                continue;
            }
            const std::string& oldTok = rebuilt[patch.columnIndex];
            const std::string_view oldTrim = TrimAscii(oldTok);
            if (oldTrim == patch.newLiteral)
            {
                continue;
            }
            // Preserve exact leading and trailing whitespace around the literal
            const std::size_t lead = oldTok.find_first_not_of(" \t");
            const std::size_t trailStart = oldTok.find_last_not_of(" \t");
            const std::string leadWs = (lead == std::string::npos) ? " " : oldTok.substr(0U, lead);
            const std::string trailWs = (trailStart == std::string::npos) ? "" : oldTok.substr(trailStart + 1U);
            const std::string label = matched->keyCol1.has_value()
                ? std::format("{}[{}]", matched->keyVal0, matched->keyVal1)
                : matched->keyVal0;
            std::fprintf(
                stdout,
                "[AutoUpdate]%s %s:%zu %s.%s: %.*s -> %s\n",
                dryRun ? " [dry-run]" : "",
                baseName.c_str(),
                li + 1U,
                label.c_str(),
                patch.fieldName.c_str(),
                static_cast<int>(oldTrim.size()),
                oldTrim.data(),
                patch.newLiteral.c_str());
            rebuilt[patch.columnIndex] = leadWs + patch.newLiteral + trailWs;
            ++summary.fieldsChanged;
            lineChanged = true;
        }

        if (lineChanged)
        {
            std::string newLine = ln.substr(0U, openBrace + 1U);
            for (std::size_t ci = 0U; ci < rebuilt.size(); ++ci)
            {
                if (ci > 0U)
                {
                    newLine.push_back(',');
                }
                newLine.append(rebuilt[ci]);
            }
            newLine.append(ln.substr(closeBrace));
            lines[li] = std::move(newLine);
        }
    }

    if (summary.fieldsChanged > 0U && !dryRun)
    {
        std::filesystem::path tmpPath = filePath;
        tmpPath += ".tmp";
        std::ofstream ofs{ tmpPath, std::ios::binary | std::ios::trunc };
        if (!ofs.is_open())
        {
            std::fprintf(stderr, "[AutoUpdate] Unable to create temp file: %s\n", tmpPath.string().c_str());
            summary.ioError = true;
            return summary;
        }
        for (std::size_t i = 0U; i < lines.size(); ++i)
        {
            ofs.write(lines[i].data(), static_cast<std::streamsize>(lines[i].size()));
            if (i + 1U < lines.size() || trailingNewline)
            {
                ofs.write(eol.data(), static_cast<std::streamsize>(eol.size()));
            }
        }
        ofs.flush();
        const bool good = ofs.good();
        ofs.close();
        if (!good)
        {
            std::fprintf(stderr, "[AutoUpdate] Write failed for temp file: %s\n", tmpPath.string().c_str());
            summary.ioError = true;
            return summary;
        }
        std::error_code ec{};
        std::filesystem::rename(tmpPath, filePath, ec);
        if (ec)
        {
            // On some Windows filesystems rename over existing file may need remove+rename
            std::filesystem::remove(filePath, ec);
            ec.clear();
            std::filesystem::rename(tmpPath, filePath, ec);
            if (ec)
            {
                std::fprintf(
                    stderr,
                    "[AutoUpdate] Atomic replace failed for %s: %s\n",
                    filePath.string().c_str(),
                    ec.message().c_str());
                summary.ioError = true;
                return summary;
            }
        }
        summary.fileWritten = true;
    }

    return summary;
}
} // namespace CbNt::TestSupport
