#
# Copyright (c) 2015-2025, NVIDIA CORPORATION. All rights reserved.
# Copyright (c) 2024-2026 Shanghai Biren Technology Co., Ltd. All rights reserved.
#
# See LICENSE.txt for license information
#
BIREN_PLATFORM ?= 1
PREFIX ?= /usr/local
VERBOSE ?= 0
DEBUG ?= 0
# [Diff w/ NCCL]: This file supports two toolchains behind a single switch:
#   BIREN_PLATFORM=1 (default) -> Biren SUPA/brcc + BCCL
#   BIREN_PLATFORM=0           -> upstream NVIDIA CUDA/nvcc + NCCL
# Each branch defines its own toolchain variables (BRCC/BRCCUFLAGS/BRLDFLAGS
# vs NVCC/NVCUFLAGS/NVLDFLAGS, etc.).
ifeq ($(BIREN_PLATFORM),1)
CODE_COVERAGE ?= 0
BIREN_HOME ?= /usr/local/birensupa/base/latest
SUPA_HOME ?= $(BIREN_HOME)/supa
BCCL_HOME ?= $(BIREN_HOME)/bccl
BR_ARCH ?= arch_20
# [Diff w/ NCCL]: brcc supports multi-arch via comma-separated --supa-gpu-arch
# (e.g. arch_20,arch_21). Default is the single arch_20 that BCCL/SUPA currently target.
BRCC_GENCODE ?=
SUPA_LIB ?= $(SUPA_HOME)/lib
SUPA_INC ?= $(SUPA_HOME)/include
# [Diff w/ NCCL]: Biren's cccl equivalent is supaccl package, installed
# at $(BIREN_HOME)/supaccl/include.
SUPACCL_INC ?= $(BIREN_HOME)/supaccl/include
SURAND_INC ?= $(BIREN_HOME)/surand/include
BCCL_INC ?= $(BCCL_HOME)/include
BCCL_LIB ?= $(BCCL_HOME)/lib
BRCC_DEVICE_INC ?= $(BIREN_HOME)/brcc_device/include
BRCC ?= $(BIREN_HOME)/brcc/bin/brcc
BRCC_LIB ?= $(abspath $(dir $(BRCC))/../lib)
SUPARTLIB ?= supart
SUPALIB ?= supa
SRC_DIR ?= .
BCCL_TESTS_SHIM_INC := -I$(SRC_DIR)/compatible/shim -I$(SRC_DIR)/compatible

SUPA_VERSION = $(strip $(shell which $(BRCC) >/dev/null && $(BRCC) --version | grep -o '[0-9]\+\.[0-9]\+' | head -1))
SUPA_MAJOR = $(shell echo $(SUPA_VERSION) | cut -d "." -f 1)

# [Diff w/ NCCL]: nccl gates C++ standard on CUDA major version (c++17 for >= 13,
# else c++14); bccl always requires c++17, so pin it unconditionally.
CXXSTD ?= -std=c++17

# BRCC_SUPA_ARCH picks BRCC_GENCODE when set, else falls back to the single
# BR_ARCH (so `make BR_ARCH=arch_21` still works as a single-arch override).
BRCC_SUPA_ARCH := $(if $(strip $(BRCC_GENCODE)),$(BRCC_GENCODE),$(BR_ARCH))
USE_MIRA ?= true
BRCC_ARCH_FLAGS := -x supa --supa-gpu-arch=$(BRCC_SUPA_ARCH) -use-mira=$(USE_MIRA)
BRCC_LINK_ARCH_FLAGS := --supa-link -fgpu-rdc --supa-gpu-arch=$(BRCC_SUPA_ARCH) -use-mira=$(USE_MIRA)

BRCCUFLAGS  := $(CXXSTD) -I$(BRCC_DEVICE_INC) $(BRCC_ARCH_FLAGS) -I$(SUPA_INC) -I$(SUPACCL_INC) -I$(SURAND_INC) $(BCCL_TESTS_SHIM_INC) -I$(BCCL_INC) -soft-fp64
# [Diff w/ NCCL]: Define __CUDA_ARCH__ for device compilation only. brcc does not
# predefine __CUDA_ARCH__ (unlike nvcc); test device kernels gate code paths on it.
# -Xarch_device passes the define to the device pass only — the host pass does not see it,
# so __CUDA_ARCH__ stays undefined in host code. Derive from the brcc-builtin __SUPA_ARCH__
# (200 for BR200) so the mapping tracks the target arch: __CUDA_ARCH__ = __SUPA_ARCH__+700.
BRCCUFLAGS  += -Xarch_device -D__CUDA_ARCH__=__SUPA_ARCH__+700
CXXFLAGS    := $(CXXSTD)
HOST_CXXFLAGS :=

LDFLAGS    := -L${SUPA_LIB} -l${SUPARTLIB} -l${SUPALIB} -lrt
BRLDFLAGS  := -L${SUPA_LIB} -l${SUPARTLIB} -l${SUPALIB} -L${BRCC_LIB} -lrt -pthread

ifeq ($(DEBUG), 0)
BRCCUFLAGS += -O3 -g
HOST_CXXFLAGS += -O3 -g
else
BRCCUFLAGS += -O0 -g -DDEBUG
HOST_CXXFLAGS += -O0 -g -ggdb3
endif

ifeq ($(CODE_COVERAGE), 1)
BRCCUFLAGS += --coverage -fprofile-arcs -ftest-coverage
BRCC_LINK_ARCH_FLAGS += --coverage
HOST_CXXFLAGS += --coverage -fprofile-arcs -ftest-coverage
endif

HOST_CXXFLAGS := $(CXXSTD) $(HOST_CXXFLAGS)

