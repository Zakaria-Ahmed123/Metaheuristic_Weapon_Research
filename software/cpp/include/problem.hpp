#pragma once
#include <vector>

// Synthetic counter-UAV weapon-target assignment (WTA) with engagement scheduling.
// All units are abstract (km, seconds). Not based on any real system data.

struct Target {
    double x, y;      // position [km]
    double weight;    // threat weight w_j
    int t_impact;     // deadline: last allowed engagement slot [s]
};

struct Interceptor {
    double x, y;      // position [km]
    double speed;     // [km/s]
    double range;     // [km]
    double p_max;     // max intercept probability
    int cooldown;     // minimum gap between engagements [s]
};

struct Scenario {
    std::vector<Target> targets;
    std::vector<Interceptor> interceptors;
    double lambda1 = 0.01;  // delay penalty weight
    double lambda2 = 10.0;  // feasibility penalty weight
};

// Chromosome: one gene pair per target.
struct Solution {
    std::vector<int> unit;  // interceptor index, or -1 = unassigned
    std::vector<int> slot;  // engagement time slot in [0, t_impact]
};

struct Evaluation {
    double fitness;      // J = value - lambda1 * delay - lambda2 * penalty
    double value;        // sum w_j * P_ij
    double penalty;      // Phi(x, t): size of constraint violations
    int violations;      // number of violated constraints
};

Scenario make_synthetic(int n_targets, int n_interceptors, unsigned seed);
Evaluation evaluate(const Scenario& s, const Solution& sol);
