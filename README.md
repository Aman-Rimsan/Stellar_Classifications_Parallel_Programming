# Stellar Redshift Analysis Using Parallel Computing

## Project Overview

A scientific data processing and parallel computing project developed in C that compares Sequential, OpenMP, and POSIX Threads (Pthreads) implementations for analyzing the redshift distributions of 100,000 astronomical observations.

The project investigates computational performance, workload distribution, multithreading, and synchronization while maintaining consistent analytical results across all three implementations.

OpenMP achieved a **1.73× speedup and a 42.3% reduction in execution time** compared to the sequential implementation in the recorded benchmark.

## Project Objectives

- Analyze redshift distributions across stars, galaxies, and quasars.
- Implement sequential and parallel data processing algorithms.
- Benchmark different parallel programming approaches.
- Investigate the impact of thread count and dataset size on execution time.
- Apply efficient workload partitioning and thread synchronization techniques.
- Interpret astronomical data through computational analysis.

## Technologies Used

| Technology | Purpose |
|---|---|
| C | Core programming language |
| OpenMP | Shared-memory parallel programming |
| POSIX Threads | Explicit thread management |
| GCC | Compilation |
| CSV | Scientific data processing |
| Git & GitHub | Version control and collaboration |

## Dataset

This project uses the [Stellar Classification Dataset — SDSS17](https://www.kaggle.com/datasets/fedesoriano/stellar-classification-dataset-sdss17) from Kaggle.

The original dataset contains 100,000 astronomical observations and 18 attributes collected through the Sloan Digital Sky Survey (SDSS).

The dataset was preprocessed to retain three relevant attributes:

| Attribute | Description |
|---|---|
| Object ID | Unique astronomical object identifier |
| Class | Galaxy, star, or quasar |
| Redshift | Observed shift in the wavelength of light |

### Dataset Distribution

| Classification | Observations | Percentage |
|---|---:|---:|
| Galaxies | 59,445 | 59.45% |
| Stars | 21,594 | 21.59% |
| Quasars | 18,961 | 18.96% |
| **Total** | **100,000** | **100%** |

## Implementation

### Sequential

The sequential implementation serves as the baseline for performance evaluation. All computations are performed using a single thread.

- Sequential dataset traversal
- Classification-based filtering
- Minimum and maximum redshift calculations
- Redshift histogram generation

### OpenMP

The OpenMP implementation distributes computational workloads across multiple threads using compiler directives.

Key parallel programming techniques:

- Parallel for loops
- Static workload scheduling
- Thread-private histograms
- Critical sections
- Minimum and maximum reductions
- Configurable thread counts
- Shared-memory parallelism

Thread-private histograms minimize contention by allowing each thread to accumulate its own results before merging them into the shared histogram.

### POSIX Threads (Pthreads)

The POSIX implementation provides explicit control over thread creation, workload distribution, synchronization, and termination.

Key parallel programming techniques:

- Manual workload partitioning
- Thread creation using `pthread_create()`
- Thread synchronization using mutexes
- Thread-local computations
- Aggregation of partial results
- Thread joining using `pthread_join()`
- Configurable thread counts

## Astronomical Redshift Analysis

Redshift describes the increase in the wavelength of electromagnetic radiation received from an astronomical object. Negative redshift, also known as blueshift, describes a decrease in wavelength.

Each implementation calculates:

- Redshift frequency distributions
- Minimum and maximum redshift per classification
- Equivalent relativistic Doppler velocities
- Execution time

The equivalent Doppler velocity is calculated using:

**v = c × ((1 + z)² − 1) / ((1 + z)² + 1)**

Where:

- v = equivalent Doppler velocity (km/s)
- z = observed redshift
- c = speed of light (299,792.458 km/s)

For cosmological redshifts, this represents a Doppler-equivalent velocity rather than the exact recession velocity caused by cosmic expansion.

## Analysis Results

All three implementations produced identical astronomical results.

### Redshift Distribution

| Redshift Interval | Galaxies | Stars | Quasars |
|---|---:|---:|---:|
| Negative redshift | 42 | 13,682 | 0 |
| [0, 0.4] | 26,458 | 7,912 | 648 |
| (0.4, 0.8] | 28,506 | 0 | 1,884 |
| (0.8, 1.2] | 4,148 | 0 | 3,021 |
| (1.2, 1.6] | 223 | 0 | 3,777 |
| Greater than 1.6 | 68 | 0 | 9,631 |
| **Total** | **59,445** | **21,594** | **18,961** |

### Minimum and Maximum Redshift

| Classification | Minimum Redshift | Maximum Redshift |
|---|---:|---:|
| Galaxies | -0.00997067 | 1.99552 |
| Stars | -0.00413608 | 0.00415325 |
| Quasars | 0.000460623 | 7.01124 |

### Astronomical Findings

- Approximately 63.36% of observed stars exhibited negative redshift.
- All observed stars had redshift values below 0.4.
- Approximately 92.46% of galaxies had redshift values between 0 and 0.8.
- Approximately 50.79% of quasars exhibited redshift values greater than 1.6.
- Quasars exhibited the highest maximum redshift among the three classifications.
- Stars exhibited the narrowest redshift distribution.

These findings demonstrate distinct redshift characteristics across the three astronomical object classifications within the dataset.

## Performance Evaluation

Each implementation was executed five times using the complete dataset of 100,000 astronomical observations.

Execution time was measured using `omp_get_wtime()`, excluding CSV loading and final output printing.

### Benchmark Configuration

| Implementation | Threads | Dataset Size |
|---|---:|---:|
| Sequential | 1 | 100,000 |
| OpenMP | 20 | 100,000 |
| POSIX Threads | 4 | 100,000 |

### Execution Time Results

All execution times are measured in milliseconds (ms).

| Run | Sequential | OpenMP | POSIX Threads |
|---|---:|---:|---:|
| 1 | 5.00 | 3.00 | 4.00 |
| 2 | 6.00 | 3.00 | 4.00 |
| 3 | 5.00 | 3.00 | 6.00 |
| 4 | 5.00 | 3.00 | 4.00 |
| 5 | 5.00 | 3.00 | 5.00 |
| **Average** | **5.20** | **3.00** | **4.60** |

### Performance Comparison

| Implementation | Average Runtime | Speedup | Runtime Reduction |
|---|---:|---:|---:|
| Sequential | 5.20 ms | 1.00× | 0% |
| OpenMP | 3.00 ms | 1.73× | 42.31% |
| POSIX Threads | 4.60 ms | 1.13× | 11.54% |

### Average Execution Time

Lower execution time indicates better performance.

    Sequential     ████████████████████  5.20 ms
    OpenMP         ████████████          3.00 ms
    POSIX Threads  ██████████████████    4.60 ms

### Speedup Calculation

Speedup is calculated as:

**Speedup = Sequential Runtime / Parallel Runtime**

Runtime reduction is calculated as:

**Runtime Reduction (%) = (1 − Parallel Runtime / Sequential Runtime) × 100**

### Additional Four-Thread Evaluation

Although the original presentation benchmark used 20 threads for OpenMP and four threads for POSIX Threads, additional testing was conducted with OpenMP configured to use four threads.

OpenMP remained the fastest implementation when both parallel implementations were configured with the same number of threads.

This demonstrates that the observed performance advantage was not solely dependent on OpenMP having a higher thread count.

Exact execution times for this additional experiment were not recorded in the presentation.

### Performance Discussion

OpenMP achieved the lowest execution time among the tested implementations.

Potential factors contributing to its performance advantage include:

- Efficient runtime-managed thread scheduling
- Reduced explicit thread management overhead
- Built-in parallel reduction operations
- Thread-private histogram accumulation
- Reduced synchronization contention

The POSIX Threads implementation also improved performance compared to sequential processing. However, explicit thread creation, termination, and mutex synchronization may introduce additional overhead.

Because the programs process relatively small workloads with execution times measured in milliseconds, thread management and synchronization costs can significantly influence overall performance.

The results are specific to the tested hardware, dataset, and implementation configurations.

## Key Findings

- All three implementations produced identical analytical results.
- OpenMP achieved the best recorded computational performance.
- OpenMP achieved a 1.73× speedup over sequential processing.
- OpenMP reduced execution time by approximately 42.3%.
- POSIX Threads achieved a 1.13× speedup over sequential processing.
- OpenMP remained the fastest implementation when restricted to four threads.
- Parallelization performance depends on implementation efficiency, synchronization overhead, workload size, and thread management.

## Repository Structure

| File | Description |
|---|---|
| `sequential.c` | Sequential baseline implementation |
| `openmp.c` | OpenMP parallel implementation |
| `posix.c` | POSIX Threads parallel implementation |
| `star_classification.csv` | Preprocessed astronomical dataset |
| `sequential.exe` | Compiled sequential executable |
| `openmp.exe` | Compiled OpenMP executable |
| `posix.exe` | Compiled POSIX executable |
| `README.md` | Project documentation |

## Installation and Usage

### Prerequisites

- GCC compiler
- OpenMP support
- POSIX Threads support
- Preprocessed CSV dataset

### Compilation

Using a compatible GCC environment, compile the programs with:

    gcc -O2 -fopenmp sequential.c -o sequential
    gcc -O2 -fopenmp openmp.c -o openmp
    gcc -O2 -fopenmp -pthread posix.c -o posix

### Running the Programs

    ./sequential
    ./openmp
    ./posix

Ensure the `star_classification.csv` file is located in the current working directory.

### Configuring Dataset Size

Modify the following constant to experiment with different dataset sizes:

    #define MAX_STELLAR_BODIES 100000

### Configuring Thread Count

Modify the following constant in the OpenMP and POSIX implementations:

    #define NUM_THREADS 4

Recompile the programs after modifying these parameters.

## Technical Skills Demonstrated

- C programming
- High-performance computing (HPC)
- Parallel algorithm design
- Multithreading and concurrency
- Shared-memory parallelism
- Mutex synchronization
- Race condition prevention
- Parallel reductions
- Critical sections
- Workload partitioning
- Performance benchmarking
- Scientific data analysis
- Dynamic memory management
- Collaborative software development

## Contributors

### Amanulla Mohammed Rimsan

- Sequential and parallel algorithm development
- Implementation of computational functions
- Astronomical interpretation of analytical results
- Performance benchmarking and technical reporting

### Adrian Ramirez

- Data wrangling and preprocessing
- Sequential and parallel algorithm development
- Implementation of computational functions
- Performance benchmarking and technical reporting

## Acknowledgements

- Sloan Digital Sky Survey (SDSS)
- Kaggle — Stellar Classification Dataset SDSS17
- OpenMP API
- POSIX Threads API

Developed as a collaborative academic project for a Massively Parallel Programming course.
