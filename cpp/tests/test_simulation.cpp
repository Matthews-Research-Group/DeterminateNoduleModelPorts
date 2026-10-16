#include <cmath>
#include <string>
#include <vector>

#include <catch2/catch_test_macros.hpp>

#include "nodmodel/csv.hpp"
#include "nodmodel/gcgn.hpp"
#include "nodmodel/nodmodel.hpp"
#include "nodmodel/simulation.hpp"
#include "nodmodel/vmaxvalues.hpp"

#include <algorithm>

namespace {

const std::string kRef = REFERENCE_DIR;

double combined_error(const std::vector<double>& a,
                      const std::vector<double>& b) {
    REQUIRE(a.size() == b.size());
    double m = 0.0;
    for (std::size_t i = 0; i < a.size(); ++i) {
        m = std::max(m, std::abs(a[i] - b[i]) /
                            (1.0 + std::abs(b[i])));
    }
    return m;
}

std::vector<double> reference_index_values(const std::string& file) {
    std::vector<std::string> names;
    std::vector<double> values;
    nodmodel::csv::read_index_name_value(kRef + "/" + file, names, values);
    return values;
}

}  // namespace

TEST_CASE("Full simulation reaches the MATLAB steady state") {
    const nodmodel::Vmax vmax = nodmodel::vmaxvalues();

    nodmodel::State x0{};
    x0.fill(28.89);

    const nodmodel::SimulationResult sim =
        nodmodel::nodrunSimulation(vmax, 20000.0, x0);

    INFO("steps=" << sim.steps << " nfe=" << sim.function_evals);

    SECTION("steady-state concentrations") {
        const std::vector<double> ref = reference_index_values("sim_Xss.csv");
        const std::vector<double> got(sim.x.begin(), sim.x.end());
        REQUIRE(combined_error(got, ref) < 1e-7);
    }

    SECTION("steady-state fluxes") {
        const std::vector<double> ref =
            reference_index_values("sim_FLUXss.csv");
        const std::vector<double> got(sim.flux.begin(), sim.flux.end());
        REQUIRE(combined_error(got, ref) < 1e-7);
    }

    SECTION("nitrogen fixation efficiency") {
        const std::vector<double> ref = reference_index_values("sim_gcgn.csv");
        const double g = nodmodel::gcgn(sim.flux);
        REQUIRE(std::abs(g - ref.at(0)) / (1.0 + std::abs(ref.at(0))) < 1e-7);
    }
}
