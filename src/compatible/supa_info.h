/**
 * Copyright (c) 2020-2026 Shanghai Biren Technology Co., Ltd. All rights reserved.
 * 
 */

#ifndef SUPA_INFO_H_
#define SUPA_INFO_H_

#include <supa_driver.h>

// [Diff w/ NCCL]: Need supa_runtime_api for SUPART_VERSION
#if defined(__SUPA_PLATFORM_BIREN__) || defined(__BRCC__)
#include <runtime/supa_runtime_api.h>

// Due to the inconsistency between the supa version and the cuda version, 
// the randomly adapted CUDA version numbers here are:
// supa version: 2000 to cuda version: 12090
#define SUPA_VERSION_X(version) (version / 1000)
#define SUPA_VERSION_Y(version) (version / 10 % 10)
#define SUPA_VERSION_Z(version) (version % 1000)
#define CAL_VERSOIN_NUMBER(version) (SUPA_VERSION_X(version) * 6 * 1000 + SUPA_VERSION_Y(version) * 100 + SUPA_VERSION_Z(version) * 10 + 90)

#undef CUDART_VERSION
#define CUDART_VERSION CAL_VERSOIN_NUMBER(SUPA_VERSION)

#undef CUDA_VERSION 
#define CUDA_VERSION CAL_VERSOIN_NUMBER(SUPART_VERSION)

static_assert(CUDA_VERSION == 12090, "CUDA_VERSION (mapped from SUPART_VERSION) must equal 12090");
static_assert(CUDART_VERSION == 12090, "CUDART_VERSION (mapped from SUPA_VERSION) must equal 12090");

// Calcualte BR compCap
// BR200 compCap(20) + 70 = 90, BR2XX compCap(2X) + 70=9X, BR300 compCap(30) + 70 = 100
#define BR_COMPCAP_BIAS 70
#define CAL_BR_COMPCAP(major, minor) (major * 10 + minor + BR_COMPCAP_BIAS)

#undef __CUDACC__ 
#define __CUDACC__ __SUPACC__

// CUDA launch parameters and attributes
#define CU_LAUNCH_PARAM_BUFFER_POINTER SU_LAUNCH_PARAM_BUFFER_POINTER
#define CU_LAUNCH_PARAM_BUFFER_SIZE SU_LAUNCH_PARAM_BUFFER_SIZE
#define CU_LAUNCH_PARAM_END SU_LAUNCH_PARAM_END
#define CU_LAUNCH_ATTRIBUTE_CLUSTER_DIMENSION SU_LAUNCH_ATTRIBUTE_CLUSTER_DIMENSION
#define CU_LAUNCH_ATTRIBUTE_CLUSTER_SCHEDULING_POLICY_PREFERENCE SU_LAUNCH_ATTRIBUTE_CLUSTER_SCHEDULING_POLICY_PREFERENCE
#define CU_LAUNCH_ATTRIBUTE_MEM_SYNC_DOMAIN SU_LAUNCH_ATTRIBUTE_MEM_SYNC_DOMAIN
#define CU_LAUNCH_ATTRIBUTE_LAUNCH_COMPLETION_EVENT SU_LAUNCH_ATTRIBUTE_LAUNCH_COMPLETION_EVENT
#define CU_LAUNCH_ATTRIBUTE_PROGRAMMATIC_STREAM_SERIALIZATION SU_LAUNCH_ATTRIBUTE_PROGRAMMATIC_STREAM_SERIALIZATION
#define CU_LAUNCH_ATTRIBUTE_NVLINK_UTIL_CENTRIC_SCHEDULING SU_LAUNCH_ATTRIBUTE_NVLINK_UTIL_CENTRIC_SCHEDULING

// CUDA context attributes
#define CU_CTX_SCHED_SPIN SU_CTX_SCHED_SPIN
#define CU_CTX_MAP_HOST SU_CTX_MAP_HOST

// CUDA stream memory operations
#define CU_STREAM_MEM_OP_WAIT_VALUE_32 SU_STREAM_MEM_OP_WAIT_VALUE_32
#define CU_STREAM_WAIT_VALUE_EQ SU_STREAM_WAIT_VALUE_EQ
#define CU_STREAM_MEM_OP_WRITE_VALUE_32 SU_STREAM_MEM_OP_WRITE_VALUE_32
#define CU_STREAM_WRITE_VALUE_DEFAULT SU_STREAM_WRITE_VALUE_DEFAULT
#define CU_STREAM_MEM_OP_WAIT_VALUE_64 SU_STREAM_MEM_OP_WAIT_VALUE_64
#define CU_STREAM_MEM_OP_WRITE_VALUE_64 SU_STREAM_MEM_OP_WRITE_VALUE_64
#define CU_STREAM_WAIT_VALUE_GEQ SU_STREAM_WAIT_VALUE_GEQ

