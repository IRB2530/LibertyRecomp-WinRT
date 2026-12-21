#pragma once

namespace os::version
{
    struct OSVersion
    {
        uint32_t Major{};
        uint32_t Minor{};
        uint32_t Build{};
    };

    OSVersion GetOSVersion();
}
// [winrt-arm32] build-ref: IRB2530 | https://github.com/IRB2530 | https://github.com/IRB2530/LibertyRecomp-WinRT
