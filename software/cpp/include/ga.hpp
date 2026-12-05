#pragma once
#include <vector>

#include "problem.hpp"

struct GAConfig {
    int population = 100;
    int generations = 300;
    double crossover_rate = 0.9;
    double mutation_rate = 0.05;  // per gene
    int tournament = 3;
    int elite = 2;
    unsigned seed = 42;
};

struct GAResult {
    Solution best;
    Evaluation best_eval;
    std::vector<double> history;  // best fitness per generation
};

GAResult run_ga(const Scenario& s, const GAConfig& cfg);
