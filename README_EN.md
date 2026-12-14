# BCCL Tests

[English](README_EN.md) | [中文](README.md)

BCCL Tests is Biren's GPU communication test and benchmark suite, derived from the open-source NVIDIA nccl-tests v2.20.0. It checks both the correctness and the performance of BCCL collective communication operations (e.g., `all_reduce_perf`, `alltoall_perf`).

## Build

From the repository root:

```shell
make -j
```

If BCCL is not installed in the default path, specify it via `BCCL_HOME`; likewise `BIREN_HOME` for the SUPA SDK:

```shell
make -j BCCL_HOME=/path/to/bccl BIREN_HOME=/path/to/birensupa
```

The tests rely on MPI to work with multiple processes (and multiple nodes). To compile with MPI support, set `MPI=1` and `MPI_HOME`:

```shell
make -j MPI=1 MPI_HOME=/path/to/mpi BCCL_HOME=/path/to/bccl
```

### Non-Biren (pure CUDA/NCCL) build

The upstream nvcc/NCCL build path is retained (`BIREN_PLATFORM=0`), so the suite can be built in a pure CUDA environment for side-by-side NCCL testing:

```shell
make -j BIREN_PLATFORM=0 NCCL_HOME=/path/to/nccl CUDA_HOME=/path/to/cuda
```

## Usage

Tests can run on multiple processes, multiple threads, and multiple GPUs per thread. The number of processes is managed by MPI and is therefore not passed to the tests as an argument. The total number of ranks (GPUs) equals (number of processes) × (threads per process) × (GPUs per thread).

### Quick examples

Single node, 8 GPUs, scanning from 8 Bytes to 128MiB, doubling between each size (`-f 2`):

```shell
./build/all_reduce_perf -b 8 -e 128M -f 2 -g 8
```

8 nodes × 8 GPUs = 64 MPI processes (requires `MPI=1` build):

```shell
mpirun -np 64 -N 8 ./build/all_reduce_perf -b 8 -e 8G -f 2 -g 1
```

### Performance

See the [Performance](doc/PERFORMANCE.md) page for an explanation of the reported numbers, in particular the "busbw" column.

### Arguments

The collective perf tests share a common set of arguments (identical to nccl-tests):

- Number of GPUs: `-t/--nthreads` (threads per process, default 1), `-g/--ngpus` (GPUs per thread, default 1)
- Size scan: `-b/--minbytes` (default 32M), `-e/--maxbytes` (default 32M), `-i/--stepbytes` (fixed increment, default 1M) or `-f/--stepfactor` (multiplication factor)
- Collective operations: `-o/--op` (sum/prod/min/max/avg/all, default Sum), `-d/--datatype` (default Float), `-r/--root` (default 0)
- Performance: `-n/--iters` (default 20), `-w/--warmup_iters` (default 1), `-m/--agg_iters` (default 1), `-I/--per_iter_timing`, `-a/--average` (aggregation with MPI=1, default 1=Avg)
- Test behavior: `-c/--check` (correctness-check iterations, default 1), `-z/--blocking` (blocking modes 0-3, default 0), `-G/--cudagraph` (CUDA graph capture & replay), `-R/--local_register` (buffer registration, `2`=symmetric), `-D/--device_implementation` (device API implementation), `-H/--host_rma_implementation` (host-side RMA implementation), `-T/--timeout`, `-J/--output_file` (JSON output), etc.

See `--help` for the complete list. Group-parallel runs (`NCCL_TESTS_SPLIT`), communicator operations (`comm_ops_perf`), and the GIN device API microbenchmarks work the same as upstream nccl-tests v2.20.0.

## Biren-specific notes

- **multimem device implementations temporarily disabled**: `all_reduce_perf -D 3` / `-D 4` (the multimem AllReduce paths) are not available on Biren platforms yet — they require the multicast barrier, which is not supported; the run rejects early with `testNotImplemented`. Use `-D 0/1/2`
- **MIRA implementation of multimemLoadSum/Store**: `multimem_ops.h` implements the multimem primitives per the MIRA instruction-set differences (forms without a hardware equivalent trap explicitly); semantics map to the CUDA `multimem_*` builtins
- Everything else (arguments, verification, output format, JSON reports) matches nccl-tests v2.20.0; all modifications against upstream are annotated with `[Diff w/ NCCL]` comments

## License

BCCL Tests is distributed under the BSD-3 license (inherited from nccl-tests); see [LICENSE.txt](LICENSE.txt) and [Third_Party_Open_Source_Software_Notice.md](Third_Party_Open_Source_Software_Notice.md).

---

Copyright (c) 2024-2026 Shanghai Biren Technology Co., Ltd. All rights reserved.
