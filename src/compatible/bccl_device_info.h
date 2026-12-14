/**
 * Copyright (c) 2024-2026 Shanghai Biren Technology Co., Ltd. All rights reserved.
 * 
 */

#ifndef BCCL_DEVICE_INFO_H_
#define BCCL_DEVICE_INFO_H_

#if defined(__SUPA_PLATFORM_BIREN__) || defined(__BRCC__)

/*
 * Compatibility mappings for BCCL Device API.
 * Maps internal nccl_device identifiers to external bccl_device identifiers
 * so that compiled library symbols match the public bccl_device headers.
 */

// ═══════════════════════════════════════════════════════════════════════
// core.h  –  types
// ═══════════════════════════════════════════════════════════════════════
#define ncclDevComm bcclDevComm
#define ncclDevComm_t bcclDevComm_t
#define ncclTeam bcclTeam
#define ncclTeam_t bcclTeam_t
#define ncclMultimemHandle bcclMultimemHandle
#define ncclMultimemHandle_t bcclMultimemHandle_t
#define ncclDevResourceHandle bcclDevResourceHandle
#define ncclDevResourceHandle_t bcclDevResourceHandle_t
#define ncclGinSignal_t bcclGinSignal_t
#define ncclGinCounter_t bcclGinCounter_t
#define ncclLsaBarrierHandle bcclLsaBarrierHandle
#define ncclLsaBarrierHandle_t bcclLsaBarrierHandle_t
#define ncclGinBarrierHandle bcclGinBarrierHandle
#define ncclGinBarrierHandle_t bcclGinBarrierHandle_t
#define ncclLLA2AHandle bcclLLA2AHandle
#define ncclLLA2AHandle_t bcclLLA2AHandle_t
#define ncclSymPtr bcclSymPtr
#define ncclTeamTagWorld bcclTeamTagWorld
#define ncclTeamTagLsa bcclTeamTagLsa
#define ncclTeamTagRail bcclTeamTagRail
#define ncclDevCommRequirements bcclDevCommRequirements
#define ncclDevCommRequirements_t bcclDevCommRequirements_t
#define ncclDevResourceRequirements bcclDevResourceRequirements
#define ncclDevResourceRequirements_t bcclDevResourceRequirements_t
#define ncclTeamRequirements bcclTeamRequirements
#define ncclTeamRequirements_t bcclTeamRequirements_t
#define ncclCommProperties bcclCommProperties
#define ncclCommProperties_t bcclCommProperties_t
#define ncclGinType_t bcclGinType_t
#define ncclWindow_vidmem bcclWindow_vidmem
#define ncclDevCommWindowTable bcclDevCommWindowTable

#define NCCL_DEV_COMM_REQUIREMENTS_INITIALIZER BCCL_DEV_COMM_REQUIREMENTS_INITIALIZER
#define NCCL_COMM_PROPERTIES_INITIALIZER BCCL_COMM_PROPERTIES_INITIALIZER

// core.h  –  enum values (inside typedef enum blocks, not #define)
#define NCCL_GIN_TYPE_NONE BCCL_GIN_TYPE_NONE
#define NCCL_GIN_TYPE_PROXY BCCL_GIN_TYPE_PROXY
#define NCCL_GIN_TYPE_GDAKI BCCL_GIN_TYPE_GDAKI
#define NCCL_GIN_CONNECTION_NONE BCCL_GIN_CONNECTION_NONE
#define NCCL_GIN_CONNECTION_FULL BCCL_GIN_CONNECTION_FULL
#define NCCL_GIN_CONNECTION_RAIL BCCL_GIN_CONNECTION_RAIL
#define ncclGinConnectionType_t bcclGinConnectionType_t

// core.h  –  host functions
#define ncclCommQueryProperties bcclCommQueryProperties
#define ncclDevCommCreate bcclDevCommCreate
#define ncclDevCommDestroy bcclDevCommDestroy
#define ncclGetLsaMultimemDevicePointer bcclGetLsaMultimemDevicePointer
#define ncclGetMultimemDevicePointer bcclGetMultimemDevicePointer
#define ncclGetLsaDevicePointer bcclGetLsaDevicePointer
#define ncclGetPeerDevicePointer bcclGetPeerDevicePointer

