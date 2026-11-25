/**
 * Copyright (c) 2020-2026 Shanghai Biren Technology Co., Ltd. All rights reserved.
 * 
 */

#ifndef BCCL_INFO_H_
#define BCCL_INFO_H_

#if defined(__SUPA_PLATFORM_BIREN__) || defined(__BRCC__)

#include <bccl.h>

/*
 * This header file provides compatibility definitions for BCCL implementation.
 * It maps nccl* identifiers to bccl* identifiers and cudaStream_t to supaStream_t
 * so that the implementation code can use the original nccl naming while the
 * public API uses bccl naming.
 *
 * Include this file in implementation files that need to use nccl naming.
 */

// Basic types and enums (from nccl.h.in)
#define ncclResult_t bcclResult_t
#define ncclComm_t bcclComm_t
#define ncclWindow_t bcclWindow_t
#define ncclUniqueId bcclUniqueId
#define ncclConfig_t bcclConfig_t
#define ncclSimInfo_t bcclSimInfo_t
#define ncclRedOp_t bcclRedOp_t
#define ncclRedOp_dummy_t bcclRedOp_dummy_t
#define ncclDataType_t bcclDataType_t
#define ncclScalarResidence_t bcclScalarResidence_t
#define ncclWaitSignalDesc_t bcclWaitSignalDesc_t

// Structure tags (for struct ncclXXX usage, from nccl.h.in)
#define ncclComm bcclComm
#define ncclWindow_vidmem bcclWindow_vidmem
#define ncclConfig_v22800 bcclConfig_v22800
#define ncclSimInfo_v22200 bcclSimInfo_v22200

// Result enum values (from nccl.h.in)
#define ncclSuccess bcclSuccess
#define ncclUnhandledCudaError bcclUnhandledSupaError
#define ncclSystemError bcclSystemError
#define ncclInternalError bcclInternalError
#define ncclInvalidArgument bcclInvalidArgument
#define ncclInvalidUsage bcclInvalidUsage
#define ncclRemoteError bcclRemoteError
#define ncclInProgress bcclInProgress
#define ncclNumResults bcclNumResults

// RedOp enum values (from nccl.h.in)
#define ncclNumOps_dummy bcclNumOps_dummy
#define ncclSum bcclSum
#define ncclProd bcclProd
#define ncclMax bcclMax
#define ncclMin bcclMin
#define ncclAvg bcclAvg
#define ncclNumOps bcclNumOps
#define ncclMaxRedOp bcclMaxRedOp

// DataType enum values (from nccl.h.in)
#define ncclInt8 bcclInt8
#define ncclChar bcclChar
#define ncclUint8 bcclUint8
#define ncclInt32 bcclInt32
#define ncclInt bcclInt
#define ncclUint32 bcclUint32
#define ncclInt64 bcclInt64
#define ncclUint64 bcclUint64
#define ncclFloat16 bcclFloat16
#define ncclHalf bcclHalf
#define ncclFloat32 bcclFloat32
#define ncclFloat bcclFloat
#define ncclFloat64 bcclFloat64
#define ncclDouble bcclDouble
#define ncclBfloat16 bcclBfloat16
#define ncclFloat8e4m3 bcclFloat8e4m3
#define ncclFloat8e5m2 bcclFloat8e5m2
#define ncclNumTypes bcclNumTypes

// ScalarResidence enum values (from nccl.h.in)
#define ncclScalarDevice bcclScalarDevice
#define ncclScalarHostImmediate bcclScalarHostImmediate

