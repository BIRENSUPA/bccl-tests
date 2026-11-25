/*************************************************************************
 * Copyright (c) 2016-2025, NVIDIA CORPORATION. All rights reserved.
 *
 * See LICENSE.txt for license information
 ************************************************************************/

#ifndef _MULTIMEM_OPS_H_
#define _MULTIMEM_OPS_H_

#include <cuda_runtime.h>
#include <cassert>

// Multimem operations. Since Multimem is currently only available in PTX here are C++ wrappers around it.
// First template argument is data type, second template type is vectorized data type.
// In the future, the second template type also dictates reduction accuracy

template<typename ptrT, typename valT>
__device__ __forceinline__ valT multimemLoadSum(const ptrT* addr) {
  assert(false);
  // static_assert(std::is_same<ptrT, void>::value, "multimemLoadSum can only be instantiated with implemented types");
  // static_assert(std::is_same<valT, void>::value, "multimemLoadSum can only be instantiated with implemented types");
  return valT{0};
}

// [Diff w/ NCCL]: Mira has no f64 multimem bulk-reduce.
#if defined(__SUPA_PLATFORM_BIREN__) || defined(__BRCC__)
template<>
__device__ __forceinline__ double multimemLoadSum<double, double>(const double* addr) {
  __trap();
  return double{0};
}
#else
#if __CUDA_ARCH__ >= 900  // Hopper and later
template<>
__device__ __forceinline__ double multimemLoadSum<double, double>(const double* addr) {
  const uintptr_t multimem_addr = reinterpret_cast<uintptr_t>(addr);
  double result;
  asm volatile("multimem.ld_reduce.global.add.f64 %0, [%1];" : "=d"(result) : "l"(multimem_addr) : "memory");
  return result;
}
#endif
#endif

// [Diff w/ NCCL]: Mira multimem.ld_reduce has no scalar form (only v4/v8
// packs).
#if defined(__SUPA_PLATFORM_BIREN__) || defined(__BRCC__)
template<>
__device__ __forceinline__ float multimemLoadSum<float, float>(const float* addr) {
  __trap();
  return float{0};
}
#else
#if __CUDA_ARCH__ >= 900  // Hopper and later
template<>
__device__ __forceinline__ float multimemLoadSum<float, float>(const float* addr) {
  const uintptr_t multimem_addr = reinterpret_cast<uintptr_t>(addr);
  float result;
  asm volatile("multimem.ld_reduce.global.add.f32 %0, [%1];" : "=f"(result) : "l"(multimem_addr) : "memory");
  return result;
}
#endif
#endif

// [Diff w/ NCCL]: Mira multimem.ld_reduce.bulk has no v2 form (only v4/v8); unreachable.
#if defined(__SUPA_PLATFORM_BIREN__) || defined(__BRCC__)
template<>
__device__ __forceinline__ float2 multimemLoadSum<float, float2>(const float* addr) {
  __trap();
  return float2{0, 0};
}
#else
#if __CUDA_ARCH__ >= 900  // Hopper and later
template<>
__device__ __forceinline__ float2 multimemLoadSum<float, float2>(const float* addr) {
  const uintptr_t multimem_addr = reinterpret_cast<uintptr_t>(addr);
  float2 result;
  asm volatile("multimem.ld_reduce.global.add.v2.f32 {%0,  %1}, [%2];" : "=f"(result.x), "=f"(result.y) : "l"(multimem_addr) : "memory");
  return result;
}
#endif
#endif

// [Diff w/ NCCL]: Mira's ld_reduce only supports the bulk form and uses a
// double type-specifier (.v4.f32.f32).
#if defined(__SUPA_PLATFORM_BIREN__) || defined(__BRCC__)
template<>
__device__ __forceinline__ float4 multimemLoadSum<float, float4>(const float* addr) {
  const uintptr_t multimem_addr = reinterpret_cast<uintptr_t>(addr);
  float4 result;
  asm volatile("multimem.ld_reduce.bulk.relaxed.sys.global.add.v4.f32.f32 {%0, %1, %2, %3}, [%4];"
      : "=f"(result.x), "=f"(result.y), "=f"(result.z), "=f"(result.w)
      : "l"(multimem_addr) : "memory");
  return result;
}
#else
#if __CUDA_ARCH__ >= 900  // Hopper and later
template<>
__device__ __forceinline__ float4 multimemLoadSum<float, float4>(const float* addr) {
  const uintptr_t multimem_addr = reinterpret_cast<uintptr_t>(addr);
  float4 result;
  asm volatile("multimem.ld_reduce.global.add.v4.f32 {%0,  %1, %2, %3}, [%4];" : "=f"(result.x), "=f"(result.y), "=f"(result.z), "=f"(result.w) : "l"(multimem_addr) : "memory");
  return result;
}
#endif
#endif