// core.h  –  team functions
#define ncclTeamWorld bcclTeamWorld
#define ncclTeamLsa bcclTeamLsa
#define ncclTeamRankIsMember bcclTeamRankIsMember
#define ncclTeamRankToTeam bcclTeamRankToTeam
#define ncclTeamRankToWorld bcclTeamRankToWorld
#define ncclTeamRankToLsa bcclTeamRankToLsa
#define ncclTeamInnerFactor bcclTeamInnerFactor
#define ncclTeamOuterFactor bcclTeamOuterFactor
#define ncclTeamRankInDifference bcclTeamRankInDifference
#define ncclTeamRail bcclTeamRail

// core.h  –  window / resource functions
#define ncclGetResourceBufferOffset bcclGetResourceBufferOffset
#define ncclGetResourceBuffer bcclGetResourceBuffer
#define ncclGetLocalPointer bcclGetLocalPointer
#define ncclGetLsaPointer bcclGetLsaPointer
#define ncclGetPeerPointer bcclGetPeerPointer
#define ncclGetMultimemPointer bcclGetMultimemPointer
#define ncclGetLsaMultimemPointer bcclGetLsaMultimemPointer
#define ncclGetResourceBufferLocalPointer bcclGetResourceBufferLocalPointer
#define ncclGetResourceBufferLsaPointer bcclGetResourceBufferLsaPointer
#define ncclGetResourceBufferPeerPointer bcclGetResourceBufferPeerPointer
#define ncclGetResourceBufferMultimemPointer bcclGetResourceBufferMultimemPointer
#define ncclGetResourceBufferLsaMultimemPointer bcclGetResourceBufferLsaMultimemPointer

// ═══════════════════════════════════════════════════════════════════════
// coop.h  –  cooperative groups
// ═══════════════════════════════════════════════════════════════════════
#define ncclCoopAny bcclCoopAny
#define ncclCoopTile bcclCoopTile
#define ncclCoopThread bcclCoopThread
#define ncclCoopWarp bcclCoopWarp
#define ncclCoopLanes bcclCoopLanes
#define ncclCoopWarpSpan bcclCoopWarpSpan
#define ncclCoopCta bcclCoopCta
#define ncclCoopGetLaneMask bcclCoopGetLaneMask
#define ncclCoopIsThread bcclCoopIsThread
#define ncclCoopWithinWarp bcclCoopWithinWarp
#define ncclCoopCoalesced bcclCoopCoalesced
#define ncclCoopBcast bcclCoopBcast
#define ncclCoopBcast_WarpSpan_stash bcclCoopBcast_WarpSpan_stash
#define ncclCoopBcast_Cta_stash bcclCoopBcast_Cta_stash

// ═══════════════════════════════════════════════════════════════════════
// net_device.h  –  network device types (enum values only)
// ═══════════════════════════════════════════════════════════════════════
#define ncclNetDeviceType bcclNetDeviceType
#define NCCL_NET_DEVICE_HOST BCCL_NET_DEVICE_HOST
#define NCCL_NET_DEVICE_UNPACK BCCL_NET_DEVICE_UNPACK
#define NCCL_NET_DEVICE_GIN_PROXY BCCL_NET_DEVICE_GIN_PROXY
#define NCCL_NET_DEVICE_GIN_GDAKI BCCL_NET_DEVICE_GIN_GDAKI
#define ncclNetDeviceHandle_v7_t bcclNetDeviceHandle_v7_t
#define ncclNetDeviceHandle_v8_t bcclNetDeviceHandle_v8_t
#define ncclNetDeviceHandle_v9_t bcclNetDeviceHandle_v9_t
#define ncclNetDeviceHandle_v10_t bcclNetDeviceHandle_v10_t
#define ncclNetDeviceHandle_v11_t bcclNetDeviceHandle_v11_t
#define ncclNetDeviceHandle_t bcclNetDeviceHandle_t

