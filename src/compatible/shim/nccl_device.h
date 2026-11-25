/**
 * Copyright (c) 2020-2026 Shanghai Biren Technology Co., Ltd. All rights reserved.
 *
 */

#ifndef BCCL_TESTS_SHIM_NCCL_DEVICE_H_
#define BCCL_TESTS_SHIM_NCCL_DEVICE_H_

#if defined(__has_include)
#if __has_include(<bccl_device.h>)
#define BCCL_TESTS_HAS_DEVICE_API 1
#else
#define BCCL_TESTS_HAS_DEVICE_API 0
#endif
#else
#define BCCL_TESTS_HAS_DEVICE_API 1
#endif

#if BCCL_TESTS_HAS_DEVICE_API
#include <bccl_device.h>
#include "../bccl_device_info.h"
#else
#pragma message("bccl-tests: <bccl_device.h> not found, device API paths unavailable")
#endif

#endif // BCCL_TESTS_SHIM_NCCL_DEVICE_H_
