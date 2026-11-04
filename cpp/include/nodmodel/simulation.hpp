#pragma once

#include "nodmodel/nodmodel.hpp"

/**
 * @file simulation.hpp
 * @brief Time integration of the nodule model.
 */

namespace nodmodel {

/**
 * @brief Result of a `nodrunSimulation` integration.
 */
struct SimulationResult {
    double t = 0.0;              /**< Final simulated time (s). */
    State x{};                   /**< Final metabolite concentrations (mM). */
    Flux flux{};                 /**< Final reaction fluxes (mM/s). */
    long steps = 0;              /**< Number of accepted integrator steps. */
    long function_evals = 0;     /**< Number of RHS evaluations. */
};

/**
 * @brief Integrate the nodule model from an initial state to a final time.
 *
 * Mirrors MATLAB `nodrunSimulation` (which uses `ode15s`); this port uses the
 * GSL MSBDF implicit solver.
 *
 * @param vmax Maximal reaction rates.
 * @param t_end Final time (s).
 * @param x0 Initial metabolite concentrations (mM), size kNumMetabolites.
 * @param rel_tol Relative tolerance passed to the integrator.
 * @param abs_tol Absolute tolerance passed to the integrator.
 * @return Final time, state, fluxes and integrator statistics.
 */
SimulationResult nodrunSimulation(const Vmax& vmax, double t_end,
                                  const State& x0, double rel_tol = 1e-6,
                                  double abs_tol = 1e-6);

}  // namespace nodmodel
