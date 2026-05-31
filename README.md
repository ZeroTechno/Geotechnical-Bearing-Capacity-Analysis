"# Geotechnical-Bearing-Capacity-Analysis" 

It's a computational C++ tool developed for Geotechnical Engineering applications to evaluate the bearing capacity of shallow foundations. 

## Features
* **Multi-Geometry Support:** Computes bearing capacities for Square, Strip, and Circular footing designs.
* **Flexible Input Methods:** * **Interactive Mode:** Step-by-step terminal wizard with built-in basic input validation.
  * **File-Reading Mode:** Parses data from a symbolic text file (`foundation.txt`) using a robust key-value identifier system (`b=`, `df=`, `phi=`, etc.) rather than rigid positional formatting.
* **Computational Core:** Handles complex trigonometric and exponential calculations to determine Terzaghi Bearing Capacity Factors ($N_c$, $N_q$, $N_\gamma$) and shape factors ($s$).
* **Dual Output:** Displays an immediate summary of final geotechnical results directly to the console terminal and generates a detailed, auditable logging file (`results.txt`).

## Technical Specifications & Architecture

### Data Architecture
The program centers around a unified `FoundationData` structure that acts as the primary data object. This structure houses:
* Input parameters: Width ($B$), Depth ($D_f$), Cohesion ($c$), Friction Angle ($\phi$), Unit Weight ($\gamma$), and Factor of Safety ($FS$).
* Calculated results: Ultimate capacity ($q_u$), Allowable capacity ($q_a$), $N$ factors, and shape ($s$) factors.
* Internal boolean flags to keep track of successfully validated and parsed parameters.

### Execution Flow
1. **`main()`:** Entry point that handles the operational lifecycle, coordinates user input choices, executes computational calls, and commands output writing.
2. **`readInstructions()` / `parseFlexibleLine()`:** Core text processor that scans input files for primary symbolic instructions (`TITLE:`, `METHOD:`) and extracts numerical geotechnical variables dynamically.
3. **`getInputInteractively()`:** Interactive console input pipeline.
4. **`calculateBearingFactors()`:** Runs core numerical algorithms for trigonometric/exponential Terzaghi factors.
5. **`calculateUltimateCapacity()` & `calculateAllowableCapacity()`:** Assembles the three tiers of the Terzaghi equation (Cohesion, Surcharge, and Weight terms) and divides by the safety factor ($FS$).
6. **`writeResults()`:** Outputs details to `results.txt`.

## Limitations
* Evaluates single-layer homogeneous soil profiles only.
* Does not currently account for advanced environmental factors like groundwater table effects or inclined loading conditions.

## Getting Started

### Prerequisites
* A C++ compiler supporting C++11 or higher (e.g., `g++`, MSVC, Clang).

### Compilation
Compile the program using your preferred terminal compiler:
```bash
g++ -o foundation_analyzer main.cpp