template<typename ptrT, typename valT>
__device__ __forceinline__ void multimemStore(ptrT* addr, const valT val) {
  assert(false);
  // static_assert(std::is_same<ptrT, void>::value, "multimemStore can only be instantiated with implemented types");
  // static_assert(std::is_same<valT, void>::value, "multimemStore can only be instantiated with implemented types");
}

// [Diff w/ NCCL]: Mira multimem.st has no .f64 form, so bit-cast to u64 and
// use the integer store multimem.st.global.u64.u64.
// Memory ordering: explicit .weak matches PTX's default (and upstream NCCL's
// bare form).
#if defined(__SUPA_PLATFORM_BIREN__) || defined(__BRCC__)
template<>
__device__ __forceinline__ void multimemStore<double, double>(double* addr, const double val) {
  const uintptr_t multimem_addr = reinterpret_cast<uintptr_t>(addr);
  uint64_t tmp;
  __builtin_memcpy(&tmp, &val, 8);
  asm volatile("multimem.st.weak.global.u64.u64 [%0], %1;" :: "l"(multimem_addr), "l"(tmp) : "memory");
}
#else
#if __CUDA_ARCH__ >= 900  // Hopper and later
template<>
__device__ __forceinline__ void multimemStore<double, double>(double* addr, const double val) {
  const uintptr_t multimem_addr = reinterpret_cast<uintptr_t>(addr);
  asm volatile("multimem.st.global.f64 [%0], %1;" : : "l"(multimem_addr), "d"(val) : "memory");
}
#endif
#endif

// [Diff w/ NCCL]: Mira requires multimem.st.global.f32.f32 (double type-specifier
// syntax), so reuse the NV floating-point asm form with the Mira syntax.
#if defined(__SUPA_PLATFORM_BIREN__) || defined(__BRCC__)
template<>
__device__ __forceinline__ void multimemStore<float, float>(float* addr, const float val) {
  const uintptr_t multimem_addr = reinterpret_cast<uintptr_t>(addr);
  asm volatile("multimem.st.weak.global.f32.f32 [%0], %1;" :: "l"(multimem_addr), "f"(val) : "memory");
}
#else
#if __CUDA_ARCH__ >= 900  // Hopper and later
template<>
__device__ __forceinline__ void multimemStore<float, float>(float* addr, const float val) {
  const uintptr_t multimem_addr = reinterpret_cast<uintptr_t>(addr);
  asm volatile("multimem.st.global.f32 [%0], %1;" : : "l"(multimem_addr), "f"(val) : "memory");
}
#endif
#endif

// [Diff w/ NCCL]: Mira requires multimem.st.global.v2.f32.f32 (double type-specifier
// syntax), so reuse the NV floating-point asm form with the Mira syntax.
#if defined(__SUPA_PLATFORM_BIREN__) || defined(__BRCC__)
template<>
__device__ __forceinline__ void multimemStore<float, float2>(float* addr, const float2 val) {
  const uintptr_t multimem_addr = reinterpret_cast<uintptr_t>(addr);
  asm volatile("multimem.st.weak.global.v2.f32.f32 [%0], {%1, %2};" :: "l"(multimem_addr), "f"(val.x), "f"(val.y) : "memory");
}
#else
#if __CUDA_ARCH__ >= 900  // Hopper and later
template<>
__device__ __forceinline__ void multimemStore<float, float2>(float* addr, const float2 val) {
  const uintptr_t multimem_addr = reinterpret_cast<uintptr_t>(addr);
  asm volatile("multimem.st.global.v2.f32 [%0], {%1, %2};" : : "l"(multimem_addr), "f"(val.x), "f"(val.y) : "memory");
}
#endif
#endif

// [Diff w/ NCCL]: Mira requires multimem.st.global.v4.f32.f32 (double type-specifier
// syntax), so reuse the NV floating-point asm form with the Mira syntax.
#if defined(__SUPA_PLATFORM_BIREN__) || defined(__BRCC__)
template<>
__device__ __forceinline__ void multimemStore<float, float4>(float* addr, const float4 val) {
  const uintptr_t multimem_addr = reinterpret_cast<uintptr_t>(addr);
  asm volatile("multimem.st.weak.global.v4.f32.f32 [%0], {%1, %2, %3, %4};" : : "l"(multimem_addr), "f"(val.x), "f"(val.y), "f"(val.z), "f"(val.w) : "memory");
}
#else
#if __CUDA_ARCH__ >= 900  // Hopper and later
template<>
__device__ __forceinline__ void multimemStore<float, float4>(float* addr, const float4 val) {
  const uintptr_t multimem_addr = reinterpret_cast<uintptr_t>(addr);
  asm volatile("multimem.st.global.v4.f32 [%0], {%1, %2, %3, %4};" : : "l"(multimem_addr), "f"(val.x), "f"(val.y), "f"(val.z), "f"(val.w) : "memory");
}
#endif
#endif


#endif // _MULTIMEM_OPS_H_
