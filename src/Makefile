#
# Copyright (c) 2015-2025, NVIDIA CORPORATION. All rights reserved.
# Copyright (c) 2020-2026 Shanghai Biren Technology Co., Ltd. All rights reserved.
#
# See LICENSE.txt for license information
#
# [Diff w/ NCCL]: SRC_DIR lets common.mk locate the compatible/ shim headers.
ifeq ($(BIREN_PLATFORM),1)
SRC_DIR := .
endif
include common.mk

# Permit the experimental NCCL device code used by perf tests.
CXXFLAGS += -DNCCL_DEVICE_PERMIT_EXPERIMENTAL_CODE=1
# [Diff w/ NCCL]: brcc compiles device code with BRCCUFLAGS; nvcc uses NVCUFLAGS.
ifeq ($(BIREN_PLATFORM),1)
BRCCUFLAGS += -DNCCL_DEVICE_PERMIT_EXPERIMENTAL_CODE=1
else
NVCUFLAGS += -DNCCL_DEVICE_PERMIT_EXPERIMENTAL_CODE=1
endif

# Set to 1 to enable MPI support (multi-process/multi-node)
MPI ?= 0
# e.g. Set to _mpi when using MPI=1
NAME_SUFFIX ?=
# Set to 1 to create and use libverifiable.so to reduce binary size
DSO ?= 0

.PHONY: build clean FORCE

BUILDDIR ?= ../build
GIT_VERSION_FILE := $(BUILDDIR)/obj/include/nccl_tests_git_version.h
# [Diff w/ NCCL]: brcc/nvcc device flags diverge; branch on platform.
ifeq ($(BIREN_PLATFORM),1)
BRCCUFLAGS += -I$(BUILDDIR)/obj/include
ifneq ($(BCCL_HOME), "")
BRCCUFLAGS += -I$(BCCL_HOME)/include/
BCCL_LIB_DIR ?= $(BCCL_HOME)/lib
BRLDFLAGS += -L$(BCCL_LIB_DIR)
endif
else
NVCUFLAGS += -I$(BUILDDIR)/obj/include
ifneq ($(NCCL_HOME), "")
NVCUFLAGS += -I$(NCCL_HOME)/include/
NVLDFLAGS += -L$(NCCL_HOME)/lib
endif
endif

ifeq ($(MPI), 1)
MPI_INCLUDE ?= $(MPI_HOME)/include
# [Diff w/ NCCL]: MPI flags go to the platform device flags/link flags.
ifeq ($(BIREN_PLATFORM),1)
BRCCUFLAGS += -DMPI_SUPPORT -I$(MPI_INCLUDE)
BRLDFLAGS += -L$(MPI_HOME)/lib -L$(MPI_HOME)/lib64 -lmpi
else
NVCUFLAGS += -DMPI_SUPPORT -I$(MPI_INCLUDE)
NVLDFLAGS += -L$(MPI_HOME)/lib -L$(MPI_HOME)/lib64 -lmpi
endif
endif
ifeq ($(MPI_IBM),1)
# [Diff w/ NCCL]: MPI IBM flag goes to the platform device/link flags.
ifeq ($(BIREN_PLATFORM),1)
BRCCUFLAGS += -DMPI_SUPPORT
BRLDFLAGS += -lmpi_ibm
else
NVCUFLAGS += -DMPI_SUPPORT
NVLDFLAGS += -lmpi_ibm
endif
endif
# [Diff w/ NCCL]: collective library name and link flags differ per platform.
ifeq ($(BIREN_PLATFORM),1)
LIBRARIES += bccl
BRLDFLAGS += $(LIBRARIES:%=-l%)
else
LIBRARIES += nccl
NVLDFLAGS += $(LIBRARIES:%=-l%)
endif

DST_DIR := $(BUILDDIR)
SRC_FILES := $(wildcard *.cu)
OBJ_FILES := $(SRC_FILES:%.cu=${DST_DIR}/%.o)
BIN_FILES_LIST := all_reduce all_gather broadcast reduce_scatter reduce alltoall alltoallv scatter gather sendrecv hypercube

