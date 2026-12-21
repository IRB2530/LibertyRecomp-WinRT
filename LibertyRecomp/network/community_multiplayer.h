#pragma once

#include <memory>

#include <rex/system/xam/live_compatibility.h>

namespace LibertyRecomp::Network {

rex::system::xam::LiveBackendServices CreateCommunityMultiplayerBackend(
    const rex::system::xam::LiveConfig &config,
    const rex::system::xam::LiveIdentity &identity);

} // namespace LibertyRecomp::Network
// [winrt-arm32] build-ref: IRB2530 | https://github.com/IRB2530 | https://github.com/IRB2530/LibertyRecomp-WinRT
