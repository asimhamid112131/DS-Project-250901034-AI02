# Smart Gym Equipment Allocation System

**Student:** Asim Hamid  
**Registration:** 250901034  
**Section:** AI02  
**Course:** 209111 Data Structures, Fall 2026  
**Repository:** https://github.com/asimhamid112131/DS-Project-250901034-AI02

## Problem statement

A large gym chain needs to check equipment availability, allocate equipment to a member, and release it after use. Each item has a unique ID, so the same equipment cannot be allocated to two members in a single session.

This project compares three custom data structures solving the same problem on identical synthetic datasets:

- Singly Linked List (linear search)
- Sorted Array (merge sort and binary search)
- AVL Tree (self-balancing binary search tree)

## Data and operations

The dataset has four integer fields: equipment ID, branch ID, type, and member ID. A member ID of zero means available. A positive member ID means allocated. Four shuffled datasets contain 10,000, 25,000, 50,000 and 100,000 equipment records, with 200 equipment items per branch. Generated records are initially available, and equipment IDs remain fixed during a session.

The menu supports searching by equipment ID, allocating only available equipment, and releasing occupied equipment. It rejects missing IDs and double allocation. Changes are held in memory and are not saved after exit.

## Project files

- `src/SmartGymEquipmentAllocation.cpp` — all three custom data structures, dataset generator, loader, menu and benchmark functions
- `data_scripts/generate_data.bat` — regenerate all four datasets after compilation
- `equipment_*.csv` — generated datasets
- `run_benchmark.bat` — runs three isolated trials for every structure and dataset size
- `benchmarks/benchmark_results.csv` — raw measured results
- `benchmarks/benchmark_summary.csv` — median results
- `benchmarks/Benchmark_Graphs.png` — four performance charts
- `report/250901034_AsimHamid_AI02_Technical_Report.pdf` — technical report

## Build and run on Windows

The program was developed using Dev-C++ 5.11 (TDM-GCC 4.9.2, 64-bit, C++11). Windows PSAPI provides peak process memory measurement.

Open Command Prompt in the repository root. If GCC is available in PATH:

```bat
g++ -std=c++11 src\SmartGymEquipmentAllocation.cpp -o SmartGymEquipmentAllocation.exe -lpsapi
```

If you use the default Dev-C++ installation and GCC is not available in PATH:

```bat
"C:\Program Files (x86)\Dev-Cpp\MinGW64\bin\g++.exe" -std=c++11 src\SmartGymEquipmentAllocation.cpp -o SmartGymEquipmentAllocation.exe -lpsapi
```

To use the interactive menu (with the 100,000-record dataset):

```bat
SmartGymEquipmentAllocation.exe
```

Select 1 (Linked List), 2 (Sorted Array), or 3 (AVL Tree). Search ID 101, allocate it to member 501, try allocating the same ID again (rejected), and release it. Restart to try another structure.

To regenerate the synthetic datasets with the implemented `--generate` option:

```bat
data_scripts\generate_data.bat
```

The generator overwrites the four existing dataset CSV files.

Run the full benchmark suite:

```bat
run_benchmark.bat
```

This creates a new `benchmark_results.csv` in the repository root. The original experimental CSV is archived in the benchmarks directory. You can also run a single trial:

```bat
SmartGymEquipmentAllocation.exe --bench 10000 1 1
```

Arguments are record count, structure (1–3), and trial number.

## Complexity

| Structure | Build time | Best search | Average search | Worst search | Resident space |
|---|---|---|---|---|---|
| Linked List | O(n) | O(1) | O(n) | O(n) | O(n) |
| Sorted Array | O(n log n) | O(1) | O(log n) | O(log n) | O(n) |
| AVL Tree | O(n log n) | O(1) | O(log n) | O(log n) | O(n) |

Equipment allocation and release both search by ID and then update a member field in O(1). Therefore they have the same overall complexity as search. The array uses a temporary O(n) merge buffer at build time. The AVL tree uses rotations to maintain logarithmic tree height.

## Experimental results

Intel Core i7 (10th generation), 32 GB RAM, Windows 10. All 36 trials used 12,000 mixed operations each, approximately 40% search, 30% allocation attempts, 30% release attempts, and 10% missing IDs. Median of three trials:

| Equipment records | Linked List (ms) | Sorted Array (ms) | AVL Tree (ms) |
|---:|---:|---:|---:|
| 10,000 | 248.865 | 1.703 | 1.600 |
| 25,000 | 682.748 | 1.935 | 1.850 |
| 50,000 | 1361.683 | 1.901 | 2.014 |
| 100,000 | 2711.650 | 2.066 | 2.212 |

At 100,000 records the linked list builds fastest (5.283 ms) but has the slowest mixed operations. The sorted array gives the lowest execution time and index memory (1.526 MiB). The AVL tree is competitive and has guaranteed logarithmic search, with additional node and balancing costs.

Checksums matched for all three structures at every tested size. The benchmark suite produced 432,000 total operations. Peak process RAM includes the runtime, input and temporary buffers, while the index memory estimate counts only the structure itself.

## Declaration

ChatGPT provided step-by-step implementation assistance, benchmark analysis and report drafting. All reported data came from the runs performed on the student computer using the project's synthetic dataset generator.
