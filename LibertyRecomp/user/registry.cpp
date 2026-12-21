#include "registry.h"
#include <os/process.h>
#include <os/registry.h>

void Registry::Save()
{
    os::registry::WriteValue(STR(ExecutableFilePath), os::process::GetExecutablePath());
}
// [winrt-arm32] build-ref: IRB2530 | https://github.com/IRB2530 | https://github.com/IRB2530/LibertyRecomp-WinRT