// Macros and constants (from nccl.h.in). Use #ifndef so we do not redefine when
// nccl.h or the compiler command line has already defined them (avoids -Wmacro-redefined).
#ifndef NCCL_H_
#define NCCL_H_ BCCL_H_
#endif
#ifndef NCCL_MAJOR
#define NCCL_MAJOR BCCL_MAJOR
#endif
#ifndef NCCL_MINOR
#define NCCL_MINOR BCCL_MINOR
#endif
#ifndef NCCL_PATCH
#define NCCL_PATCH BCCL_PATCH
#endif
#ifndef NCCL_SUFFIX
#define NCCL_SUFFIX BCCL_SUFFIX
#endif
#ifndef NCCL_VERSION_CODE
#define NCCL_VERSION_CODE BCCL_VERSION_CODE
#endif
#ifndef NCCL_VERSION
#define NCCL_VERSION BCCL_VERSION
#endif
#ifndef NCCL_COMM_NULL
#define NCCL_COMM_NULL BCCL_COMM_NULL
#endif
#ifndef NCCL_UNIQUE_ID_BYTES
#define NCCL_UNIQUE_ID_BYTES BCCL_UNIQUE_ID_BYTES
#endif
#ifndef NCCL_CONFIG_UNDEF_INT
#define NCCL_CONFIG_UNDEF_INT BCCL_CONFIG_UNDEF_INT
#endif
#ifndef NCCL_CONFIG_UNDEF_PTR
#define NCCL_CONFIG_UNDEF_PTR BCCL_CONFIG_UNDEF_PTR
#endif
#ifndef NCCL_SPLIT_NOCOLOR
#define NCCL_SPLIT_NOCOLOR BCCL_SPLIT_NOCOLOR
#endif
#ifndef NCCL_UNDEF_FLOAT
#define NCCL_UNDEF_FLOAT BCCL_UNDEF_FLOAT
#endif
#ifndef NCCL_WIN_DEFAULT
#define NCCL_WIN_DEFAULT BCCL_WIN_DEFAULT
#endif
#ifndef NCCL_WIN_COLL_SYMMETRIC
#define NCCL_WIN_COLL_SYMMETRIC BCCL_WIN_COLL_SYMMETRIC
#endif
#ifndef NCCL_WIN_REQUIRED_ALIGNMENT
#define NCCL_WIN_REQUIRED_ALIGNMENT BCCL_WIN_REQUIRED_ALIGNMENT
#endif
#ifndef NCCL_CTA_POLICY_DEFAULT
#define NCCL_CTA_POLICY_DEFAULT BCCL_CTA_POLICY_DEFAULT
#endif
#ifndef NCCL_CTA_POLICY_EFFICIENCY
#define NCCL_CTA_POLICY_EFFICIENCY BCCL_CTA_POLICY_EFFICIENCY
#endif
#ifndef NCCL_CTA_POLICY_ZERO
#define NCCL_CTA_POLICY_ZERO BCCL_CTA_POLICY_ZERO
#endif
#ifndef NCCL_SHRINK_DEFAULT
#define NCCL_SHRINK_DEFAULT BCCL_SHRINK_DEFAULT
#endif
#ifndef NCCL_SHRINK_ABORT
#define NCCL_SHRINK_ABORT BCCL_SHRINK_ABORT
#endif
#ifndef NCCL_REVOKE_DEFAULT
#define NCCL_REVOKE_DEFAULT BCCL_REVOKE_DEFAULT
#endif
#define NCCL_CONFIG_INITIALIZER BCCL_CONFIG_INITIALIZER
#define NCCL_SIM_INFO_INITIALIZER BCCL_SIM_INFO_INITIALIZER
#ifndef NCCL_API_MAGIC
#define NCCL_API_MAGIC BCCL_API_MAGIC
#endif