# Tests that need a specific NCCL are left out of the build below the version
# they require, so an older NCCL still builds everything else. Keep these in
# step with the equivalents in CMakeLists.txt. An undetermined version is not
# treated as too old, so a missing nccl.h fails at compile time like every
# other test rather than quietly skipping.
# [Diff w/ NCCL]: BCCL headers are named bccl.h under BCCL_HOME and advertise
# their version as BCCL_VERSION_CODE; upstream uses nccl.h / NCCL_VERSION_CODE.
ifeq ($(BIREN_PLATFORM),1)
NCCL_HEADER := $(firstword $(wildcard $(BCCL_HOME)/include/bccl.h /usr/local/include/bccl.h /usr/include/bccl.h))
NCCL_HEADER_VERSION := $(if $(NCCL_HEADER),$(shell awk '/^\#define[ \t]+BCCL_VERSION_CODE[ \t]+[0-9]+/ {print $$3}' $(NCCL_HEADER) 2>/dev/null))
else
NCCL_HEADER := $(firstword $(wildcard $(NCCL_HOME)/include/nccl.h /usr/local/include/nccl.h /usr/include/nccl.h))
NCCL_HEADER_VERSION := $(if $(NCCL_HEADER),$(shell awk '/^\#define[ \t]+NCCL_VERSION_CODE[ \t]+[0-9]+/ {print $$3}' $(NCCL_HEADER) 2>/dev/null))
endif
# Expands to 1 when the headers are older than the given version code, and to
# nothing when they are new enough or the version could not be determined.
nccl_older_than = $(shell [ -n "$(NCCL_HEADER_VERSION)" ] && [ "$(NCCL_HEADER_VERSION)" -lt $(1) ] 2>/dev/null && echo 1)

# Communicator operations need ncclCommGrow/ncclCommGetUniqueId (2.29) and MPI.
COMM_OPS_MIN_NCCL_VERSION := 22900
COMM_OPS_NCCL_TOO_OLD := $(call nccl_older_than,$(COMM_OPS_MIN_NCCL_VERSION))

EXTRA_BIN_FILES :=
ifeq ($(MPI), 1)
ifeq ($(COMM_OPS_NCCL_TOO_OLD),1)
$(warning Skipping communicator operations test: NCCL version code $(NCCL_HEADER_VERSION) is older than $(COMM_OPS_MIN_NCCL_VERSION))
else
EXTRA_BIN_FILES += comm_ops
endif
endif

BIN_FILES := $(BIN_FILES_LIST:%=${DST_DIR}/%_perf${NAME_SUFFIX}) $(EXTRA_BIN_FILES:%=${DST_DIR}/%_perf${NAME_SUFFIX})

TEST_OS_SRCDIR := ../os
TEST_OS_BUILDDIR := $(BUILDDIR)/os
TEST_OS_LIB := $(TEST_OS_BUILDDIR)/libnccl_test_os.a
# [Diff w/ NCCL]: os lib include/link flags go to the platform device/link flags.
ifeq ($(BIREN_PLATFORM),1)
BRCCUFLAGS += -I$(TEST_OS_SRCDIR)
BRLDFLAGS += -L$(TEST_OS_BUILDDIR) -lnccl_test_os
else
NVCUFLAGS += -I$(TEST_OS_SRCDIR)
NVLDFLAGS += -L$(TEST_OS_BUILDDIR) -lnccl_test_os
endif

build: os.build ${BIN_FILES}

clean:
	rm -rf ${DST_DIR}

$(GIT_VERSION_FILE): FORCE
	@mkdir -p "$(dir $@)"
	@version=$$(git -C .. describe --dirty --always --exclude '*' 2>/dev/null || echo unknown); \
	printf '#define NCCL_TESTS_GIT_VERSION "%s"\n' "$$version" > "$@.tmp"; \
	cmp -s "$@.tmp" "$@" || cp "$@.tmp" "$@"; \
	rm -f "$@.tmp"

