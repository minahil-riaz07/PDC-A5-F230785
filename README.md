# Parallel and Distributed Computing – Assignment A5

## Project Overview

This project implements different parallel and distributed computing concepts using **C and MPI (Message Passing Interface)**. It demonstrates point-to-point communication, collective communication, and performance analysis of parallel programs.

The project is divided into three main parts:

- **Q1 – MPI Point-to-Point Communication**
- **Q2 – MPI Collective Communication**
- **Q3 – Performance Analyzer**

## Technologies Used

- C Programming Language
- MPI / OpenMPI
- GCC Compiler
- Python 3
- Matplotlib
- Pandas
- Git and GitHub

## Project Structure

```text
PDC-A5-F230785/
│
├── Q1_MPI_Communication/
│   ├── 1A_message_chain.c
│   ├── 1B_ring_communication.c
│   ├── 1C_all_to_all.c
│   ├── Q1_1B_p4.png
│   └── Q1_1B_p6.png
│
├── Q2_MPI_Collectives/
│   ├── 2A_scatter_reduce.c
│   ├── 2B_broadcast_gather.c
│   └── 2C_matrix_vector.c
│
├── Q3_Performance_Analyzer/
│   ├── src/
│   │   ├── sum_benchmark.c
│   │   ├── main.py
│   │   ├── metrics.py
│   │   └── plots.py
│   │
│   ├── figures/
│   ├── raw_timings.csv
│   └── metrics.csv
│
└── README.md
```

## Requirements

Make sure the following tools are installed:

- GCC
- OpenMPI
- Python 3
- Python libraries: Matplotlib and Pandas

On Ubuntu, install MPI and compiler dependencies using:

```bash
sudo apt update
sudo apt install gcc openmpi-bin libopenmpi-dev python3 python3-pip
```

Install Python libraries:

```bash
pip3 install matplotlib pandas
```

## Q1 – MPI Point-to-Point Communication

This section demonstrates communication between MPI processes using message-passing operations.

### 1A – Message Chain

Four processes communicate in a chain. Each process receives a value, performs an operation, and sends the updated value to the next process. The final result is 94.

### 1B – Ring Communication

Processes communicate with their neighboring processes in a circular arrangement.

Two approaches are implemented:

- Blocking communication
- Non-blocking communication using MPI_Isend and MPI_Irecv

The program was tested with 4 and 6 processes.

### 1C – All-to-All Communication

Every process exchanges data with every other process using MPI_Send and MPI_Recv.

The program uses 3 processes and verifies the received values.

## Q2 – MPI Collective Communication

This section demonstrates MPI collective operations.

### 2A – Scatter and Reduce

A large array is distributed among processes using MPI_Scatter. Each process calculates its local sum, and MPI_Reduce combines the results.

### 2B – Broadcast and Gather

MPI_Bcast distributes data from the root process to all processes. MPI_Gather collects the results back at the root process.

### 2C – Matrix-Vector Multiplication

Matrix rows are distributed among processes. The vector is broadcast to all processes, local calculations are performed, and the final results are gathered.

## Q3 – Performance Analyzer

This section analyzes the performance of serial and parallel execution using a sum workload.

### Benchmark Configuration

| Parameter | Value |
|---|---|
| Workload | Sum of integers |
| Input sizes | 1,000,000; 10,000,000; 100,000,000 |
| Process counts | 1, 2, 4, 8 |
| Repetitions | 5 |
| Measurement | Median execution time |

### How to Run

Navigate to the source directory:

```bash
cd Q3_Performance_Analyzer/src
```

Compile the C program:

```bash
mpicc -O0 -Wall -Wextra sum_benchmark.c -o sum_benchmark
```

Run the benchmark:

```bash
python3 main.py
```

Calculate performance metrics:

```bash
python3 metrics.py
```

Generate graphs:

```bash
python3 plots.py
```

### Generated Files

- `raw_timings.csv` – Individual execution timings.
- `metrics.csv` – Calculated performance metrics.
- `execution_time.png` – Execution time comparison.
- `speedup.png` – Speedup comparison.
- `efficiency.png` – Parallel efficiency comparison.
- `overhead.png` – Parallel overhead comparison.
- `dashboard.png` – Combined performance dashboard.

## Benchmark Results

The following table shows the measured median execution times in seconds.

| Input Size | Serial | P=2 | P=4 | P=8 |
|---|---:|---:|---:|---:|
| 1,000,000 | 0.002518 | 0.001399 | 0.001654 | 0.001958 |
| 10,000,000 | 0.023507 | 0.012286 | 0.013332 | 0.013290 |
| 100,000,000 | 0.239744 | 0.125491 | 0.127414 | 0.164269 |

## Performance Analysis

The performance analyzer was used to compare serial and parallel execution for three different input sizes. Each experiment was repeated five times, and the median execution time was used to reduce the effect of individual timing variations.

The results show that parallel execution improves performance compared to serial execution for all three input sizes. Among the tested configurations, two processes provided the best execution time in every workload.

For an input size of 1,000,000, the serial execution time was 0.002518 seconds, while the parallel execution with two processes took 0.001399 seconds. This resulted in a speedup of 1.800 and an efficiency of 90%.

For an input size of 10,000,000, the serial execution required 0.023507 seconds. With two processes, the execution time decreased to 0.012286 seconds. The speedup increased to 1.913, with an efficiency of approximately 95.7%.

For the largest input size of 100,000,000, serial execution took 0.239744 seconds, whereas two processes completed the task in 0.125491 seconds. This produced a speedup of 1.910 and an efficiency of approximately 95.5%.

However, increasing the number of processes did not always improve performance. The four-process configuration was slightly slower than the two-process configuration. The eight-process configuration also showed reduced efficiency, particularly for the largest workload, where its execution time increased to 0.164269 seconds.

This behavior can be explained by communication overhead, process coordination, and limited available computing resources. When more processes are used, additional time may be required to manage parallel execution. Therefore, adding more processes does not necessarily result in better performance.

Overall, the experiments demonstrate that parallel computing can reduce execution time, but the number of processes should be selected carefully. For the tested environment and workloads, two processes provided the most effective balance between execution time and parallel efficiency.

## Conclusion

This assignment demonstrates practical implementation of MPI communication techniques and parallel computing concepts. The performance analyzer also shows how execution time, speedup, efficiency, and overhead can be used to evaluate parallel programs.

The experimental results highlight that efficient parallel performance depends not only on the number of processes but also on communication costs and available system resources.

