#ifndef _USE_MATH_DEFINES
#define _USE_MATH_DEFINES
#endif
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
#define _USE_MATH_DEFINES
#ifndef _WINSOCKAPI_
#define _WINSOCKAPI_
#endif

#pragma once
#if defined(_MSC_VER)
#include <cstdint>
#include <cstdlib>
#include <intrin.h>

#ifndef __builtin_bswap16
#define __builtin_bswap16(x) _byteswap_ushort(static_cast<uint16_t>(x))
#endif
#ifndef __builtin_bswap32
#define __builtin_bswap32(x) _byteswap_ulong(static_cast<uint32_t>(x))
#endif
#ifndef __builtin_bswap64
#define __builtin_bswap64(x) _byteswap_uint64(static_cast<uint64_t>(x))
#endif
#ifndef __builtin_rotateleft32
#define __builtin_rotateleft32(x, n) _rotl(static_cast<uint32_t>(x), static_cast<int>(n))
#endif
#ifndef __builtin_rotateright32
#define __builtin_rotateright32(x, n) _rotr(static_cast<uint32_t>(x), static_cast<int>(n))
#endif
#ifndef __builtin_rotateleft64
#define __builtin_rotateleft64(x, n) _rotl64(static_cast<uint64_t>(x), static_cast<int>(n))
#endif
#ifndef __builtin_rotateright64
#define __builtin_rotateright64(x, n) _rotr64(static_cast<uint64_t>(x), static_cast<int>(n))
#endif
#ifndef __builtin_clz
inline int __msvc_clz32(unsigned int x) {
  unsigned long r = 0;
  return _BitScanReverse(&r, x) ? (31 - static_cast<int>(r)) : 32;
}
#define __builtin_clz(x) __msvc_clz32(static_cast<unsigned int>(x))
#endif
#ifndef __builtin_clzll
inline int __msvc_clz64(unsigned long long x) {
  unsigned long r = 0;
  if (_BitScanReverse(&r, static_cast<unsigned long>(x >> 32))) return 31 - static_cast<int>(r);
  if (_BitScanReverse(&r, static_cast<unsigned long>(x & 0xFFFFFFFFULL))) return 63 - static_cast<int>(r);
  return 64;
}
#define __builtin_clzll(x) __msvc_clz64(static_cast<unsigned long long>(x))
#endif
#ifndef __attribute__
#define __attribute__(...)
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#endif

#if defined(_MSC_VER)
#ifndef __builtin_trap
#define __builtin_trap() __debugbreak()
#endif

template <typename T, typename U, typename V>
inline bool __msvc_sync_bool_cas(volatile T* ptr, U oldval, V newval) {
  if constexpr (sizeof(T) == 4) {
    return _InterlockedCompareExchange(reinterpret_cast<volatile long*>(ptr),
                                       static_cast<long>(newval),
                                       static_cast<long>(oldval)) == static_cast<long>(oldval);
  } else if constexpr (sizeof(T) == 8) {
    return _InterlockedCompareExchange64(reinterpret_cast<volatile long long*>(ptr),
                                         static_cast<long long>(newval),
                                         static_cast<long long>(oldval)) == static_cast<long long>(oldval);
  } else if constexpr (sizeof(T) == 2) {
    return _InterlockedCompareExchange16(reinterpret_cast<volatile short*>(ptr),
                                         static_cast<short>(newval),
                                         static_cast<short>(oldval)) == static_cast<short>(oldval);
  } else {
    return _InterlockedCompareExchange8(reinterpret_cast<volatile char*>(ptr),
                                        static_cast<char>(newval),
                                        static_cast<char>(oldval)) == static_cast<char>(oldval);
  }
}
#ifndef __sync_bool_compare_and_swap
#define __sync_bool_compare_and_swap(ptr, oldval, newval) __msvc_sync_bool_cas((ptr), (oldval), (newval))
#endif
#endif