// CUDA pointer attributes
#define CU_POINTER_ATTRIBUTE_IS_LEGACY_CUDA_IPC_CAPABLE SU_POINTER_ATTRIBUTE_IS_LEGACY_SUPA_IPC_CAPABLE
#define CU_POINTER_ATTRIBUTE_SYNC_MEMOPS SU_POINTER_ATTRIBUTE_SYNC_MEMOPS
#define CU_POINTER_ATTRIBUTE_DEVICE_ORDINAL SU_POINTER_ATTRIBUTE_DEVICE_ORDINAL
#define CU_POINTER_ATTRIBUTE_ALLOWED_HANDLE_TYPES SU_POINTER_ATTRIBUTE_ALLOWED_HANDLE_TYPES

// CUDA device attributes
#define CU_DEVICE_ATTRIBUTE_DMA_BUF_SUPPORTED SU_DEVICE_ATTRIBUTE_DMA_BUF_SUPPORTED
#define CU_DEVICE_ATTRIBUTE_GPU_DIRECT_RDMA_WITH_CUDA_VMM_SUPPORTED SU_DEVICE_ATTRIBUTE_GPU_DIRECT_RDMA_WITH_SUPA_VMM_SUPPORTED
#define CU_DEVICE_ATTRIBUTE_HANDLE_TYPE_FABRIC_SUPPORTED SU_DEVICE_ATTRIBUTE_HANDLE_TYPE_FABRIC_SUPPORTED
#define CU_DEVICE_ATTRIBUTE_MULTICAST_SUPPORTED SU_DEVICE_ATTRIBUTE_MULTICAST_SUPPORTED
#define CU_DEVICE_ATTRIBUTE_VIRTUAL_MEMORY_MANAGEMENT_SUPPORTED SU_DEVICE_ATTRIBUTE_VIRTUAL_MEMORY_MANAGEMENT_SUPPORTED
#define CU_DEVICE_ATTRIBUTE_HOST_NUMA_ID SU_DEVICE_ATTRIBUTE_HOST_NUMA_ID

// CUDA memory access flags
#define CU_MEM_ACCESS_FLAGS_PROT_READWRITE SU_MEM_ACCESS_FLAGS_PROT_READWRITE

// CUDA memory handle types
#define CU_MEM_HANDLE_TYPE_NONE SU_MEM_HANDLE_TYPE_NONE
#define CU_MEM_HANDLE_TYPE_FABRIC SU_MEM_HANDLE_TYPE_FABRIC
#define CU_MEM_HANDLE_TYPE_POSIX_FILE_DESCRIPTOR SU_MEM_HANDLE_TYPE_POSIX_FILE_DESCRIPTOR
#define CU_MEM_HANDLE_TYPE_WIN32 SU_MEM_HANDLE_TYPE_WIN32
#define CU_MEM_HANDLE_TYPE_WIN32_KMT SU_MEM_HANDLE_TYPE_WIN32_KMT

// CUDA memory range handle types
#define CU_MEM_RANGE_HANDLE_TYPE_DMA_BUF_FD SU_MEM_RANGE_HANDLE_TYPE_DMA_BUF_FD
#define CU_MEM_RANGE_FLAG_DMA_BUF_MAPPING_TYPE_PCIE SU_MEM_RANGE_FLAG_DMA_BUF_MAPPING_TYPE_PCIE

// CUDA memory allocation types
#define CU_MEM_ALLOCATION_TYPE_PINNED SU_MEM_ALLOCATION_TYPE_PINNED
#define CU_MEM_ALLOCATION_TYPE_MAX SU_MEM_ALLOCATION_TYPE_MAX

// CUDA memory allocation granularity
#define CU_MEM_ALLOC_GRANULARITY_MINIMUM SU_MEM_ALLOC_GRANULARITY_MINIMUM
#define CU_MEM_ALLOC_GRANULARITY_RECOMMENDED SU_MEM_ALLOC_GRANULARITY_RECOMMENDED
#define CU_MULTICAST_GRANULARITY_RECOMMENDED SU_MULTICAST_GRANULARITY_RECOMMENDED