// Function names (from nccl.h.in)
#define ncclMemAlloc bcclMemAlloc
#define pncclMemAlloc pbcclMemAlloc
#define ncclMemFree bcclMemFree
#define pncclMemFree pbcclMemFree
#define ncclGetVersion bcclGetVersion
#define pncclGetVersion pbcclGetVersion
#define ncclGetUniqueId bcclGetUniqueId
#define pncclGetUniqueId pbcclGetUniqueId
#define ncclCommInitRankConfig bcclCommInitRankConfig
#define pncclCommInitRankConfig pbcclCommInitRankConfig
#define ncclCommInitRank bcclCommInitRank
#define pncclCommInitRank pbcclCommInitRank
#define ncclCommInitAll bcclCommInitAll
#define pncclCommInitAll pbcclCommInitAll
#define ncclCommFinalize bcclCommFinalize
#define pncclCommFinalize pbcclCommFinalize
#define ncclCommDestroy bcclCommDestroy
#define pncclCommDestroy pbcclCommDestroy
#define ncclCommAbort bcclCommAbort
#define pncclCommAbort pbcclCommAbort
#define ncclCommRevoke bcclCommRevoke
#define pncclCommRevoke pbcclCommRevoke
#define ncclCommSplit bcclCommSplit
#define pncclCommSplit pbcclCommSplit
#define ncclCommShrink bcclCommShrink
#define pncclCommShrink pbcclCommShrink
#define ncclCommGetUniqueId bcclCommGetUniqueId
#define pncclCommGetUniqueId pbcclCommGetUniqueId
#define ncclCommGrow bcclCommGrow
#define pncclCommGrow pbcclCommGrow
#define ncclCommInitRankScalable bcclCommInitRankScalable
#define pncclCommInitRankScalable pbcclCommInitRankScalable
#define ncclGetErrorString bcclGetErrorString
#define pncclGetErrorString pbcclGetErrorString
#define ncclGetLastError bcclGetLastError
#define pncclGetLastError pbcclGetLastError
#define ncclResetDebugInit bcclResetDebugInit
#define pncclResetDebugInit pbcclResetDebugInit
#define ncclCommGetAsyncError bcclCommGetAsyncError
#define pncclCommGetAsyncError pbcclCommGetAsyncError
#define ncclCommCount bcclCommCount
#define pncclCommCount pbcclCommCount
#define ncclCommCuDevice bcclCommSuDevice
#define pncclCommCuDevice pbcclCommSuDevice
#define ncclCommUserRank bcclCommUserRank
#define pncclCommUserRank pbcclCommUserRank
#define ncclCommRegister bcclCommRegister
#define pncclCommRegister pbcclCommRegister
#define ncclCommDeregister bcclCommDeregister
#define pncclCommDeregister pbcclCommDeregister
#define ncclCommWindowRegister bcclCommWindowRegister
#define pncclCommWindowRegister pbcclCommWindowRegister
#define ncclCommWindowDeregister bcclCommWindowDeregister
#define pncclCommWindowDeregister pbcclCommWindowDeregister
#define ncclWinGetUserPtr bcclWinGetUserPtr
#define pncclWinGetUserPtr pbcclWinGetUserPtr
#define ncclRedOpCreatePreMulSum bcclRedOpCreatePreMulSum
#define pncclRedOpCreatePreMulSum pbcclRedOpCreatePreMulSum
#define ncclRedOpDestroy bcclRedOpDestroy
#define pncclRedOpDestroy pbcclRedOpDestroy
#define ncclReduce bcclReduce
#define pncclReduce pbcclReduce
#define ncclBcast bcclBcast
#define pncclBcast pbcclBcast
#define ncclBroadcast bcclBroadcast
#define pncclBroadcast pbcclBroadcast
#define ncclAllReduce bcclAllReduce
#define pncclAllReduce pbcclAllReduce
#define ncclReduceScatter bcclReduceScatter
#define pncclReduceScatter pbcclReduceScatter
#define ncclAllGather bcclAllGather
#define pncclAllGather pbcclAllGather
#define ncclAlltoAll bcclAlltoAll
#define pncclAlltoAll pbcclAlltoAll
#define ncclGather bcclGather
#define pncclGather pbcclGather
#define ncclScatter bcclScatter
#define pncclScatter pbcclScatter
#define ncclSend bcclSend
#define pncclSend pbcclSend
#define ncclRecv bcclRecv
#define pncclRecv pbcclRecv
#define ncclPutSignal bcclPutSignal
#define pncclPutSignal pbcclPutSignal
#define ncclSignal bcclSignal
#define pncclSignal pbcclSignal
#define ncclWaitSignal bcclWaitSignal
#define pncclWaitSignal pbcclWaitSignal
#define ncclGroupStart bcclGroupStart
#define pncclGroupStart pbcclGroupStart
#define ncclGroupEnd bcclGroupEnd
#define pncclGroupEnd pbcclGroupEnd
#define ncclGroupSimulateEnd bcclGroupSimulateEnd
#define pncclGroupSimulateEnd pbcclGroupSimulateEnd

#endif // end bccl compatibility
#endif // end include guard
