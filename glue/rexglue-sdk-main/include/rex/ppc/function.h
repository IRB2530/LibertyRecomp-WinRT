/**
 * @file        ppc/function.h
 * @brief       PPC calling convention translation, host/PPC wrappers, and hooks
 *
 * @copyright   Copyright (c) 2026 Tom Clay <tomc@tctechstuff.com>
 *              All rights reserved.
 *
 * @license     BSD 3-Clause License
 *              See LICENSE file in the project root for full license text.
 *
 * @remarks     Based on XenonRecomp/UnleashedRecomp translation wrappers
 */

#pragma once

#include <array>
#include <atomic>
#include <concepts>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#if defined(_MSC_VER)
    _ReadWriteBarrier();
#else
    asm volatile("" ::: "memory");
#endif

    if constexpr (std::is_pointer<ret_t>()) {
      if (v != nullptr) {
        ctx.r3.u64 =
            static_cast<uint32_t>(reinterpret_cast<size_t>(v) - reinterpret_cast<size_t>(base));
      } else {
        ctx.r3.u64 = 0;
      }
    } else if constexpr (is_precise_v<ret_t>) {
      ctx.f1.f64 = v;
    } else {
      ctx.r3.u64 = static_cast<uint64_t>(v);
    }
  }
}

//=============================================================================
// PPC To Host Function Wrapper
//=============================================================================
// Calls a PPC function from host code with proper context setup

template <typename T, typename TFunction, typename... TArgs>
T GuestToHostFunction(const TFunction& func, TArgs&&... argv) {
  auto args = std::make_tuple(std::forward<TArgs>(argv)...);

  auto* ts = rex::runtime::ThreadState::Get();
  if (!ts) {
    if constexpr (std::is_void_v<T>) {
      return;
    } else {
      return T{};
    }
  }
  PPCContext* currentCtx = ts->context();

  auto* ks = rex::system::kernel_state();
  if (!ks || !ks->memory()) {
    if constexpr (std::is_void_v<T>) {
      return;
    } else {
      return T{};
    }
  }
  uint8_t* base = ks->memory()->virtual_membase();

  PPCContext newCtx{};
  newCtx.r1 = currentCtx->r1;
  newCtx.r1.u32 -= 0x70;  // PPC64 minimum frame: linkage + param save
  newCtx.r13 = currentCtx->r13;
  newCtx.fpscr = currentCtx->fpscr;

  _translate_args_to_guest(newCtx, base, args);

  if constexpr (std::is_function_v<TFunction>) {
    func(newCtx, base);
  } else if constexpr (std::is_integral_v<TFunction>) {
    (void)func;
  } else {
    func(newCtx, base);
  }

  currentCtx->fpscr = newCtx.fpscr;

  if constexpr (std::is_void_v<T>) {
    return;
  } else if constexpr (std::is_pointer_v<T>) {
    uint32_t guest_addr = newCtx.r3.u32;
    return guest_addr ? rex::memory::GuestPtr<T>(base, guest_addr) : nullptr;
  } else if constexpr (is_precise_v<T>) {
    return static_cast<T>(newCtx.f1.f64);
  } else {
    return static_cast<T>(newCtx.r3.u64);
  }
}

}  // namespace rex::ppc

/// Maximum size of the loaded image name buffer (255 chars + NUL).
constexpr size_t kExLoadedImageNameSize = 255 + 1;


