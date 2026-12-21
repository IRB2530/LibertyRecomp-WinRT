#include <rex/platform.h>
#if REX_PLATFORM_NX
#include <os/media.h>
bool os::media::IsExternalMediaPlaying()
{
    return false;
}
#endif // REX_PLATFORM_NX
// [winrt-arm32] build-ref: IRB2530 | https://github.com/IRB2530 | https://github.com/IRB2530/LibertyRecomp-WinRT
