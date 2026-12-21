#pragma once

#include <queue>

class AchievementOverlay
{
public:
    static inline bool s_isVisible = false;

    static inline std::queue<uint16_t> s_queue{};

    static void Init();
    static void Draw();
    static void Open(int id);
    static void Close();
};
// [winrt-arm32] build-ref: IRB2530 | https://github.com/IRB2530 | https://github.com/IRB2530/LibertyRecomp-WinRT
