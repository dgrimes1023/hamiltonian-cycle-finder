# Hamiltonian Cycle Finder

A parallel implementation of a Hamiltonian cycle detection algorithm using OpenMPI for distributed computing.

**Author:** Daniel Grimes

## Overview

This project implements a parallel algorithm to find Hamiltonian cycles in undirected graphs. A Hamiltonian cycle is a path that visits each vertex in a graph exactly once and returns to the starting vertex. The algorithm uses MPI (Message Passing Interface) to distribute the computational workload across multiple processes.

## Technology Stack

- **Language:** C++
- **Parallel Computing:** OpenMPI
- **Build System:** Make
- **Compiler:** mpicxx (OpenMPI C++ compiler wrapper)

## Algorithm Details

The implementation uses a backtracking approach with parallel processing:

1. **Work Distribution:** At depth 3 of the search tree, work is distributed among processes based on the sum of the first three vertices in the path
2. **Load Balancing:** Each process handles paths where `(vertex_0 + vertex_1 + vertex_2) % num_processes == process_rank`
3. **Result Aggregation:** All processes send their results to rank 0 for consolidated output

## Input Format

The program expects graph data files where each line contains two integers representing an edge between vertices:
```
0 1
0 3
1 2
2 3
```

## How to Run Locally

### Prerequisites

- OpenMPI installed on your system
- G++ compiler
- Make build tool

### Installation of OpenMPI (Ubuntu/Debian)
```bash
sudo apt-get update
sudo apt-get install openmpi-bin openmpi-common libopenmpi-dev
```

### Build and Run

1. **Clone/Download the project**
   ```bash
   git clone <repository-url>
   cd hamiltonian-cycle-finder
   ```

2. **Compile the project**
   ```bash
   make
   ```

3. **Run with a single process**
   ```bash
   mpiexec -n 1 ./hamcycle <graph_data_file>
   ```

4. **Run with multiple processes (e.g., 4 processes)**
   ```bash
   mpiexec -n 4 --oversubscribe ./hamcycle <graph_data_file>
   ```

### Example Usage

```bash
# Run with the star5 graph
mpiexec -n 1 --oversubscribe ./hamcycle star5.data

# Run with 4 processes on small_6 graph
mpiexec -n 4 --oversubscribe ./hamcycle small_6.data
```

### Running Tests

The project includes automated tests:
```bash
make test
```

This will run all test cases and compare outputs against expected results.

### Clean Build

```bash
make clean
```

## Output Format

The program outputs results in the format:
```
<process_rank>/<total_processes>: Hamiltonian Cycle Path: <vertices> <start_vertex>
```

Example output:
```
0/1: Hamiltonian Cycle Path: 0 1 2 3 4 0
```

If no Hamiltonian cycle exists:
```
0/1: Hamiltonian Cycle does not exist
```

## Project Structure

- `main.cc` - Entry point and file I/O handling
- `hamcycle.h` - Header file with shared declarations
- `hamcycle.cc` - Core Hamiltonian cycle algorithm implementation
- `Makefile` - Build configuration
- `*.data` - Graph input files for testing
- `test.*` - Test scripts and expected outputs