#if defined(_MSC_VER) && !defined(__SIZEOF_INT128__)
struct __uint128_t {
  uint64_t lo;
  uint64_t hi;
  constexpr __uint128_t() noexcept : lo(0), hi(0) {}
  constexpr __uint128_t(uint64_t v) noexcept : lo(v), hi(0) {}
  constexpr __uint128_t(uint64_t h, uint64_t l) noexcept : lo(l), hi(h) {}
  constexpr explicit operator uint64_t() const noexcept { return lo; }
  constexpr explicit operator int64_t() const noexcept { return static_cast<int64_t>(lo); }
  constexpr explicit operator uint32_t() const noexcept { return static_cast<uint32_t>(lo); }
  constexpr __uint128_t operator>>(int s) const noexcept {
    if (s <= 0) return *this;
    if (s >= 128) return __uint128_t(0);
    if (s >= 64) return __uint128_t(0, hi >> (s - 64));
    return __uint128_t(hi >> s, (lo >> s) | (hi << (64 - s)));
  }
  constexpr __uint128_t operator<<(int s) const noexcept {
    if (s <= 0) return *this;
    if (s >= 128) return __uint128_t(0);
    if (s >= 64) return __uint128_t(lo << (s - 64), 0);
    return __uint128_t((hi << s) | (lo >> (64 - s)), lo << s);
  }
};

inline __uint128_t operator*(__uint128_t a, __uint128_t b) noexcept {
  uint64_t a0 = a.lo & 0xFFFFFFFFULL, a1 = a.lo >> 32;
  uint64_t b0 = b.lo & 0xFFFFFFFFULL, b1 = b.lo >> 32;
  uint64_t p00 = a0 * b0;
  uint64_t p01 = a0 * b1;
  uint64_t p10 = a1 * b0;
  uint64_t p11 = a1 * b1;
  uint64_t mid = (p00 >> 32) + (p01 & 0xFFFFFFFFULL) + (p10 & 0xFFFFFFFFULL);
  uint64_t lo = (p00 & 0xFFFFFFFFULL) | (mid << 32);
  uint64_t hi = p11 + (p01 >> 32) + (p10 >> 32) + (mid >> 32) + a.lo * b.hi + a.hi * b.lo;
  return __uint128_t(hi, lo);
}

struct __int128_t {
  uint64_t lo;
  int64_t hi;
  constexpr __int128_t() noexcept : lo(0), hi(0) {}
  constexpr __int128_t(int64_t v) noexcept : lo(static_cast<uint64_t>(v)), hi(v < 0 ? -1 : 0) {}
  constexpr __int128_t(int64_t h, uint64_t l) noexcept : lo(l), hi(h) {}
  constexpr explicit operator uint64_t() const noexcept { return lo; }
  constexpr explicit operator int64_t() const noexcept { return static_cast<int64_t>(lo); }
  constexpr __int128_t operator>>(int s) const noexcept {
    if (s <= 0) return *this;
    if (s >= 128) return __int128_t(hi < 0 ? -1 : 0);
    if (s >= 64) return __int128_t(hi < 0 ? -1 : 0, static_cast<uint64_t>(hi >> (s - 64)));
    return __int128_t(hi >> s, (lo >> s) | (static_cast<uint64_t>(hi) << (64 - s)));
  }
};

inline __int128_t operator*(__int128_t a, __int128_t b) noexcept {
  bool neg = (a.hi < 0) ^ (b.hi < 0);
  __uint128_t ua = a.hi < 0 ? __uint128_t(static_cast<uint64_t>(~a.hi) + (a.lo == 0 ? 1 : 0), ~a.lo + 1) : __uint128_t(static_cast<uint64_t>(a.hi), a.lo);
  __uint128_t ub = b.hi < 0 ? __uint128_t(static_cast<uint64_t>(~b.hi) + (b.lo == 0 ? 1 : 0), ~b.lo + 1) : __uint128_t(static_cast<uint64_t>(b.hi), b.lo);
  __uint128_t p = ua * ub;
  if (!neg) return __int128_t(static_cast<int64_t>(p.hi), p.lo);
  uint64_t nlo = ~p.lo + 1;
  uint64_t nhi = ~p.hi + (nlo == 0 ? 1 : 0);
  return __int128_t(static_cast<int64_t>(nhi), nlo);
}
#endif



