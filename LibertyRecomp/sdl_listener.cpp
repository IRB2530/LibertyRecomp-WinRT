#include "sdl_listener.h"

std::vector<ISDLEventListener*>& GetEventListeners()
{
    static std::vector<ISDLEventListener*> g_eventListeners;
    return g_eventListeners;
}
// [winrt-arm32] build-ref: IRB2530 | https://github.com/IRB2530 | https://github.com/IRB2530/LibertyRecomp-WinRT
