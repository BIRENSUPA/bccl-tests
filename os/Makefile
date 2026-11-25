#
# Copyright (c) 2026, NVIDIA CORPORATION. All rights reserved.
# Copyright (c) 2020-2026 Shanghai Biren Technology Co., Ltd. All rights reserved.
#
# See LICENSE.txt for license information
#

# [Diff w/ NCCL]: SRC_DIR lets common.mk locate the compatible/ shim headers.
ifeq ($(BIREN_PLATFORM),1)
SRC_DIR := ../src
endif
include ../src/common.mk

.PHONY: build clean

BUILDDIR ?= ../build
DST_DIR := $(BUILDDIR)/os

ifneq ($(OS),Windows_NT)
  OS_SRC := linux.cc
else
  OS_SRC := windows.cc
endif

OBJ_FILES := $(OS_SRC:%.cc=${DST_DIR}/%.o)

build: ${DST_DIR}/libnccl_test_os.a

clean:
	rm -rf ${DST_DIR}

${DST_DIR}/%.o: %.cc os.h
	@printf "Compiling  %-35s > %s\n" $< $@
	@mkdir -p ${DST_DIR}
# [Diff w/ NCCL]: brcc splits host/device flags; use HOST_CXXFLAGS
# (Biren) instead of the device-oriented CXXFLAGS (upstream).
ifeq ($(BIREN_PLATFORM),1)
	$(CXX) $(HOST_CXXFLAGS) -I../src -o $@ -c $<
else
	$(CXX) $(CXXFLAGS) -I../src -o $@ -c $<
endif

${DST_DIR}/libnccl_test_os.a: $(OBJ_FILES)
	@printf "Creating archive %-35s > %s\n" $^ $@
	@mkdir -p ${DST_DIR}
	ar rcs $@ $^
