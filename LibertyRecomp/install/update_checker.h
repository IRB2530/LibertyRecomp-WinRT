#pragma once

struct UpdateChecker
{
    enum class Result
    {
        NotStarted,
        InProgress,
        AlreadyUpToDate,
        UpdateAvailable,
        Failed
    };

    static void initialize();
    static bool start();
    static Result check();
    static void visitWebsite();
};
// [winrt-arm32] build-ref: IRB2530 | https://github.com/IRB2530 | https://github.com/IRB2530/LibertyRecomp-WinRT