ifneq ($(OS),Windows_NT)
NCCL_OS_LINUX := 1
CXXFLAGS += -DNCCL_OS_LINUX
BRCCUFLAGS += -DNCCL_OS_LINUX
HOST_CXXFLAGS += -DNCCL_OS_LINUX
else
NCCL_OS_WINDOWS := 1
CXXFLAGS += -DNCCL_OS_WINDOWS -DWIN32_LEAN_AND_MEAN -DNOMINMAX
BRCCUFLAGS += -DNCCL_OS_WINDOWS -DWIN32_LEAN_AND_MEAN -DNOMINMAX
endif

ifneq ($(VERBOSE), 0)
HOST_CXXFLAGS += -Wall -Wextra -Wno-unused-parameter
else
.SILENT:
endif

else
# Upstream NVIDIA CUDA/nvcc toolchain (NCCL).
CUDA_HOME ?= /usr/local/cuda

CUDA_LIB ?= $(CUDA_HOME)/lib64
CUDA_INC ?= $(CUDA_HOME)/include
NVCC ?= $(CUDA_HOME)/bin/nvcc
CUDARTLIB ?= cudart

CUDA_VERSION = $(strip $(shell which $(NVCC) >/dev/null && $(NVCC) --version | grep release | sed 's/.*release //' | sed 's/\,.*//'))
CUDA_MAJOR = $(shell echo $(CUDA_VERSION) | cut -d "." -f 1)
CUDA_MINOR = $(shell echo $(CUDA_VERSION) | cut -d "." -f 2)

# CUDA 13.0 requires c++17
ifeq ($(shell test "0$(CUDA_MAJOR)" -ge 13; echo $$?),0)
  CXXSTD ?= -std=c++17
else
  CXXSTD ?= -std=c++14
endif

# Better define NVCC_GENCODE in your environment to the minimal set
# of archs to reduce compile time.
ifeq ($(shell test "0$(CUDA_MAJOR)" -ge 13; echo $$?),0)
# Add Blackwell but drop Pascal & Volta support if we're using CUDA13.0 or above
NVCC_GENCODE ?= -gencode=arch=compute_75,code=sm_75 \
		-gencode=arch=compute_80,code=sm_80 \
		-gencode=arch=compute_90,code=sm_90 \
		-gencode=arch=compute_100,code=sm_100 \
		-gencode=arch=compute_120,code=sm_120 \
		-gencode=arch=compute_120,code=compute_120
else ifeq ($(shell test "0$(CUDA_MAJOR)" -eq 12 -a "0$(CUDA_MINOR)" -ge 8; echo $$?),0)
# Include Blackwell support if we're using CUDA12.8 or above
NVCC_GENCODE ?= -gencode=arch=compute_60,code=sm_60 \
		-gencode=arch=compute_61,code=sm_61 \
		-gencode=arch=compute_70,code=sm_70 \
		-gencode=arch=compute_80,code=sm_80 \
		-gencode=arch=compute_90,code=sm_90 \
		-gencode=arch=compute_100,code=sm_100 \
		-gencode=arch=compute_120,code=sm_120 \
		-gencode=arch=compute_120,code=compute_120
else ifeq ($(shell test "0$(CUDA_MAJOR)" -ge 12; echo $$?),0)
NVCC_GENCODE ?= -gencode=arch=compute_60,code=sm_60 \
                -gencode=arch=compute_61,code=sm_61 \
                -gencode=arch=compute_70,code=sm_70 \
		-gencode=arch=compute_80,code=sm_80 \
		-gencode=arch=compute_90,code=sm_90 \
		-gencode=arch=compute_90,code=compute_90
else ifeq ($(shell test "0$(CUDA_MAJOR)" -ge 11; echo $$?),0)
NVCC_GENCODE ?= -gencode=arch=compute_60,code=sm_60 \
                -gencode=arch=compute_61,code=sm_61 \
                -gencode=arch=compute_70,code=sm_70 \
		-gencode=arch=compute_80,code=sm_80 \
		-gencode=arch=compute_80,code=compute_80
else
NVCC_GENCODE ?= -gencode=arch=compute_35,code=sm_35 \
                -gencode=arch=compute_50,code=sm_50 \
                -gencode=arch=compute_60,code=sm_60 \
                -gencode=arch=compute_61,code=sm_61 \
                -gencode=arch=compute_70,code=sm_70 \
                -gencode=arch=compute_70,code=compute_70
endif

NVCUFLAGS  := -ccbin $(CXX) $(NVCC_GENCODE) $(CXXSTD) --extended-lambda
CXXFLAGS   := $(CXXSTD)

ifneq ($(OS),Windows_NT)
NCCL_OS_LINUX := 1
CXXFLAGS += -DNCCL_OS_LINUX
NVCUFLAGS += -DNCCL_OS_LINUX
else
NCCL_OS_WINDOWS := 1
CXXFLAGS += -DNCCL_OS_WINDOWS -DWIN32_LEAN_AND_MEAN -DNOMINMAX
NVCUFLAGS += -DNCCL_OS_WINDOWS -DWIN32_LEAN_AND_MEAN -DNOMINMAX
endif

LDFLAGS    := -L${CUDA_LIB} -lcudart -lrt
NVLDFLAGS  := -L${CUDA_LIB} -l${CUDARTLIB} -lrt

ifeq ($(DEBUG), 0)
NVCUFLAGS += -O3 -g
CXXFLAGS  += -O3 -g
else
NVCUFLAGS += -O0 -G -g
CXXFLAGS  += -O0 -g -ggdb3
endif

ifneq ($(VERBOSE), 0)
NVCUFLAGS += -Xcompiler -Wall,-Wextra,-Wno-unused-parameter
else
.SILENT:
endif

endif