FORCE:

TEST_VERIFIABLE_SRCDIR := ../verifiable
TEST_VERIFIABLE_BUILDDIR := $(BUILDDIR)/verifiable
include ../verifiable/verifiable.mk

$(TEST_OS_LIB): os.build
	@:

os.%:
	${MAKE} -C $(TEST_OS_SRCDIR) $* BUILDDIR=$(BUILDDIR)

.PRECIOUS: ${DST_DIR}/%.o

# [Diff w/ NCCL]: depend on the generated BCCL->NCCL version map header.
ifeq ($(BIREN_PLATFORM),1)
${DST_DIR}/%.o: %.cu common.h util.h $(TEST_VERIFIABLE_HDRS)
	@printf "Compiling  %-35s > %s\n" $< $@
	@mkdir -p ${DST_DIR}
	$(BRCC) -o $@ $(BRCCUFLAGS) -c $<

${DST_DIR}/%$(NAME_SUFFIX).o: %.cu common.h util.h $(TEST_VERIFIABLE_HDRS)
	@printf "Compiling  %-35s > %s\n" $< $@
	@mkdir -p ${DST_DIR}
	$(BRCC) -o $@ $(BRCCUFLAGS) -c $<
else
${DST_DIR}/%.o: %.cu common.h util.h $(TEST_VERIFIABLE_HDRS)
	@printf "Compiling  %-35s > %s\n" $< $@
	@mkdir -p ${DST_DIR}
	$(NVCC) -o $@ $(NVCUFLAGS) -c $<

${DST_DIR}/%$(NAME_SUFFIX).o: %.cu common.h util.h $(TEST_VERIFIABLE_HDRS)
	@printf "Compiling  %-35s > %s\n" $< $@
	@mkdir -p ${DST_DIR}
	$(NVCC) -o $@ $(NVCUFLAGS) -c $<
endif

${DST_DIR}/util$(NAME_SUFFIX).o: $(GIT_VERSION_FILE) nccl_profiler.h profiler_v5.h profiler_v6.h profiler_v7.h

${DST_DIR}/timer.o: timer.cc timer.h
	@printf "Compiling  %-35s > %s\n" $< $@
	@mkdir -p ${DST_DIR}
# [Diff w/ NCCL]: brcc splits host/device flags; use HOST_CXXFLAGS (Biren) vs
# CXXFLAGS (upstream) for host-only code.
ifeq ($(BIREN_PLATFORM),1)
	$(CXX) $(HOST_CXXFLAGS) -o $@ -c $<
else
	$(CXX) $(CXXFLAGS) -o $@ -c $<
endif

ifeq ($(DSO), 1)
# [Diff w/ NCCL]: brcc links with $(BRCC_LINK_ARCH_FLAGS) (not NVCUFLAGS, which
# carries the compile-only -x supa) and -Wl, rpath form (brcc forwards -Xlinker
# as a single token ld rejects).
ifeq ($(BIREN_PLATFORM),1)
${DST_DIR}/%_perf$(NAME_SUFFIX): ${DST_DIR}/%.o ${DST_DIR}/common$(NAME_SUFFIX).o ${DST_DIR}/util$(NAME_SUFFIX).o ${DST_DIR}/timer.o $(TEST_VERIFIABLE_LIBS) $(TEST_OS_LIB)
	@printf "Linking  %-35s > %s\n" $< $@
	@mkdir -p ${DST_DIR}
	$(BRCC) -o $@ $(BRCC_LINK_ARCH_FLAGS) $^ -L$(TEST_VERIFIABLE_BUILDDIR) -lverifiable ${BRLDFLAGS} -Wl,--enable-new-dtags,-rpath,\$$ORIGIN:\$$ORIGIN/verifiable -Wl,--export-dynamic
