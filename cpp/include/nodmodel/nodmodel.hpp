#pragma once

#include <array>
#include <cstddef>

#include "nodmodel/vmaxvalues.hpp"

namespace nodmodel {

constexpr std::size_t kNumMetabolites = 60;
constexpr std::size_t kNumFlux = 68;

using State = std::array<double, kNumMetabolites>;
using Flux = std::array<double, kNumFlux>;

// Reaction fluxes, mirroring MATLAB nodModel_Flux.
Flux nodModel_Flux(double t, const State& x, const Vmax& vmax);

// ODE right-hand side, mirroring MATLAB nodModel_ODE.
State nodModel_ODE(double t, const State& x, const Vmax& vmax);

const std::array<const char*, kNumMetabolites>& metabolite_names();
const std::array<const char*, kNumFlux>& reaction_names();

}  // namespace nodmodel
