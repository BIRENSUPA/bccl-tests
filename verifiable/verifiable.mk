#
# Copyright (c) 2024-2026 Shanghai Biren Technology Co., Ltd. All rights reserved.
#
# See LICENSE.txt for license information
#

# We require both of the following paths to be set upon including this makefile
# TEST_VERIFIABLE_SRCDIR = <points to this directory>
# TEST_VERIFIABLE_BUILDDIR = <points to destination of .so file>

TEST_VERIFIABLE_HDRS = $(TEST_VERIFIABLE_SRCDIR)/verifiable.h
TEST_VERIFIABLE_OBJS = $(TEST_VERIFIABLE_BUILDDIR)/verifiable.o
TEST_VERIFIABLE_LIBS = $(TEST_VERIFIABLE_BUILDDIR)/libverifiable.so

$(TEST_VERIFIABLE_BUILDDIR)/verifiable.o: $(TEST_VERIFIABLE_SRCDIR)/verifiable.cu $(TEST_VERIFIABLE_HDRS)
	@printf "Compiling %s\n" $@
	@mkdir -p $(TEST_VERIFIABLE_BUILDDIR)
# [Diff w/ NCCL]: brcc compiles verifiable with -use-mira=true (overriding
# the default false in BRCCUFLAGS) and a bare -fPIC; nvcc uses
# -Xcompiler "-fPIC".
ifeq ($(BIREN_PLATFORM),1)
	$(BRCC) -fPIC -o $@ $(subst -use-mira=false,-use-mira=true,$(BRCCUFLAGS)) -c $(TEST_VERIFIABLE_SRCDIR)/verifiable.cu
else
	$(NVCC) -Xcompiler "-fPIC" -o $@ $(NVCUFLAGS) -c $(TEST_VERIFIABLE_SRCDIR)/verifiable.cu
endif

$(TEST_VERIFIABLE_BUILDDIR)/libverifiable.so: $(TEST_VERIFIABLE_OBJS)
	@printf "Creating DSO %s\n" $@
	@mkdir -p $(TEST_VERIFIABLE_BUILDDIR)
	$(CC) -shared -o $@.0 $^ -Wl,-soname,$(notdir $@).0
	ln -sf $(notdir $@).0 $@
