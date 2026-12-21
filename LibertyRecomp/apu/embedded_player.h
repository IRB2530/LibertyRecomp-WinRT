#pragma once

// Stub â€” Liberty's embedded music player was removed. rexglue handles all
// audio natively (or not at all in stub mode). These are no-ops so the
// installer wizard / exports.cpp keep compiling.

namespace EmbeddedPlayer
{
    inline bool s_isActive = false;
    inline void Init()                    {}
    inline void Shutdown()                {}
    inline void Play(const char*)         {}
    inline void PlayMusic()               {}
    inline void FadeOutMusic()            {}
}
// [winrt-arm32] build-ref: IRB2530 | https://github.com/IRB2530 | https://github.com/IRB2530/LibertyRecomp-WinRT
