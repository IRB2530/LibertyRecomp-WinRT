#include <os/media.h>

bool os::media::IsExternalMediaPlaying()
{
    // This functionality is not supported in macOS.
    return false;
}
// [winrt-arm32] build-ref: IRB2530 | https://github.com/IRB2530 | https://github.com/IRB2530/LibertyRecomp-WinRT
