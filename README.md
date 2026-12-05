# Metaheuristic Weapon-Target Assignment (WTA) Research

Synthetic counter-UAV WTA with engagement scheduling, solved by a genetic algorithm (C++).
Planned FPGA (VHDL) accelerator for the inner loop. Target: ADST-2027 (see `docs/references.md`).

## Layout

```
software/cpp/   C++ baseline solver (GA) and synthetic scenario generator
hardware/vhdl/  FPGA accelerator (not started)
docs/           Paper references
```

## Run (C++)

Requires CMake 3.16+ and a C++17 compiler. Run from the repo root:

```bash
cmake -S software/cpp -B build/cpp
cmake --build build/cpp
./build/cpp/wta_ga 20 6 42        # targets, interceptors, seed
```

Output: best fitness and assignments on stdout, convergence curve in `results/convergence.csv`.

## Notes

- All scenario data is synthetic and unclassified.
- Fitness: `J = Σ w_j·P_ij − λ1·Σt − λ2·Φ` (see `software/cpp/src/problem.cpp`).