// CUDA memory location types
#define CU_MEM_LOCATION_TYPE_DEVICE SU_MEM_LOCATION_TYPE_DEVICE
#define CU_MEM_LOCATION_TYPE_HOST_NUMA SU_MEM_LOCATION_TYPE_HOST_NUMA

// CUDA cluster scheduling policies
#define CU_CLUSTER_SCHEDULING_POLICY_SPREAD SU_CLUSTER_SCHEDULING_POLICY_SPREAD

// CUDA host allocation flags
#define CU_MEMHOSTALLOC_WRITECOMBINED SU_MEMHOSTALLOC_WRITECOMBINED

// CUDA types
#define CUstreamBatchMemOpParams SUstreamBatchMemOpParams
#define CUfunction SUfunction
#define CUpointer_attribute SUpointer_attribute
#define CUmemRangeHandleType SUmemRangeHandleType
#define CUlaunchConfig SUlaunchConfig
#define CUlaunchAttribute SUlaunchAttribute
#define CUlaunchMemSyncDomain SUlaunchMemSyncDomain
#define CUdevice SUdevice
#define CUcontext SUcontext
#define CUdeviceptr SUdeviceptr
#define CUresult SUresult
#define CUstream SUstream
#define CUevent SUevent
#define CUdevice_attribute SUdevice_attribute
#define CUmemAllocationHandleType SUmemAllocationHandleType
#define CUmemGenericAllocationHandle SUmemGenericAllocationHandle
#define CUmemAccessDesc SUmemAccessDesc
#define CUmemLocation SUmemLocation
#define CUmemAllocationProp SUmemAllocationProp
#define CUmulticastObjectProp SUmulticastObjectProp
#define CUmemFabricHandle SUmemFabricHandle

// CUDA graph types
#define cudaGraph_t supaGraph_t
#define cudaGraphNode_t supaGraphNode_t
#define cudaGraphEdgeData supaGraphEdgeData
#define cudaGraphExec_t supaGraphExec_t

// CUDA graph functions
#define cudaGraphAddDependencies supaGraphAddDependencies
#define cudaGraphAddDependencies_v2 supaGraphAddDependencies_v2
#define cudaGraphAddEventRecordNode supaGraphAddEventRecordNode
#define cudaGraphUserObjectMove supaGraphUserObjectMove
#define cudaGraphRetainUserObject supaGraphRetainUserObject
#define cudaGraphInstantiate(exec, graph, errLog, logSize, flags) supaGraphInstantiate(exec, graph, flags)
#define cudaGraphLaunch supaGraphLaunch
#define cudaGraphExecDestroy supaGraphExecDestroy
#define cudaGraphDestroy supaGraphDestroy
#define cudaStreamBeginCapture supaStreamBeginCapture
#define cudaStreamEndCapture supaStreamEndCapture

// Event timing / query (all_reduce test timing loop)
#define cudaEventElapsedTime supaEventElapsedTime
#define cudaStreamQuery supaStreamQuery

// Host memory / device info
#define cudaMemGetInfo supaMemGetInfo

// CUDA stream capture types
#define cudaStreamCaptureStatus supaStreamCaptureStatus
#define cudaStreamCaptureStatusNone supaStreamCaptureStatusNone
#define cudaStreamCaptureStatusActive supaStreamCaptureStatusActive

// CUDA stream capture functions
#define cudaStreamGetCaptureInfo supaStreamGetCaptureInfo
#define cudaStreamGetCaptureInfo_v2 supaStreamGetCaptureInfo_v2
#define cudaStreamGetCaptureInfo_v3 supaStreamGetCaptureInfo_v3
#define cudaStreamIsCapturing supaStreamIsCapturing
#define cudaStreamSetCaptureDependencies supaStreamSetCaptureDependencies
#define cudaStreamUpdateCaptureDependencies supaStreamUpdateCaptureDependencies
#define cudaStreamUpdateCaptureDependencies_v2 supaStreamUpdateCaptureDependencies_v2
#define cudaStreamCaptureMode supaStreamCaptureMode
#define cudaStreamCaptureModeRelaxed supaStreamCaptureModeRelaxed
#define cudaStreamCaptureModeGlobal supaStreamCaptureModeGlobal
#define cudaStreamCaptureModeThreadLocal supaStreamCaptureModeThreadLocal
#define cudaErrorCaptureUnsupported supaErrorCaptureUnsupported

