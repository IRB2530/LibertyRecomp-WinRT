#pragma once

class AchievementMenu
{
public:
    inline static bool s_isVisible = false;

    static void Init();
    static void Draw();
    static void Open();
    static void Close();
};
// [winrt-arm32] build-ref: IRB2530 | https://github.com/IRB2530 | https://github.com/IRB2530/LibertyRecomp-WinRT
