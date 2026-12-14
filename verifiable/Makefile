#
# Copyright (c) 2015-2025, NVIDIA CORPORATION. All rights reserved.
# Copyright (c) 2024-2026 Shanghai Biren Technology Co., Ltd. All rights reserved.
#
# See LICENSE.txt for license information
#
# [Diff w/ NCCL]: SRC_DIR lets common.mk locate the compatible/ shim headers.
ifeq ($(BIREN_PLATFORM),1)
SRC_DIR := ../src
endif
include ../src/common.mk

.PHONY: all clean

BUILDDIR := $(abspath ../build)
NCCLDIR := $(BUILDDIR)
# [Diff w/ NCCL]: device include flags go to BRCCUFLAGS (Biren) vs NVCUFLAGS (upstream).
ifeq ($(BIREN_PLATFORM),1)
BRCCUFLAGS += -I$(NCCLDIR)/include/ -I../include
else
NVCUFLAGS += -I$(NCCLDIR)/include/ -I../include
endif
DST_DIR := $(BUILDDIR)/verifiable

all: $(DST_DIR)/self_test

clean:
	rm -rf $(DST_DIR)

TEST_VERIFIABLE_SRCDIR := .
TEST_VERIFIABLE_BUILDDIR := $(DST_DIR)
include verifiable.mk

self_test: $(DST_DIR)/self_test

$(DST_DIR)/self_test: main.cu $(TEST_VERIFIABLE_LIBS)
	@printf "Linking  %s\n" $@
	@mkdir -p $(DST_DIR)
# [Diff w/ NCCL]: brcc links with $(BRCC_LINK_ARCH_FLAGS) (no compile-only
# -x supa) + BRLDFLAGS; nvcc uses NVCUFLAGS + NVLDFLAGS.
ifeq ($(BIREN_PLATFORM),1)
	$(BRCC) -o $@ $(BRCC_LINK_ARCH_FLAGS) $< -L$(TEST_VERIFIABLE_BUILDDIR) -lverifiable $(BRLDFLAGS) -Xlinker "-rpath=\$$ORIGIN"
else
	$(NVCC) -o $@ $(NVCUFLAGS) $< -L$(TEST_VERIFIABLE_BUILDDIR) -lverifiable $(NVLDFLAGS) -Xlinker "-rpath=\$$ORIGIN"
endif