// CUDA user object types and functions
#define cudaUserObject_t supaUserObject_t
#define cudaUserObjectNoDestructorSync supaUserObjectNoDestructorSync
#define cudaUserObjectCreate supaUserObjectCreate

// CUDA memcpy flags
#define cudaMemcpySrcAccessOrderStream supaMemcpySrcAccessOrderStream
#define cudaMemcpyFlagPreferOverlapWithCompute supaMemcpyFlagPreferOverlapWithCompute
#define cudaMemcpyAttributes supaMemcpyAttributes
#define cudaMemcpyDeviceToDevice supaMemcpyDeviceToDevice
#define cudaMemcpyDeviceToHost supaMemcpyDeviceToHost
#define cudaMemcpyHostToDevice supaMemcpyHostToDevice
#define cudaMemcpyHostToHost supaMemcpyHostToHost
#define cudaMemcpyDefault supaMemcpyDefault

// CUDA memcpy functions
#define cudaMemcpyBatchAsync supaMemcpyBatchAsync

// CUDA error codes
#define CUDA_ERROR_NOT_PERMITTED SUPA_ERROR_NOT_SUPPORTED
#define CUDA_ERROR_NOT_SUPPORTED SUPA_ERROR_NOT_SUPPORTED
#define CUDA_ERROR_INVALID_VALUE SUPA_ERROR_INVALID_VALUE
#define CUDA_SUCCESS SUPA_SUCCESS
#define cudaSuccess supaSuccess
#define cudaErrorMemoryAllocation supaErrorMemoryAllocation
#define cudaErrorInvalidValue supaErrorInvalidValue
#define cudaErrorInvalidDevice supaErrorInvalidDevice
#define cudaErrorInvalidMemcpyDirection supaErrorInvalidMemcpyDirection
#define cudaErrorNotReady supaErrorNotReady
#define CUDA_ERROR_NOT_INITIALIZED SUPA_ERROR_NOT_INITIALIZED
#define cudaErrorPeerAccessAlreadyEnabled supaErrorPeerAccessAlreadyEnabled
#define cudaErrorLossyQuery supaErrorLossyQuery
#define cudaErrorHostMemoryAlreadyRegistered supaErrorHostMemoryAlreadyRegistered

// CUDA Driver API functions
#define cuDeviceGet suDeviceGet
#define cuDeviceGetAttribute suDeviceGetAttribute
#define cuGetErrorString suGetErrorString
#define cuGetErrorName suGetErrorName
#define cuMemGetAddressRange suMemGetAddressRange
#define cuCtxCreate suCtxCreate_v3
#define cuCtxDestroy suCtxDestroy
#define cuCtxGetCurrent suCtxGetCurrent
#define cuCtxSetCurrent suCtxSetCurrent
#define cuCtxGetDevice suCtxGetDevice
#define cuPointerGetAttribute suPointerGetAttribute
#define pfn_cuPointerGetAttribute suPointerGetAttribute
#define cuLaunchKernel suLaunchKernel
#define cuLaunchKernelEx suLaunchKernelEx
#define pfn_cuLaunchKernel suLaunchKernel
#define pfn_cuGetErrorString suGetErrorString
#define pfn_cuDeviceGet suDeviceGet
#define pfn_cuDeviceGetAttribute suDeviceGetAttribute
#define pfn_cuMemUnmap suMemUnmap
#define pfn_cuMemMap suMemMap
#define pfn_cuMemSetAccess suMemSetAccess
#define pfn_cuMemRelease suMemRelease
#define pfn_cuMemCreate suMemCreate
#define pfn_cuStreamBatchMemOp suStreamBatchMemOp
#define pfn_cuCtxGetCurrent cuCtxGetCurrent
#define cuPointerSetAttribute suPointerSetAttribute
#define cuDeviceGetAttribute_t suDeviceGetAttribute_t
#define cuPointerSetAttribute_t suPointerSetAttribute_t
#define cuCtxGetCurrent_t suCtxGetCurrent_t
#define pfn_cuMemGetHandleForAddressRange cuMemGetHandleForAddressRange

