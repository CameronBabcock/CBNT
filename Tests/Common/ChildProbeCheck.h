#pragma once

#include "TestFixtures.h"
#include <string_view>

namespace CbNt::Testing
{
/// Check the pipe, process launch, normal child return and cleanup before
/// measuring the tested operation. First use of these facilities can open
/// process-lifetime handles. A repeat launch must not grow the handle count.
[[nodiscard]] inline bool CheckChildTransport()
{
    const auto handshake = []
    {
        const auto reply = RunSelfChildProbe("fixture-transport", 15000U);
        return reply.launched && !reply.timedOut && reply.exitCode == 47U && reply.output == "cbnt-pipe-ok";
    };
    if (!handshake()) return false;
    DWORD before{};
    DWORD after{};
    return ::GetProcessHandleCount(::GetCurrentProcess(), &before) != FALSE && handshake() &&
           ::GetProcessHandleCount(::GetCurrentProcess(), &after) != FALSE && after <= before;
}

[[nodiscard]] inline bool ChildTransportReady(std::string_view suite)
{
    if (!suite.starts_with("Func_") && !suite.starts_with("FuncMulti_")) return true;
    static const bool ready = CheckChildTransport();
    return ready;
}
} // namespace CbNt::Testing
