// Downstream smoke test for the installed determinate_nodule_model package.
// It links against the exported target, runs the model and checks the
// nitrogen-fixation efficiency against the MATLAB reference value.
#include <cmath>
#include <iostream>

#include <nodmodel/gcgn.hpp>
#include <nodmodel/nodmodel.hpp>
#include <nodmodel/simulation.hpp>

int main() {
    const nodmodel::Vmax vmax = nodmodel::vmaxvalues();

    nodmodel::State x0{};
    x0.fill(28.89);

    const nodmodel::SimulationResult sim =
        nodmodel::nodrunSimulation(vmax, 20000.0, x0);

    const double gcgn = nodmodel::gcgn(sim.flux);
    const double reference = 4.1349307701905014;  // MATLAB sim_gcgn.csv

    std::cout << "kNumMetabolites=" << nodmodel::kNumMetabolites
              << " kNumFlux=" << nodmodel::kNumFlux
              << " steps=" << sim.steps << " gcgn=" << gcgn << std::endl;

    return std::fabs(gcgn - reference) / (1.0 + std::fabs(reference)) < 1e-7
               ? 0
               : 1;
}