// CUDA memory management API functions
#define cuMemAddressReserve suMemAddressReserve
#define pfn_cuMemAddressReserve suMemAddressReserve
#define cuMemAddressFree suMemAddressFree
#define pfn_cuMemAddressFree suMemAddressFree
#define cuMemCreate suMemCreate
#define cuMemGetAllocationGranularity suMemGetAllocationGranularity
#define pfn_cuMemGetAllocationGranularity suMemGetAllocationGranularity
#define cuMemExportToShareableHandle suMemExportToShareableHandle
#define pfn_cuMemExportToShareableHandle suMemExportToShareableHandle
#define cuMemImportFromShareableHandle suMemImportFromShareableHandle
#define pfn_cuMemImportFromShareableHandle suMemImportFromShareableHandle
#define cuMemMap suMemMap
#define cuMemRelease suMemRelease
#define cuMemRetainAllocationHandle suMemRetainAllocationHandle
#define pfn_cuMemRetainAllocationHandle suMemRetainAllocationHandle
#define cuMemSetAccess suMemSetAccess
#define cuMemUnmap suMemUnmap
#define cuMemGetAllocationPropertiesFromHandle suMemGetAllocationPropertiesFromHandle
#define pfn_cuMemGetAllocationPropertiesFromHandle cuMemGetAllocationPropertiesFromHandle
#define cuMemGetHandleForAddressRange suMemGetHandleForAddressRange
#define pfn_cuMemGetAddressRange suMemGetAddressRange

// NVLink multicast functions
#define cuMulticastAddDevice suMulticastAddDevice
#define cuMulticastBindMem suMulticastBindMem
#define cuMulticastBindAddr suMulticastBindAddr
#define cuMulticastCreate suMulticastCreate
#define cuMulticastGetGranularity suMulticastGetGranularity
#define cuMulticastUnbind suMulticastUnbind

// CUDA stream operations
#define cuStreamBatchMemOp suStreamBatchMemOp
#define cuStreamWaitValue32 suStreamWaitValue32
#define cuStreamWaitValue64 suStreamWaitValue64
#define cuStreamWriteValue32 suStreamWriteValue32
#define cuStreamWriteValue64 suStreamWriteValue64

// CUDA Runtime API functions
#define cudaGetErrorString supaGetErrorString
#define cudaThreadExchangeStreamCaptureMode supaThreadExchangeStreamCaptureMode
#define cudaHostAlloc supaHostAlloc
#define cudaHostAllocMapped supaHostAllocMapped
#define cudaFreeHost supaFreeHost
#define cudaStreamCreateWithFlags supaStreamCreateWithFlags
#define cudaStreamNonBlocking supaStreamNonBlocking
#define cudaMemsetAsync supaMemsetAsync
#define cudaEventQuery supaEventQuery
#define cudaGetDevice supaGetDevice
#define cudaDriverGetVersion supaDriverGetVersion
#define cudaSetDevice supaSetDevice
#define cudaGetDeviceCount supaGetDeviceCount
#define cudaMalloc supaMalloc
#define cudaFree supaFree
#define cudaMemcpy supaMemcpy
#define cudaMemcpyAsync supaMemcpyAsync
#define cudaEventCreate supaEventCreate
#define cudaEventDestroy supaEventDestroy
#define cudaEventRecord supaEventRecord
#define cudaEventSynchronize supaEventSynchronize
#define cudaStreamCreate supaStreamCreate
#define cudaStreamDestroy supaStreamDestroy
#define cudaStreamSynchronize supaStreamSynchronize
#define cudaDeviceSynchronize supaDeviceSynchronize
#define cudaDeviceReset supaDeviceReset
#define cudaGetLastError supaGetLastError
#define cudaFuncSetAttribute supaFuncSetAttribute
#define cudaMallocAsync supaMallocAsync
#define cudaEventCreateWithFlags supaEventCreateWithFlags
#define cudaStreamWaitEvent supaStreamWaitEvent
#define cudaGetFuncBySymbol supaGetFuncBySymbol
#define cudaMemPoolDestroy supaMemPoolDestroy
#define cudaMemPoolCreate supaMemPoolCreate
#define cudaMemPoolSetAttribute supaMemPoolSetAttribute
#define cudaGetDeviceProperties supaGetDeviceProperties
#define cudaDeviceGetAttribute supaDeviceGetAttribute
#define cudaDeviceSetLimit supaDeviceSetLimit
#define cudaIpcCloseMemHandle supaIpcCloseMemHandle
#define cudaFreeAsync supaFreeAsync
#define cudaMallocFromPoolAsync supaMallocFromPoolAsync
#define cudaHostRegister supaHostRegister
#define cudaHostUnregister supaHostUnregister
#define cudaHostGetDevicePointer supaHostGetDevicePointer
#define cudaIpcGetMemHandle supaIpcGetMemHandle
#define cudaIpcOpenMemHandle supaIpcOpenMemHandle
#define cudaRuntimeGetVersion supaRuntimeGetVersion
#define cudaDeviceGetByPCIBusId supaDeviceGetByPCIBusId
#define cudaHostRegisterIoMemory supaHostRegisterIoMemory
#define cudaMemset supaMemset
#define cudaDeviceEnablePeerAccess supaDeviceEnablePeerAccess
#define cudaDeviceCanAccessPeer supaDeviceCanAccessPeer
#define cudaDeviceGetPCIBusId supaDeviceGetPCIBusId
#define cudaLaunchMemSyncDomainRemote supaLaunchMemSyncDomainRemote
#define cudaDevAttrGPUDirectRDMASupported supaDevAttrGPUDirectRDMASupported