else
${DST_DIR}/%_perf$(NAME_SUFFIX): ${DST_DIR}/%.o ${DST_DIR}/common$(NAME_SUFFIX).o ${DST_DIR}/util$(NAME_SUFFIX).o ${DST_DIR}/timer.o $(TEST_VERIFIABLE_LIBS) $(TEST_OS_LIB)
	@printf "Linking  %-35s > %s\n" $< $@
	@mkdir -p ${DST_DIR}
	$(NVCC) -o $@ $(NVCUFLAGS) $^ -L$(TEST_VERIFIABLE_BUILDDIR) -lverifiable ${NVLDFLAGS} -Xlinker "--enable-new-dtags" -Xlinker "-rpath,\$$ORIGIN:\$$ORIGIN/verifiable" -Xlinker --export-dynamic
endif
else
# [Diff w/ NCCL]: brcc links with $(BRCC_LINK_ARCH_FLAGS) (not NVCUFLAGS, which
# carries the compile-only -x supa) and BRLDFLAGS; nvcc uses NVCUFLAGS + NVLDFLAGS.
ifeq ($(BIREN_PLATFORM),1)
${DST_DIR}/%_perf$(NAME_SUFFIX):${DST_DIR}/%.o ${DST_DIR}/common$(NAME_SUFFIX).o ${DST_DIR}/util$(NAME_SUFFIX).o ${DST_DIR}/timer.o $(TEST_VERIFIABLE_OBJS) $(TEST_OS_LIB)
	@printf "Linking  %-35s > %s\n" $< $@
	@mkdir -p ${DST_DIR}
	$(BRCC) -o $@ $(BRCC_LINK_ARCH_FLAGS) $^ $(BRLDFLAGS) -Wl,--export-dynamic
else
${DST_DIR}/%_perf$(NAME_SUFFIX):${DST_DIR}/%.o ${DST_DIR}/common$(NAME_SUFFIX).o ${DST_DIR}/util$(NAME_SUFFIX).o ${DST_DIR}/timer.o $(TEST_VERIFIABLE_OBJS) $(TEST_OS_LIB)
	@printf "Linking  %-35s > %s\n" $< $@
	@mkdir -p ${DST_DIR}
	$(NVCC) -o $@ $(NVCUFLAGS) $^ $(NVLDFLAGS) -Xlinker --export-dynamic
endif
endif

ifneq ($(MPI), 1)
${DST_DIR}/comm_ops_perf$(NAME_SUFFIX):
	$(error Communicator operations test requires MPI=1)
else ifeq ($(COMM_OPS_NCCL_TOO_OLD),1)
${DST_DIR}/comm_ops_perf$(NAME_SUFFIX):
	$(error Communicator operations test requires NCCL version code $(COMM_OPS_MIN_NCCL_VERSION) or newer)
else
${DST_DIR}/comm_ops_perf$(NAME_SUFFIX): ${DST_DIR}/comm_ops.o $(TEST_OS_LIB)
	@printf "Linking  %-35s > %s\n" $< $@
	@mkdir -p ${DST_DIR}
# [Diff w/ NCCL]: brcc links with BRCC_LINK_ARCH_FLAGS + BRLDFLAGS; nvcc uses
# NVCUFLAGS + NVLDFLAGS.
ifeq ($(BIREN_PLATFORM),1)
	$(BRCC) -o $@ $(BRCC_LINK_ARCH_FLAGS) $^ $(BRLDFLAGS)
else
	$(NVCC) -o $@ $(NVCUFLAGS) $^ ${NVLDFLAGS}
endif
endif

