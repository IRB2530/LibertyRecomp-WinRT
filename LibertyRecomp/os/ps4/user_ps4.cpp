#ifdef LIBERTY_RECOMP_PS4
#include <os/user.h>
bool os::user::IsDarkTheme()
{
    return true; // PS4 UI is always dark
}
#endif // LIBERTY_RECOMP_PS4
// [winrt-arm32] build-ref: IRB2530 | https://github.com/IRB2530 | https://github.com/IRB2530/LibertyRecomp-WinRT
