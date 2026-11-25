/**
 * Copyright (c) 2020-2026 Shanghai Biren Technology Co., Ltd. All rights reserved.
 *
 */

#ifndef BCCL_TESTS_SHIM_NCCL_H_
#define BCCL_TESTS_SHIM_NCCL_H_

#include <bccl.h>
#include "../bccl_info.h"
// upstream common.h uses cudaStream_t/cudaEvent_t without including 
// cuda_runtime.h (CUDA's nccl.h provides them via cuda_runtime.h internally;
// BCCL's bccl.h does not pull the whole translation table, so the shim does).
#include "../supa_info.h"

#endif // BCCL_TESTS_SHIM_NCCL_H_
