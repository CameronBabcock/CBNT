/// @brief Forwarded digest contexts, length units and complete byte outputs.

#include "LegacyDigestChecks.h"
#include "Layers/AdvApi32Exports.h"

namespace
{
namespace Digest = CbNt::Testing::LegacyDigest;
namespace Api = CbNt::Layers::AdvApi32;
using Digest::Answer;
} // namespace

TEST(Func_Arguments_ForwardedDigest, Sha1ByteCountAndOutput)
{
    Digest::Stream<CbNt::Sha1Context>(Api::InvokeA_SHAInit, Api::InvokeA_SHAUpdate, Api::InvokeA_SHAFinal,
        Answer("da39a3ee5e6b4b0d3255bfef95601890afd80709"), Answer("a9993e364706816aba3e25717850c26c9cd0d89d"),
        Answer("50abf5706a150990a08b2c5ea40fa0e585554732"));
}

TEST(Func_Arguments_ForwardedDigest, Md4BitCountAndOutput)
{
    Digest::Stream<CbNt::Md4Context>(Api::InvokeMD4Init, Api::InvokeMD4Update, Api::InvokeMD4Final,
        Answer("31d6cfe0d16ae931b73c59d7e0c089c0"), Answer("a448017aaf21d8525fc10ae87aa6729d"),
        Answer("e33b4ddc9c38f2199c3e7b164fcc0536"));
}

TEST(Func_Arguments_ForwardedDigest, Md5BitCountAndOutput)
{
    Digest::Stream<CbNt::Md5Context>(Api::InvokeMD5Init, Api::InvokeMD5Update, Api::InvokeMD5Final,
        Answer("d41d8cd98f00b204e9800998ecf8427e"), Answer("900150983cd24fb0d6963f7d28e17f72"),
        Answer("57edf4a22be3c955ac49da2e2107b67a"));
}
