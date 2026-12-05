#include "ga.hpp"

#include <algorithm>
#include <random>
#include <utility>

namespace {

using Rng = std::mt19937;

struct Individual {
    Solution sol;
    Evaluation eval;
};

int rand_int(Rng& rng, int lo, int hi) { return std::uniform_int_distribution<int>(lo, hi)(rng); }
double rand01(Rng& rng) { return std::uniform_real_distribution<double>(0.0, 1.0)(rng); }

Solution random_solution(const Scenario& s, Rng& rng) {
    const int N = static_cast<int>(s.targets.size());
    const int M = static_cast<int>(s.interceptors.size());
    Solution sol{std::vector<int>(N), std::vector<int>(N)};
    for (int j = 0; j < N; ++j) {
        sol.unit[j] = rand_int(rng, -1, M - 1);
        sol.slot[j] = rand_int(rng, 0, s.targets[j].t_impact);
    }
    return sol;
}

void mutate(const Scenario& s, Solution& sol, double rate, Rng& rng) {
    const int M = static_cast<int>(s.interceptors.size());
    for (size_t j = 0; j < sol.unit.size(); ++j) {
        if (rand01(rng) < rate) sol.unit[j] = rand_int(rng, -1, M - 1);
        if (rand01(rng) < rate) sol.slot[j] = rand_int(rng, 0, s.targets[j].t_impact);
    }
}

// Uniform crossover: each target's gene pair comes from either parent.
Solution crossover(const Solution& a, const Solution& b, Rng& rng) {
    Solution c = a;
    for (size_t j = 0; j < a.unit.size(); ++j) {
        if (rand01(rng) < 0.5) {
            c.unit[j] = b.unit[j];
            c.slot[j] = b.slot[j];
        }
    }
    return c;
}

const Individual& tournament(const std::vector<Individual>& pop, int k, Rng& rng) {
    int best = rand_int(rng, 0, static_cast<int>(pop.size()) - 1);
    for (int r = 1; r < k; ++r) {
        int c = rand_int(rng, 0, static_cast<int>(pop.size()) - 1);
        if (pop[c].eval.fitness > pop[best].eval.fitness) best = c;
    }
    return pop[best];
}

}  // namespace

GAResult run_ga(const Scenario& s, const GAConfig& cfg) {
    Rng rng(cfg.seed);

    std::vector<Individual> pop;
    pop.reserve(cfg.population);
    for (int k = 0; k < cfg.population; ++k) {
        Solution sol = random_solution(s, rng);
        Evaluation ev = evaluate(s, sol);
        pop.push_back({std::move(sol), ev});
    }

    auto by_fitness = [](const Individual& a, const Individual& b) {
        return a.eval.fitness > b.eval.fitness;
    };

    GAResult res;
    for (int g = 0; g < cfg.generations; ++g) {
        std::sort(pop.begin(), pop.end(), by_fitness);
        res.history.push_back(pop[0].eval.fitness);

        std::vector<Individual> next(pop.begin(), pop.begin() + cfg.elite);
        while (static_cast<int>(next.size()) < cfg.population) {
            const Individual& p1 = tournament(pop, cfg.tournament, rng);
            const Individual& p2 = tournament(pop, cfg.tournament, rng);
            Solution child = (rand01(rng) < cfg.crossover_rate) ? crossover(p1.sol, p2.sol, rng) : p1.sol;
            mutate(s, child, cfg.mutation_rate, rng);
            Evaluation ev = evaluate(s, child);
            next.push_back({std::move(child), ev});
        }
        pop = std::move(next);
    }

    std::sort(pop.begin(), pop.end(), by_fitness);
    res.best = pop[0].sol;
    res.best_eval = pop[0].eval;
    res.history.push_back(pop[0].eval.fitness);
    return res;
}