// ═══════════════════════════════════════════════════════════════════════
// gin.h  –  GIN session types and functions
// ═══════════════════════════════════════════════════════════════════════
#define ncclGin_None bcclGin_None
#define ncclGin_SignalAdd bcclGin_SignalAdd
#define ncclGin_SignalInc bcclGin_SignalInc
#define ncclGin_CounterInc bcclGin_CounterInc
#define ncclGin_DescriptorSmem bcclGin_DescriptorSmem
#define ncclGin_BackendMask bcclGin_BackendMask
#define ncclGin_BackendOne bcclGin_BackendOne
#define ncclGin bcclGin
#define ncclGin_C bcclGin_C
#define ncclGin_C_init bcclGin_C_init
#define ncclGin_C_makeCtx bcclGin_C_makeCtx
#define ncclGinPut bcclGinPut
#define ncclGinSignal bcclGinSignal
#define ncclGinFlush bcclGinFlush
#define ncclGinReadCounter bcclGinReadCounter
#define ncclGinWaitCounter bcclGinWaitCounter
#define ncclGinReadSignal bcclGinReadSignal
#define ncclGinWaitSignal bcclGinWaitSignal
#define ncclGinResetCounter bcclGinResetCounter
#define ncclGinResetSignal bcclGinResetSignal
#define ncclGinPutValue bcclGinPutValue
#define ncclGinGetSignalShadowPtr bcclGinGetSignalShadowPtr

// ═══════════════════════════════════════════════════════════════════════
// gin/gin_device_common.h  –  GIN context and API templates
// ═══════════════════════════════════════════════════════════════════════
#define ncclGinCtx bcclGinCtx
#define ncclGinCtx_M bcclGinCtx_M
#define ncclGinDescriptorSmem bcclGinDescriptorSmem
#define ncclGinApi_Put bcclGinApi_Put
#define ncclGinApi_PutValue bcclGinApi_PutValue
#define ncclGinApi_GetSignalPtr bcclGinApi_GetSignalPtr
#define ncclGinApi_GetCounterPtr bcclGinApi_GetCounterPtr
#define ncclGinApi_ResetSignal bcclGinApi_ResetSignal
#define ncclGinApi_ResetCounter bcclGinApi_ResetCounter
#define ncclGinApi_Flush bcclGinApi_Flush
#define ncclGinCallImpl bcclGinCallImpl
#define ncclGinCall bcclGinCall

// ═══════════════════════════════════════════════════════════════════════
// gin/gin_device_host_common.h  –  GIN host-device common types
// ═══════════════════════════════════════════════════════════════════════
#define ncclGinGpuCtx bcclGinGpuCtx
#define ncclGinGpuCtx_t bcclGinGpuCtx_t
#define ncclGinWindow_t bcclGinWindow_t
#define ncclGinSignalOp_t bcclGinSignalOp_t
#define ncclGinSignalInc bcclGinSignalInc
#define ncclGinSignalAdd bcclGinSignalAdd

