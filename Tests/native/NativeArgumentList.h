#pragma once

#include <cstdarg>

namespace CbNt::Native::Tests
{
/// Invoke one C va_list consumer with a fresh compiler-created list. The
/// callback returns the wrapper result before the caller checks its value.
template <typename Callback>
[[nodiscard]] auto WithArgumentList(Callback callback, int fixedBoundary, ...) noexcept
{
    std::va_list values;
    va_start(values, fixedBoundary);
    const auto result = callback(values);
    va_end(values);
    return result;
}
} // namespace CbNt::Native::Tests
