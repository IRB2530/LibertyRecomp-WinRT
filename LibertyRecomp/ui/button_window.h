#pragma once

class ButtonWindow
{
public:
    static inline bool s_isVisible = false;

    static void Draw();
    static void Open(std::string key, bool isAnimated = true);
    static void Close();
};
// [winrt-arm32] build-ref: IRB2530 | https://github.com/IRB2530 | https://github.com/IRB2530/LibertyRecomp-WinRT
