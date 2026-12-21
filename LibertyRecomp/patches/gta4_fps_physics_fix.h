#pragma once

namespace gta4::fps::physics
{
// FusionFix floors only the PreSim/PostSim slice delta to 1 / 150 second.
// This is the exact IEEE-754 binary32 value (0x3BDA740E), calculated with Python.
inline constexpr float kPrePostMinimumTimeStep = 0x1.b4e81cp-8f;
}
// [winrt-arm32] build-ref: IRB2530 | https://github.com/IRB2530 | https://github.com/IRB2530/LibertyRecomp-WinRT