// CUDA Runtime types and constants
#define cudaError_t supaError_t
#define cudaStream_t supaStream_t
#define cudaEvent_t supaEvent_t
#define cudaHostFn_t supaHostFn_t
#define cudaLaunchHostFunc supaLaunchHostFunc
#define CUDART_CB SUPA_CB
#define cudaFuncAttributes supaFuncAttributes
#define cudaFuncGetAttributes supaFuncGetAttributes
#define cudaFuncAttributePreferredSharedMemoryCarveout supaFuncAttributePreferredSharedMemoryCarveout
#define cudaFuncAttributeMaxDynamicSharedMemorySize supaFuncAttributeMaxDynamicSharedMemorySize
#define cudaMemPoolProps supaMemPoolProps
#define cudaMemAllocationTypePinned supaMemAllocationTypePinned
#define cudaMemHandleTypeNone supaMemHandleTypeNone
#define cudaMemLocationTypeDevice supaMemLocationTypeDevice
#define cudaMemPoolAttrReleaseThreshold supaMemPoolAttrReleaseThreshold
#define cudaDevAttrMaxSharedMemoryPerBlockOptin supaDevAttrMaxSharedMemoryPerBlockOptin
#define cudaDevAttrComputeCapabilityMajor supaDevAttrComputeCapabilityMajor
#define cudaDevAttrComputeCapabilityMinor supaDevAttrComputeCapabilityMinor
#define cudaLimitStackSize supaLimitStackSize
#define cudaPointerAttributes supaPointerAttributes
#define cudaMemoryTypeDevice supaMemoryTypeDevice
#define cudaPointerGetAttributes supaPointerGetAttributes
#define cudaHostRegisterPortable supaHostRegisterPortable
#define cudaHostRegisterMapped supaHostRegisterMapped
#define cudaIpcMemLazyEnablePeerAccess supaIpcMemLazyEnablePeerAccess
#define cudaLaunchKernel supaLaunchKernel

// CUDA IPC types
#define cudaIpcMemHandle_t supaIpcMemHandle_t
#define cudaIpcEventHandle_t supaIpcEventHandle_t

// CUDA memory pool types
#define cudaMemPool_t supaMemPool_t
#define cudaMemAllocationHandleType supaMemAllocationHandleType
#define cudaMemLocation supaMemLocation
#define cudaMemAllocationProp supaMemAllocationProp
#define cudaMemAccessDesc supaMemAccessDesc

// CUDA texture reference types
#define textureReference supaTextureReference
#define cudaTextureObject_t supaTextureObject_t
#define cudaTextureDesc supaTextureDesc
#define cudaResourceDesc supaResourceDesc
#define cudaResourceViewDesc supaResourceViewDesc

// CUDA surface reference types
#define surfaceReference supaSurfaceReference
#define cudaSurfaceObject_t supaSurfaceObject_t

// CUDA device management
#define cudaDeviceProp supaDeviceProp
#define cudaDeviceLimit supaDeviceLimit
#define cudaSharedMemConfig supaSharedMemConfig
#define cudaComputeMode supaComputeMode