#if defined(_MSC_VER)
#ifndef ImTextureID
#define ImTextureID void*
#endif

// Macros PPC de compatibilidad para patches/ y kernel/memory.h
#ifndef PPC_MEMORY_SIZE
#define PPC_MEMORY_SIZE 0x100000000ULL
#endif
#ifndef PPC_FUNC_PROLOGUE
#define PPC_FUNC_PROLOGUE()
#endif
#ifndef PPC_FUNC
#define PPC_FUNC(x) void x(PPCContext& __restrict ctx, uint8_t* base)
#endif
#ifndef PPC_FUNC_IMPL
#define PPC_FUNC_IMPL(x) extern "C" void x(PPCContext& __restrict ctx, uint8_t* base)
#endif
#ifndef PPC_EXTERN_FUNC
#define PPC_EXTERN_FUNC(x) extern "C" void x(PPCContext& __restrict ctx, uint8_t* base)
#endif
#ifndef PPC_WEAK_FUNC
#define PPC_WEAK_FUNC(x) __declspec(noinline) void x(PPCContext& __restrict ctx, uint8_t* base)
#endif
#ifndef PPC_LOOKUP_FUNC
#define PPC_LOOKUP_FUNC(base, addr) (*reinterpret_cast<PPCFunc**>((base) + 0x100000000ULL + (static_cast<uint32_t>(addr) * 2ULL)))
#endif
#ifndef PPC_LOAD_U8
#define PPC_LOAD_U8(addr) (*(volatile uint8_t*)(base + static_cast<uint32_t>(addr)))
#endif
#ifndef PPC_LOAD_U16
#define PPC_LOAD_U16(addr) _byteswap_ushort(*(volatile uint16_t*)(base + static_cast<uint32_t>(addr)))
#endif
#ifndef PPC_LOAD_U32
#define PPC_LOAD_U32(addr) _byteswap_ulong(*(volatile uint32_t*)(base + static_cast<uint32_t>(addr)))
#endif
#ifndef PPC_LOAD_U64
#define PPC_LOAD_U64(addr) _byteswap_uint64(*(volatile uint64_t*)(base + static_cast<uint32_t>(addr)))
#endif
#ifndef PPC_STORE_U8
#define PPC_STORE_U8(addr, val) (*(volatile uint8_t*)(base + static_cast<uint32_t>(addr)) = static_cast<uint8_t>(val))
#endif
#ifndef PPC_STORE_U16
#define PPC_STORE_U16(addr, val) (*(volatile uint16_t*)(base + static_cast<uint32_t>(addr)) = _byteswap_ushort(static_cast<uint16_t>(val)))
#endif
#ifndef PPC_STORE_U32
#define PPC_STORE_U32(addr, val) (*(volatile uint32_t*)(base + static_cast<uint32_t>(addr)) = _byteswap_ulong(static_cast<uint32_t>(val)))
#endif
#ifndef PPC_STORE_U64
#define PPC_STORE_U64(addr, val) (*(volatile uint64_t*)(base + static_cast<uint32_t>(addr)) = _byteswap_uint64(static_cast<uint64_t>(val)))
#endif
#endif


#if defined(_MSC_VER) && defined(__cplusplus)
#include <filesystem>
namespace std { template<> struct hash<filesystem::path> { size_t operator()(const filesystem::path& p) const noexcept { return filesystem::hash_value(p); } }; }
#endif


 (https://github.com)
// [winrt-arm32] build-ref: IRB2530 | https://github.com/IRB2530 | https://github.com/IRB2530/LibertyRecomp-WinRT