// ═══════════════════════════════════════════════════════════════════════
// gin/proxy  –  proxy backend types (enum values)
// ═══════════════════════════════════════════════════════════════════════
#define ncclGinProxyOp_t bcclGinProxyOp_t
#define ncclGinProxyOpPut bcclGinProxyOpPut
#define ncclGinProxyOpBaseMask bcclGinProxyOpBaseMask
#define ncclGinProxyOpWithInline bcclGinProxyOpWithInline
#define ncclGinProxyOpWithCounter bcclGinProxyOpWithCounter
#define ncclGinProxyOpWithSignalInc bcclGinProxyOpWithSignalInc
#define ncclGinProxyOpWithSignalAdd bcclGinProxyOpWithSignalAdd
#define ncclGinProxyOpComplMask bcclGinProxyOpComplMask
#define ncclGinProxyQword_t bcclGinProxyQword_t
#define ncclGinProxyGfdQwordIdx_t bcclGinProxyGfdQwordIdx_t
#define ncclGinProxyGfdHeader bcclGinProxyGfdHeader
#define ncclGinProxyGfdInlineLow bcclGinProxyGfdInlineLow
#define ncclGinProxyGfdInlineHigh bcclGinProxyGfdInlineHigh
#define ncclGinProxyGfdSrcOff bcclGinProxyGfdSrcOff
#define ncclGinProxyGfdSrcHandle bcclGinProxyGfdSrcHandle
#define ncclGinProxyGfdDstOff bcclGinProxyGfdDstOff
#define ncclGinProxyGfdDstHandle bcclGinProxyGfdDstHandle
#define ncclGinProxyGfdCompletion bcclGinProxyGfdCompletion
#define ncclGinProxyGfdSignalVal bcclGinProxyGfdSignalVal
#define ncclGinProxyGfdReserved bcclGinProxyGfdReserved
#define ncclGinProxyGfdQwords bcclGinProxyGfdQwords
#define ncclGinProxyGfd_t bcclGinProxyGfd_t
#define ncclGinProxyGpuCtx_t bcclGinProxyGpuCtx_t

// ═══════════════════════════════════════════════════════════════════════
// gin/gdaki  –  GDAKI backend types
// ═══════════════════════════════════════════════════════════════════════
#define ncclGinGdakiGlobalGPUBufferTable bcclGinGdakiGlobalGPUBufferTable
#define ncclGinGdakiGPUContext bcclGinGdakiGPUContext
#define ncclGinGdakiMemHandle bcclGinGdakiMemHandle

// ═══════════════════════════════════════════════════════════════════════
// barrier.h / lsa_barrier.h / gin_barrier.h  –  barrier types
// ═══════════════════════════════════════════════════════════════════════
#define ncclBarrierSession bcclBarrierSession
#define ncclBarrierSession_internal bcclBarrierSession_internal
#define ncclLsaBarrierSession bcclLsaBarrierSession
#define ncclLsaBarrierSession_internal bcclLsaBarrierSession_internal
#define ncclLsaBarrierCreateRequirement bcclLsaBarrierCreateRequirement
#define ncclGinBarrierSession bcclGinBarrierSession
#define ncclGinBarrierSession_internal bcclGinBarrierSession_internal
#define ncclGinBarrierCreateRequirement bcclGinBarrierCreateRequirement
#define ncclGinFenceLevel bcclGinFenceLevel

// ═══════════════════════════════════════════════════════════════════════
// ll_a2a.h  –  LL All-to-All types
// ═══════════════════════════════════════════════════════════════════════
#define ncclLLA2ASession bcclLLA2ASession
#define ncclLLA2ASession_internal bcclLLA2ASession_internal
#define ncclLLA2ACalcSlots bcclLLA2ACalcSlots
#define ncclLLA2ACreateRequirement bcclLLA2ACreateRequirement

// ═══════════════════════════════════════════════════════════════════════
// impl/gin__funcs.h  –  GIN implementation helpers
// ═══════════════════════════════════════════════════════════════════════
#define ncclGinInitCommon bcclGinInitCommon
#define ncclGin_isDescriptor bcclGin_isDescriptor
#define ncclGin_getDescriptor bcclGin_getDescriptor
#define ncclGin_isSignal bcclGin_isSignal
#define ncclGin_getSignalId bcclGin_getSignalId
#define ncclGin_getSignalOp bcclGin_getSignalOp
#define ncclGin_getSignalOpArg bcclGin_getSignalOpArg
#define ncclGin_isCounter bcclGin_isCounter
#define ncclGin_getCounterId bcclGin_getCounterId

// ═══════════════════════════════════════════════════════════════════════
// struct field renames
// ═══════════════════════════════════════════════════════════════════════
#define cudaDev supaDev
#define nvmlDev brmlDev

#endif // end bccl device compatibility
#endif // end include guard
