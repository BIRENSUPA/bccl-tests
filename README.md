# BCCL Tests

[English](README_EN.md) | [中文](README.md)

BCCL Tests 是壁仞科技的 GPU 通信测试与基准工具集，基于开源的 NVIDIA nccl-tests v2.20.0 迁移而来，用于检验 BCCL 集合通信操作的正确性与性能（如 `all_reduce_perf`、`alltoall_perf` 等）。

## 编译

源码根目录执行：

```shell
make -j
```

如 BCCL 未安装在默认路径，通过 `BCCL_HOME` 指定；SUPA SDK 未安装在默认路径时通过 `BIREN_HOME` 指定：

```shell
make -j BCCL_HOME=/path/to/bccl BIREN_HOME=/path/to/birensupa
```

测试工具依赖 MPI 实现多进程（多机）运行。编译 MPI 支持需设置 `MPI=1` 并指定 `MPI_HOME`：

```shell
make -j MPI=1 MPI_HOME=/path/to/mpi BCCL_HOME=/path/to/bccl
```

### 非 Biren（纯 CUDA/NCCL）构建

工具集保留了上游 nvcc/NCCL 构建路径（`BIREN_PLATFORM=0`），可在纯 CUDA 环境下对照测试 NCCL：

```shell
make -j BIREN_PLATFORM=0 NCCL_HOME=/path/to/nccl CUDA_HOME=/path/to/cuda
```

## 使用

测试可运行在多进程、多线程、每线程多 GPU 上。进程数由 MPI 管理，不作为测试参数传入。总 rank 数 = 进程数 × 每进程线程数 × 每线程 GPU 数。

### 快速示例

单机 8 卡，从 8B 到 128MiB、每次翻倍（`-f 2`）：

```shell
./build/all_reduce_perf -b 8 -e 128M -f 2 -g 8
```

8 节点 64 进程 × 8 卡（需 `MPI=1` 编译）：

```shell
mpirun -np 64 -N 8 ./build/all_reduce_perf -b 8 -e 8G -f 2 -g 1
```

### 性能指标

各数值含义（特别是 `busbw` 列）见 [Performance](doc/PERFORMANCE.md)。

### 测试参数

集合通信 perf 测试支持统一参数集（与 nccl-tests 一致）：

- GPU 数量：`-t/--nthreads`（每进程线程数，默认 1）、`-g/--ngpus`（每线程 GPU 数，默认 1）
- 扫描尺寸：`-b/--minbytes`（默认 32M）、`-e/--maxbytes`（默认 32M）、`-i/--stepbytes`（固定步长，默认 1M）或 `-f/--stepfactor`（倍增因子）
- 集合操作：`-o/--op`（sum/prod/min/max/avg/all，默认 Sum）、`-d/--datatype`（默认 Float）、`-r/--root`（默认 0）
- 性能统计：`-n/--iters`（默认 20）、`-w/--warmup_iters`（默认 1）、`-m/--agg_iters`（默认 1）、`-I/--per_iter_timing`、`-a/--average`（MPI=1 时的聚合方式，默认 1=Avg）
- 测试行为：`-c/--check`（正确性校验迭代数，默认 1）、`-z/--blocking`（阻塞模式 0-3，默认 0）、`-G/--cudagraph`（CUDA graph 捕获回放）、`-R/--local_register`（缓冲区注册，`2`=对称注册）、`-D/--device_implementation`（device API 实现）、`-H/--host_rma_implementation`（host 侧 RMA 实现）、`-T/--timeout`、`-J/--output_file`（JSON 输出）等

完整参数说明见 `--help`；分组并行运行（`NCCL_TESTS_SPLIT`）、通信域操作（`comm_ops_perf`）与 GIN device API microbenchmark 的用法与上游 nccl-tests v2.20.0 相同。

## Biren 适配说明

- **multimem 设备实现暂禁**：`all_reduce_perf -D 3` / `-D 4`（multimem AllReduce 路径）在 Biren 平台暂不可用——其依赖的多播 barrier 尚未支持，运行会直接报 `testNotImplemented` 并退出；请使用 `-D 0/1/2`
- **multimemLoadSum/Store 的 MIRA 实现**：`multimem_ops.h` 按 MIRA 指令集差异实现了 multimem 原 语（f64 与标量形式不可用时以 `__trap()` 显式拒绝），语义与 CUDA `multimem_*` 对应
- 工具集其余行为（参数、校验、输出格式、JSON 报告）与 nccl-tests v2.20.0 保持一致；针对上游的修改均以 `[Diff w/ NCCL]` 注释标注

## 许可证

BCCL Tests 以 BSD-3 许可发布（继承自 nccl-tests），详见 [LICENSE.txt](LICENSE.txt) 与 [Third_Party_Open_Source_Software_Notice.md](Third_Party_Open_Source_Software_Notice.md)。

---

Copyright (c) 2024-2026 Shanghai Biren Technology Co., Ltd. All rights reserved.
