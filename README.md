# HelixMatcher

A high-performance C application for DNA sequence analysis and pattern matching using advanced string matching algorithms.

---

## Features

* Multiple pattern matching algorithms:

  * KMP (Knuth-Morris-Pratt)
  * Rabin-Karp
  * Suffix Array Search
  * Linear Search with mismatch tolerance

* DNA sequence analysis:

  * GC content calculation
  * Levenshtein/Edit distance
  * DNA validation

* DNA operations:

  * Reverse complement
  * DNA → RNA transcription

* Persistent storage:

  * Save and load DNA sequences

* Performance benchmarking:

  * Execution time comparison of algorithms

---

## Prerequisites

* GCC compiler (C99 compatible)
* Standard C library
* Windows / Linux / macOS

---

## Project Structure

```text id="w9v3ls"
HelixMatcher/
│
├── include/        # Header files (.h)
├── src/            # Source files (.c)
├── output/         # Compiled executable
├── README.md
└── Makefile
```

---

## Build Instructions

Compile the complete project using:

```bash id="7bw7yy"
gcc -Wall -Wextra -g3 src/*.c -Iinclude -o output/helixmatcher.exe
```

### Flag Explanation

| Flag                         | Meaning                |
| ---------------------------- | ---------------------- |
| `-Wall`                      | Enable common warnings |
| `-Wextra`                    | Enable extra warnings  |
| `-g3`                        | Include debug symbols  |
| `-Iinclude`                  | Header file directory  |
| `-o output/helixmatcher.exe` | Output executable      |

---

## Running the Program

### Windows

```bash id="vl4vgt"
.\output\helixmatcher.exe
```

### Linux/macOS

```bash id="7u1a8r"
./output/helixmatcher.exe
```

---

## Menu Features

1. DNA Sequence Search
2. Sequence Analysis
3. Database Operations
4. DNA Conversions
5. Algorithm Performance Comparison

---

## Algorithms Implemented

| Algorithm            | Time Complexity  |
| -------------------- | ---------------- |
| KMP                  | O(n + m)         |
| Rabin-Karp           | O(n + m) average |
| Suffix Array Search  | O(m log n)       |
| Levenshtein Distance | O(n × m)         |

Where:

* `n` = text length
* `m` = pattern length

---

## Supported DNA Characters

Valid DNA bases:

```text id="z8jztt"
A T G C
```

Invalid characters are automatically rejected.

---

## Example Build and Run

```bash id="bjhmx0"
gcc src\*.c -Iinclude -o output\helixmatcher.exe

.\output\helixmatcher.exe
```

---

## Author

Akash M P
