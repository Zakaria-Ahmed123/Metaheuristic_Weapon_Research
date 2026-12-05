#include "problem.hpp"

#include <algorithm>
#include <cmath>
#include <random>
#include <utility>

namespace {

// Intercept probability for unit i engaging target j at slot t.
// Sets infeasible = true if the unit is out of range or cannot arrive in time.
double intercept_prob(const Scenario& s, int i, int j, int t, bool& infeasible) {
    const Interceptor& u = s.interceptors[i];
    const Target& g = s.targets[j];
    double d = std::hypot(u.x - g.x, u.y - g.y);
    double travel = d / u.speed;
    if (d > u.range || t < travel) {
        infeasible = true;
        return 0.0;
    }
    return u.p_max * std::exp(-0.05 * (t - travel));  // later engagement is less likely to succeed
}

}  // namespace

Scenario make_synthetic(int n_targets, int n_interceptors, unsigned seed) {
    std::mt19937 rng(seed);
    std::uniform_real_distribution<double> U(0.0, 1.0);
    const double kPi = 3.14159265358979323846;

    Scenario s;
    for (int j = 0; j < n_targets; ++j) {
        double r0 = 40.0 + 20.0 * U(rng);          // start radius [km]
        double ang = 2.0 * kPi * U(rng);
        double v = 0.15 + 0.15 * U(rng);           // inbound speed [km/s]
        Target t;
        t.x = r0 * std::cos(ang);
        t.y = r0 * std::sin(ang);
        t.weight = 1.0 + 4.0 * U(rng);
        t.t_impact = static_cast<int>((r0 - 10.0) / v);  // time to reach a 10 km perimeter
        s.targets.push_back(t);
    }
    for (int i = 0; i < n_interceptors; ++i) {
        double r = 5.0 * U(rng);
        double ang = 2.0 * kPi * U(rng);
        Interceptor u;
        u.x = r * std::cos(ang);
        u.y = r * std::sin(ang);
        u.speed = 0.8 + 0.4 * U(rng);
        u.range = 70.0;
        u.p_max = 0.85 + 0.10 * U(rng);
        u.cooldown = 3 + static_cast<int>(5.0 * U(rng));
        s.interceptors.push_back(u);
    }
    return s;
}

Evaluation evaluate(const Scenario& s, const Solution& sol) {
    const int N = static_cast<int>(s.targets.size());
    const int M = static_cast<int>(s.interceptors.size());
    Evaluation e{0.0, 0.0, 0.0, 0};
    double delay = 0.0;
    std::vector<std::vector<std::pair<int, int>>> per_unit(M);  // (slot, target) per unit

    for (int j = 0; j < N; ++j) {
        int i = sol.unit[j];
        if (i < 0) continue;
        int t = sol.slot[j];
        bool infeasible = false;
        e.value += s.targets[j].weight * intercept_prob(s, i, j, t, infeasible);
        if (infeasible) { e.violations++; e.penalty += 1.0; }
        if (t > s.targets[j].t_impact) { e.violations++; e.penalty += t - s.targets[j].t_impact; }
        delay += t;
        per_unit[i].push_back({t, j});
    }

    // Cooldown: consecutive engagements by the same unit must be spaced by its cooldown.
    for (int i = 0; i < M; ++i) {
        auto& list = per_unit[i];
        std::sort(list.begin(), list.end());
        for (size_t k = 1; k < list.size(); ++k) {
            int gap = list[k].first - list[k - 1].first;
            int need = s.interceptors[i].cooldown;
            if (gap < need) { e.violations++; e.penalty += need - gap; }
        }
    }

    e.fitness = e.value - s.lambda1 * delay - s.lambda2 * e.penalty;
    return e;
}