// CUDA event types
#define cudaEventTimingDisabled supaEventTimingDisabled
#define cudaEventDefault supaEventDefault
#define cudaEventBlockingSync supaEventBlockingSync
#define cudaEventDisableTiming supaEventDisableTiming
#define cudaEventInterprocess supaEventInterprocess
#define cudaEventWaitExternal supaEventWaitExternal

// CUDA stream types
#define cudaStreamDefault supaStreamDefault
#define cudaStreamNonBlocking supaStreamNonBlocking
#define cudaStreamPerThread supaStreamPerThread

// NVIDIA NVTX functions and types
#define nvtxDomainHandle_t brtxDomainHandle_t
#define nvtxPayloadSchemaRegister brtxPayloadSchemaRegister
#define nvtxDomainRangePushEx brtxDomainRangePushEx
#define nvtxDomainRangePop brtxDomainRangePop
#define nvtxRangePopPayload brtxRangePopPayload
#define nvtxPayloadSchema_t brtxPayloadSchema_t
#define nvtxPayloadSchemaAttr_t brtxPayloadSchemaAttr_t
#define nvtxPayloadData_t brtxPayloadData_t

// NVML types and constants
#define nvmlDevice_st brmlDevice_st
#define nvmlReturn_t brmlReturn_t
#define nvmlEnableState_t brmlEnableState_t
#define nvmlNvLinkCapability_t brmlNvLinkCapability_t
#define nvmlPciInfo_t brmlPciInfo_t
#define nvmlGpuP2PStatus_t brmlGpuP2PStatus_t

#define NVML_SUCCESS BRML_SUCCESS
#define NVML_ERROR_UNINITIALIZED BRML_ERROR_UNINITIALIZED
#define NVML_ERROR_INVALID_ARGUMENT BRML_ERROR_INVALID_ARGUMENT
#define NVML_ERROR_NOT_SUPPORTED BRML_ERROR_NOT_SUPPORTED
#define NVML_ERROR_NO_PERMISSION BRML_ERROR_NO_PERMISSION
#define NVML_ERROR_ALREADY_INITIALIZED BRML_ERROR_ALREADY_INITIALIZED
#define NVML_ERROR_NOT_FOUND BRML_ERROR_NOT_FOUND
#define NVML_ERROR_INSUFFICIENT_SIZE BRML_ERROR_INSUFFICIENT_SIZE
#define NVML_ERROR_INSUFFICIENT_POWER BRML_ERROR_INSUFFICIENT_POWER
#define NVML_ERROR_DRIVER_NOT_LOADED BRML_ERROR_DRIVER_NOT_LOADED
#define NVML_ERROR_TIMEOUT BRML_ERROR_TIMEOUT
#define NVML_ERROR_IRQ_ISSUE BRML_ERROR_IRQ_ISSUE
#define NVML_ERROR_LIBRARY_NOT_FOUND BRML_ERROR_LIBRARY_NOT_FOUND
#define NVML_ERROR_FUNCTION_NOT_FOUND BRML_ERROR_FUNCTION_NOT_FOUND
#define NVML_ERROR_CORRUPTED_INFOROM BRML_ERROR_CORRUPTED_INFOROM
#define NVML_ERROR_GPU_IS_LOST BRML_ERROR_GPU_IS_LOST
#define NVML_ERROR_RESET_REQUIRED BRML_ERROR_RESET_REQUIRED
#define NVML_ERROR_OPERATING_SYSTEM BRML_ERROR_OPERATING_SYSTEM
#define NVML_ERROR_LIB_RM_VERSION_MISMATCH BRML_ERROR_LIB_RM_VERSION_MISMATCH
#define NVML_ERROR_IN_USE BRML_ERROR_IN_USE
#define NVML_ERROR_UNKNOWN BRML_ERROR_UNKNOWN

#define NVML_FEATURE_DISABLED BRML_FEATURE_DISABLED
#define NVML_FEATURE_ENABLED BRML_FEATURE_ENABLED

#define NVML_NVLINK_CAP_P2P_SUPPORTED BRML_NVLINK_CAP_P2P_SUPPORTED
#define NVML_NVLINK_CAP_SYSMEM_ACCESS BRML_NVLINK_CAP_SYSMEM_ACCESS
#define NVML_NVLINK_CAP_P2P_ATOMICS BRML_NVLINK_CAP_P2P_ATOMICS
#define NVML_NVLINK_CAP_SYSMEM_ATOMICS BRML_NVLINK_CAP_SYSMEM_ATOMICS
#define NVML_NVLINK_CAP_SLI_BRIDGE BRML_NVLINK_CAP_SLI_BRIDGE
#define NVML_NVLINK_CAP_VALID BRML_NVLINK_CAP_VALID
#define NVML_NVLINK_CAP_COUNT BRML_NVLINK_CAP_COUNT

