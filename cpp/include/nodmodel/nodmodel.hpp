#pragma once

#include <array>
#include <cstddef>

#include "nodmodel/vmaxvalues.hpp"

/**
 * @file nodmodel.hpp
 * @brief Core state, flux and ODE interface of the nodule model.
 */

namespace nodmodel {

/** @brief Number of metabolites in the model. */
constexpr std::size_t kNumMetabolites = 60;
/** @brief Number of reaction fluxes in the model. */
constexpr std::size_t kNumFlux = 68;

/** @brief Metabolite concentration vector (mM), indexed like metabolite_names(). */
using State = std::array<double, kNumMetabolites>;
/** @brief Reaction flux vector (mM/s), indexed like reaction_names(). */
using Flux = std::array<double, kNumFlux>;

/**
 * @brief Evaluate every reaction flux at a given state.
 * @param t Time (s), available for time-dependent rate laws.
 * @param x Metabolite concentrations (mM), size kNumMetabolites.
 * @param vmax Maximal reaction rates.
 * @return Flux vector (mM/s), size kNumFlux.
 */
Flux nodModel_Flux(double t, const State& x, const Vmax& vmax);

/**
 * @brief Right-hand side of the ODE system, dx/dt = stoichiometry * flux.
 * @param t Time (s).
 * @param x Metabolite concentrations (mM), size kNumMetabolites.
 * @param vmax Maximal reaction rates.
 * @return Time derivative of the state (mM/s), size kNumMetabolites.
 */
State nodModel_ODE(double t, const State& x, const Vmax& vmax);

/**
 * @brief Names of the state entries, in State index order.
 * @return Reference to the fixed array of `kNumMetabolites` names.
 */
const std::array<const char*, kNumMetabolites>& metabolite_names();

/**
 * @brief Names of the flux entries, in Flux index order.
 * @return Reference to the fixed array of `kNumFlux` names.
 */
const std::array<const char*, kNumFlux>& reaction_names();

}  // namespace nodmodel
