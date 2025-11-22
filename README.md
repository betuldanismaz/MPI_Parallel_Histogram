# MPI Parallel Histogram Calculation

This project implements a parallel histogram calculation algorithm using **C++** and **Microsoft MPI (Message Passing Interface)**. It demonstrates the principles of distributed memory systems, data scattering, and result reduction.

## 🎯 Project Goal
The main objective is to calculate the frequency distribution (histogram) of a dataset containing 100 random integers (ranging from 0 to 9) by distributing the workload across multiple processors.

## ⚙️ Algorithm & Approach
This implementation uses the **Scatter-Reduce** pattern to optimize performance:

1.  **Data Generation (Rank 0):** The master process generates an array of 100 random integers.
2.  **Distribution (`MPI_Scatter`):** The dataset is split into equal chunks and distributed to all available processors.
3.  **Local Calculation:** Each processor calculates the frequency of numbers within its own chunk independently.
4.  **Aggregation (`MPI_Reduce`):** The local histograms from all processors are summed up into a global histogram on the master process using `MPI_SUM`.

## 🛠️ Tech Stack
* **Language:** C++
* **Library:** MS-MPI (Microsoft Message Passing Interface)
* **IDE:** Visual Studio Code

## 🚀 How to Build and Run

### Prerequisites
* G++ Compiler (MinGW)
* Microsoft MPI SDK & Runtime installed

### 1. Compilation
To compile the project, use the following command in the terminal (ensure your include/lib paths are correct):

```bash
g++ main.cpp -o main.exe -I "D:\Include" -L "D:\Lib\x64" -lmsmpi