#define NVML_P2P_STATUS_OK BRML_P2P_STATUS_OK
#define NVML_P2P_STATUS_CHIPSET_NOT_SUPPORED BRML_P2P_STATUS_CHIPSET_NOT_SUPPORED
#define NVML_P2P_STATUS_GPU_NOT_SUPPORTED BRML_P2P_STATUS_GPU_NOT_SUPPORTED
#define NVML_P2P_STATUS_IOH_TOPOLOGY_NOT_SUPPORTED BRML_P2P_STATUS_IOH_TOPOLOGY_NOT_SUPPORTED
#define NVML_P2P_STATUS_DISABLED_BY_REGKEY BRML_P2P_STATUS_DISABLED_BY_REGKEY

// CUDA data types
#define __CUDA_BF16_TYPES_EXIST__ __SUPA_BF16_TYPES_EXIST__
#define __CUDA_FP8_TYPES_EXIST__ __SUPA_FP8_TYPES_EXIST__
#define __nv_bfloat16 __br_bfloat16
#define __nv_fp8_e4m3 __br_fp8_e4m3
#define __nv_fp8_e5m2 __br_fp8_e5m2
#define __nv_fp8_storage_t __br_fp8_storage_t
#define __nv_bfloat162 __br_bfloat162
#define __nv_fp8x2_e4m3 __br_fp8x2_e4m3
#define __nv_fp8x4_e4m3 __br_fp8x4_e4m3
#define __nv_fp8x2_e5m2 __br_fp8x2_e5m2
#define __nv_fp8x4_e5m2 __br_fp8x4_e5m2

// CUDA conversion functions
#define __nv_cvt_float_to_fp8 __br_cvt_float_to_fp8
#define __nv_cvt_fp8_to_halfraw __br_cvt_fp8_to_halfraw

// CUDA constants
#define __NV_SATFINITE __BR_SATFINITE
#define __NV_E4M3 __BR_E4M3
#define __NV_E5M2 __BR_E5M2

// CUDA error handling macros
// #define CUDACHECK SUPACHECK
// #define CUCHECK SUCHECK
// #define CUCHECKIGNORE SUCHECKIGNORE
// #define CUCHECKGOTO SUCHECKGOTO
// #define CUCHECKTHREAD SUCHECKTHREAD
// #define CUCALL SUCALL

// CUDA function pointer macros
// #define CUPFN(symbol) pfn_##symbol
// #define DECLARE_CUDA_PFN_EXTERN(symbol,version) extern PFN_##symbol##_v##version pfn_##symbol
// #define DECLARE_CUDA_PFN(symbol,version) PFN_##symbol##_v##version pfn_##symbol

// CUDA driver minimum version
//#define CUDA_DRIVER_MIN_VERSION SUPA_DRIVER_MIN_VERSION

// CUDA IPC constants
// #define CU_IPC_HANDLE_SIZE BR_IPC_HANDLE_SIZE

// NVLink related types
// #define CUmemFabricHandle_v1 SUmemFabricHandle_v1

// MNNVL types
// #define NCCL_TOPO_PATTERN_NVLS NCCL_TOPO_PATTERN_BRNVL

// CUDA version checks
// #define CUDART_VERSION SUPART_VERSION
// #define CUDA_VERSION SUPA_VERSION

// ─── bccl-tests addition: cuda:: namespace alias ───
// Upstream nccl-tests v2.20.0 uses cuda::memory_order_* / cuda::thread_scope
// (libcu++ atomic semantics) in device kernels. brcc has no libcu++; the SUPA
// equivalents live in namespace supa (defined via <bccl_device/supa_atomic.h>,
// pulled in by nccl_device.h -> bccl_device.h). A namespace alias is the only
// way to translate a qualified name — a #define cannot rewrite `cuda::x`.
// The alias is harmless if unused; supa itself never declares `cuda`.
#if defined(__cplusplus)
namespace cuda = supa;
#endif

#else
#undef  CAL_VERSOIN_NUMBER
#define CAL_VERSOIN_NUMBER(version) version
#endif
#endif // SUPA_INFO_H_
