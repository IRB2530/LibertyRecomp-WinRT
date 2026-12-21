#pragma once

template<size_t N>
inline std::unique_ptr<uint8_t[]> decompressZstd(const uint8_t(&data)[N], size_t decompressedSize)
{
    auto decompressedData = std::make_unique<uint8_t[]>(decompressedSize);
    ZSTD_decompress(decompressedData.get(), decompressedSize, data, N);
    return decompressedData;
}
// [winrt-arm32] build-ref: IRB2530 | https://github.com/IRB2530 | https://github.com/IRB2530/LibertyRecomp-WinRT