clean_intermediates:
	rm -f ${DST_DIR}/*.o $(TEST_VERIFIABLE_OBJS)

# Point-to-point GIN perf sub-framework. Each benchmark category (latency and
# throughput) has runner sources and operation sources; the operation objects
# are archived once per category and linked into every category runner.
DEVICE_API_GIN_SRCDIR       := $(abspath device_api/gin)
DEVICE_API_GIN_UTILS_SRCDIR := $(DEVICE_API_GIN_SRCDIR)/utils
DEVICE_API_GIN_UTILS_DST    := $(BUILDDIR)/device_api/gin/utils
DEVICE_API_GIN_MPI_ENABLED  := $(filter 1,$(MPI))
# [Diff w/ NCCL]: GIN includes the BCCL/SUPA headers via the shim layer.
ifeq ($(BIREN_PLATFORM),1)
DEVICE_API_GIN_EXTRA_INC := -I$(DEVICE_API_GIN_UTILS_SRCDIR) -I$(BCCL_HOME)/include -I$(MPI_HOME)/include \
                            -I$(SUPA_INC) -I$(SUPACCL_INC) $(BCCL_TESTS_SHIM_INC)
else
DEVICE_API_GIN_EXTRA_INC := -I$(DEVICE_API_GIN_UTILS_SRCDIR) -I$(NCCL_HOME)/include -I$(MPI_HOME)/include \
                            -I$(CUDA_INC) -I$(CUDA_INC)/cccl
endif
# [Diff w/ NCCL]: GIN link flags derive from the platform link flags.
ifeq ($(BIREN_PLATFORM),1)
DEVICE_API_GIN_NVLDFLAGS := $(filter-out -lnccl_test_os -L$(TEST_OS_BUILDDIR),$(BRLDFLAGS))
else
DEVICE_API_GIN_NVLDFLAGS := $(filter-out -lnccl_test_os -L$(TEST_OS_BUILDDIR),$(NVLDFLAGS))
endif

# GIN throughput tests support 1024-thread CTAs, which require at most 60
# registers per thread. Change to use these guidelines -> threads:regs
# 512 : 120, 640 : 96, 768 : 80, 1024 : 60
# [Diff w/ NCCL]: base maxrreg flag and device flags differ per platform.
ifeq ($(BIREN_PLATFORM),1)
DEVICE_API_GIN_BASE_MAXRREG := $(firstword $(filter -maxrregcount=%,$(BRCCUFLAGS)))
DEVICE_API_GIN_NVCUFLAGS := $(BRCCUFLAGS)
else
DEVICE_API_GIN_BASE_MAXRREG := $(firstword $(filter -maxrregcount=%,$(NVCUFLAGS)))
DEVICE_API_GIN_NVCUFLAGS := $(NVCUFLAGS)
endif
ifneq ($(DEVICE_API_GIN_BASE_MAXRREG),)
DEVICE_API_GIN_NVCUFLAGS := $(subst -Xptxas $(DEVICE_API_GIN_BASE_MAXRREG),,$(DEVICE_API_GIN_NVCUFLAGS))
endif
# [Diff w/ NCCL]: brcc does not support the -Xptxas form, so upstream's
# -Xptxas -maxrregcount pass-through does not work. Use a bare
# -maxrregcount=N flag.
ifeq ($(BIREN_PLATFORM),1)
DEVICE_API_GIN_NVCUFLAGS += -maxrregcount=60
else
DEVICE_API_GIN_NVCUFLAGS += -Xptxas -maxrregcount=60
endif

# The GIN device API requirements these benchmarks fill in are only available
# from NCCL 2.30.7 onwards.
DEVICE_API_GIN_MIN_NCCL_VERSION := 23007
DEVICE_API_GIN_NCCL_TOO_OLD := $(call nccl_older_than,$(DEVICE_API_GIN_MIN_NCCL_VERSION))

ifneq ($(DEVICE_API_GIN_MPI_ENABLED),)
ifeq ($(DEVICE_API_GIN_NCCL_TOO_OLD),1)
$(warning Skipping GIN device API performance tests: NCCL version code $(NCCL_HEADER_VERSION) is older than $(DEVICE_API_GIN_MIN_NCCL_VERSION))
endif
endif

DEVICE_API_GIN_UTILS_CC_SRCS := $(wildcard $(DEVICE_API_GIN_UTILS_SRCDIR)/*.cc)
DEVICE_API_GIN_UTILS_CU_SRCS := $(wildcard $(DEVICE_API_GIN_UTILS_SRCDIR)/*.cu)
DEVICE_API_GIN_UTILS_OBJS := $(patsubst $(DEVICE_API_GIN_UTILS_SRCDIR)/%.cc,$(DEVICE_API_GIN_UTILS_DST)/%.o,$(DEVICE_API_GIN_UTILS_CC_SRCS)) \
                             $(patsubst $(DEVICE_API_GIN_UTILS_SRCDIR)/%.cu,$(DEVICE_API_GIN_UTILS_DST)/%.o,$(DEVICE_API_GIN_UTILS_CU_SRCS))

$(DEVICE_API_GIN_UTILS_DST)/%.o: $(DEVICE_API_GIN_UTILS_SRCDIR)/%.cc
	@printf "Compiling  %-35s > %s\n" $< $@
	@mkdir -p $(DEVICE_API_GIN_UTILS_DST)
# [Diff w/ NCCL]: host-only code uses HOST_CXXFLAGS (Biren) vs CXXFLAGS (upstream).
ifeq ($(BIREN_PLATFORM),1)
	$(CXX) $(HOST_CXXFLAGS) $(DEVICE_API_GIN_EXTRA_INC) -o $@ -c $<
else
	$(CXX) $(CXXFLAGS) $(DEVICE_API_GIN_EXTRA_INC) -o $@ -c $<
endif

$(DEVICE_API_GIN_UTILS_DST)/%.o: $(DEVICE_API_GIN_UTILS_SRCDIR)/%.cu
	@printf "Compiling  %-35s > %s\n" $< $@
	@mkdir -p $(DEVICE_API_GIN_UTILS_DST)
# [Diff w/ NCCL]: device code compiled by BRCC/BRCCUFLAGS (Biren) vs NVCC/NVCUFLAGS.
ifeq ($(BIREN_PLATFORM),1)
	$(BRCC) -o $@ $(DEVICE_API_GIN_EXTRA_INC) $(BRCCUFLAGS) -c $<
else
	$(NVCC) -o $@ $(DEVICE_API_GIN_EXTRA_INC) $(NVCUFLAGS) -c $<
endif

# Allow a single benchmark to be requested with the repository-relative path.
build/device_api/gin/%: $(BUILDDIR)/device_api/gin/%
	@:

define DEVICE_API_GIN_CATEGORY
DEVICE_API_GIN_$(1)_SRCDIR := $$(DEVICE_API_GIN_SRCDIR)/$(1)
DEVICE_API_GIN_$(1)_DST := $$(BUILDDIR)/device_api/gin/$(1)
DEVICE_API_GIN_$(1)_MAIN_SRCS := $$(wildcard $$(DEVICE_API_GIN_$(1)_SRCDIR)/*_main.cu)
DEVICE_API_GIN_$(1)_TEST_SRCS := $$(filter-out $$(DEVICE_API_GIN_$(1)_MAIN_SRCS),$$(wildcard $$(DEVICE_API_GIN_$(1)_SRCDIR)/*.cu))
DEVICE_API_GIN_$(1)_TEST_OBJS := $$(patsubst $$(DEVICE_API_GIN_$(1)_SRCDIR)/%.cu,$$(DEVICE_API_GIN_$(1)_DST)/%.o,$$(DEVICE_API_GIN_$(1)_TEST_SRCS))
DEVICE_API_GIN_$(1)_MAIN_OBJS := $$(patsubst $$(DEVICE_API_GIN_$(1)_SRCDIR)/%.cu,$$(DEVICE_API_GIN_$(1)_DST)/%.o,$$(DEVICE_API_GIN_$(1)_MAIN_SRCS))
DEVICE_API_GIN_$(1)_LIB := $$(DEVICE_API_GIN_$(1)_DST)/libginPerf$(1).a
DEVICE_API_GIN_$(1)_BINS := $$(patsubst $$(DEVICE_API_GIN_$(1)_SRCDIR)/%_main.cu,$$(DEVICE_API_GIN_$(1)_DST)/%_perf,$$(DEVICE_API_GIN_$(1)_MAIN_SRCS))

ifneq ($$(DEVICE_API_GIN_MPI_ENABLED),)
ifneq ($$(DEVICE_API_GIN_NCCL_TOO_OLD),1)
build: $$(DEVICE_API_GIN_$(1)_BINS)
endif
endif

# Listing the targets up front makes these static pattern rules, which count as
# explicit and so always win.
$$(DEVICE_API_GIN_$(1)_TEST_OBJS) $$(DEVICE_API_GIN_$(1)_MAIN_OBJS): $$(DEVICE_API_GIN_$(1)_DST)/%.o: $$(DEVICE_API_GIN_$(1)_SRCDIR)/%.cu
	@printf "Compiling  %-35s > %s\n" $$< $$@
	@mkdir -p $$(DEVICE_API_GIN_$(1)_DST)
# [Diff w/ NCCL]: device code compiled by BRCC (Biren) vs NVCC (upstream).
ifeq ($(BIREN_PLATFORM),1)
	$$(BRCC) -o $$@ $$(DEVICE_API_GIN_EXTRA_INC) $$(DEVICE_API_GIN_NVCUFLAGS) -c $$<
else
	$$(NVCC) -o $$@ $$(DEVICE_API_GIN_EXTRA_INC) $$(DEVICE_API_GIN_NVCUFLAGS) -c $$<
endif

$$(DEVICE_API_GIN_$(1)_LIB): $$(DEVICE_API_GIN_$(1)_TEST_OBJS)
	@printf "Archiving  %-35s > %s\n" $(1) $$@
	@mkdir -p $$(DEVICE_API_GIN_$(1)_DST)
	$$(AR) rcs $$@ $$^

ifeq ($$(DEVICE_API_GIN_MPI_ENABLED),)
$$(DEVICE_API_GIN_$(1)_BINS):
	$$(error GIN device API performance tests require MPI=1)
else ifeq ($$(DEVICE_API_GIN_NCCL_TOO_OLD),1)
$$(DEVICE_API_GIN_$(1)_BINS):
	$$(error GIN device API performance tests require NCCL version code $$(DEVICE_API_GIN_MIN_NCCL_VERSION) or newer)
else
# The archive must follow the objects that reference it so the linker resolves
# the launch entry points the runner names, and takes only those members.
# [Diff w/ NCCL]: brcc links GIN device API perf tests with BRCC_LINK_ARCH_FLAGS
# (Biren) vs nvcc with NVCUFLAGS (upstream).
ifeq ($(BIREN_PLATFORM),1)
$$(DEVICE_API_GIN_$(1)_BINS): $$(DEVICE_API_GIN_$(1)_DST)/%_perf: $$(DEVICE_API_GIN_$(1)_DST)/%_main.o $$(DEVICE_API_GIN_$(1)_LIB) $$(DEVICE_API_GIN_UTILS_OBJS)
	@printf "Linking  %-35s > %s\n" $$< $$@
	@mkdir -p $$(DEVICE_API_GIN_$(1)_DST)
	$$(BRCC) -o $$@ $$(BRCC_LINK_ARCH_FLAGS) $$< $$(DEVICE_API_GIN_UTILS_OBJS) $$(DEVICE_API_GIN_$(1)_LIB) $$(DEVICE_API_GIN_NVLDFLAGS)
else
$$(DEVICE_API_GIN_$(1)_BINS): $$(DEVICE_API_GIN_$(1)_DST)/%_perf: $$(DEVICE_API_GIN_$(1)_DST)/%_main.o $$(DEVICE_API_GIN_$(1)_LIB) $$(DEVICE_API_GIN_UTILS_OBJS)
	@printf "Linking  %-35s > %s\n" $$< $$@
	@mkdir -p $$(DEVICE_API_GIN_$(1)_DST)
	$$(NVCC) -o $$@ $$(NVCUFLAGS) $$< $$(DEVICE_API_GIN_UTILS_OBJS) $$(DEVICE_API_GIN_$(1)_LIB) $$(DEVICE_API_GIN_NVLDFLAGS)
endif
endif
endef

$(eval $(call DEVICE_API_GIN_CATEGORY,latency))
$(eval $(call DEVICE_API_GIN_CATEGORY,throughput))
