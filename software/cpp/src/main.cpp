#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>

#include "ga.hpp"

// Usage: wta_ga [targets=20] [interceptors=6] [seed=42]
// Run from the repository root so results/ is created there.
int main(int argc, char** argv) {
    int n_targets = argc > 1 ? std::atoi(argv[1]) : 20;
    int n_interceptors = argc > 2 ? std::atoi(argv[2]) : 6;
    unsigned seed = argc > 3 ? static_cast<unsigned>(std::atoi(argv[3])) : 42u;

    Scenario s = make_synthetic(n_targets, n_interceptors, seed);
    GAConfig cfg;
    cfg.seed = seed;

    auto t0 = std::chrono::steady_clock::now();
    GAResult r = run_ga(s, cfg);
    auto t1 = std::chrono::steady_clock::now();
    double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();

    std::cout << "Targets N=" << n_targets << "  Interceptors M=" << n_interceptors
              << "  seed=" << seed << "\n";
    std::cout << "Best J=" << r.best_eval.fitness << "  value=" << r.best_eval.value
              << "  penalty=" << r.best_eval.penalty << "  violations=" << r.best_eval.violations
              << "  time=" << ms << " ms\n";
    for (int j = 0; j < n_targets; ++j) {
        if (r.best.unit[j] >= 0)
            std::cout << "  target " << j << " -> interceptor " << r.best.unit[j]
                      << " at slot " << r.best.slot[j] << "\n";
    }

    std::filesystem::create_directories("results");
    std::ofstream csv("results/convergence.csv");
    csv << "generation,best_fitness\n";
    for (size_t g = 0; g < r.history.size(); ++g) csv << g << "," << r.history[g] << "\n";
    std::cout << "Convergence curve written to results/convergence.csv\n";
    return 0;
}
