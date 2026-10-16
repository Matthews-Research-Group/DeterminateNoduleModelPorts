#pragma once

#include "nodmodel/nodmodel.hpp"

namespace nodmodel {

struct SimulationResult {
    double t = 0.0;
    State x{};
    Flux flux{};
    long steps = 0;
    long function_evals = 0;
};

// Integrate the nodule model from x0 to t_end and return the final state and
// flux, mirroring MATLAB nodrunSimulation (ode15s).
SimulationResult nodrunSimulation(const Vmax& vmax, double t_end,
                                  const State& x0, double rel_tol = 1e-6,
                                  double abs_tol = 1e-6);

}  // namespace nodmodel
