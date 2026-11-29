# Sorting Algorithms Benchmark

![C](https://img.shields.io/badge/C-Programming-blue)
![Algorithms](https://img.shields.io/badge/Algorithms-Sorting-orange)
![Data Structures](https://img.shields.io/badge/Data_Structures-Arrays-purple)
![Memory Management](https://img.shields.io/badge/Memory-Management-green)
![Recursion](https://img.shields.io/badge/Recursion-Divide_and_Conquer-orange)
![Complexity](https://img.shields.io/badge/Analysis-Time_Complexity-red)
![Benchmarking](https://img.shields.io/badge/Performance-Benchmarking-blue)
## Overview

This project implements and analyzes six classical sorting algorithms in C. It was originally developed as part of the Algorithms and Data Structures laboratory coursework during my Information Engineering studies.

The objective is to investigate how array size and initial array ordering influence sorting performance by comparing execution times, comparisons and swaps.

## Implemented Algorithms

- Insertion Sort
- Selection Sort
- Shell Sort
- Top-Down Merge Sort
- Bottom-Up Merge Sort
- Quick Sort

## Project Structure

```text
sorting_algorithms_benchmark/
├── main.c       # Main program and entry point
├── sorting.c    # Sorting algorithms, helper functions and benchmarks
├── library.h    # Function declarations and shared definitions
├── README.md    # Project description and algorithm analysis
└── complexity.png # Theoretical growth rate visualization
```

## Time Complexity

The following table summarizes theoretical time complexity, where n represents the number of elements in the input array. Θ (Big Theta) denotes a tight asymptotic bound.

| Algorithm | Best case | Average case | Worst case |
|---|---|---|---|
| Insertion Sort | Θ(n) | Θ(n²) | Θ(n²) |
| Selection Sort | Θ(n²) | Θ(n²) | Θ(n²) |
| Shell Sort | Θ(n log n) | Gap-dependent; not specified | Θ(n²) |
| Top-Down Merge Sort | Θ(n log n) | Θ(n log n) | Θ(n log n) |
| Bottom-Up Merge Sort | Θ(n log n) | Θ(n log n) | Θ(n log n) |
| Quick Sort | Θ(n log n) | Θ(n log n) | Θ(n²) |

Average-case bounds for Insertion Sort and Quick Sort assume uniformly randomly ordered distinct elements.

## Theoretical Growth Rates

The following visualization illustrates how different complexity classes scale as the input size increases.

![Theoretical growth rates of all six sorting algorithms, grouped by complexity class](complexity.png)

### Interpretation of the Visualization

The visualization represents theoretical growth functions rather than experimentally measured execution times. Both axes use a linear scale. The curves show the representative functions n, n log₂ n and n², not exact operation counts. At large input sizes, quadratic growth makes the other two curves appear close to the horizontal axis; the smaller-range panel makes their differences easier to see.

Algorithms with the same asymptotic complexity are grouped into a single curve. Therefore, individual curves are not shown for every sorting algorithm.

Shell Sort's average-case complexity is not represented because its performance depends on the chosen gap sequence and no tight average-case bound is specified here for the halving gap sequence used in this implementation. Its best-case and worst-case growth rates are represented.

Although multiple algorithms may belong to the same complexity class, their actual execution times can differ due to implementation details, memory operations and input characteristics.

## Performance Analysis

The benchmarks use CPU time measured with `clock()`, along with counts of element comparisons and swaps. The initial-ordering experiment measures CPU time only. Swaps do not capture all data movement; Merge Sort, for example, copies elements rather than exchanging them.

The analysis focuses on two aspects:

- **Effect of initial ordering:** Comparing Selection Sort and Top-Down Merge Sort on arrays of 50,000 elements while varying k, the number of randomly selected elements moved to the end of the array (or fully shuffling when k equals the array size). This experiment is optional.
- **Effect of array size:** Comparing all six algorithms on shuffled arrays of 100, 200, 500 and 1,000 elements. Each benchmark configuration is repeated five times.
