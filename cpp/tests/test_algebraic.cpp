#include <cmath>
#include <string>
#include <vector>

#include <catch2/catch_test_macros.hpp>

#include "nodmodel/csv.hpp"
#include "nodmodel/kineticparams.hpp"
#include "nodmodel/nodmodel.hpp"
#include "nodmodel/vmaxvalues.hpp"

#include <algorithm>

namespace {

const std::string kRef = REFERENCE_DIR;

double max_abs_diff(const std::vector<double>& a,
                    const std::vector<double>& b) {
    REQUIRE(a.size() == b.size());
    double m = 0.0;
    for (std::size_t i = 0; i < a.size(); ++i) {
        m = std::max(m, std::abs(a[i] - b[i]));
    }
    return m;
}

double max_rel_diff(const std::vector<double>& a,
                    const std::vector<double>& b) {
    REQUIRE(a.size() == b.size());
    double m = 0.0;
    for (std::size_t i = 0; i < a.size(); ++i) {
        const double denom = std::max(std::abs(b[i]), 1e-30);
        m = std::max(m, std::abs(a[i] - b[i]) / denom);
    }
    return m;
}

std::vector<double> reference_values(const std::string& file) {
    const auto pairs = nodmodel::csv::read_name_value(kRef + "/" + file);
    std::vector<double> v;
    v.reserve(pairs.size());
    for (const auto& kv : pairs) {
        v.push_back(kv.second);
    }
    return v;
}

std::vector<double> reference_index_values(const std::string& file) {
    std::vector<std::string> names;
    std::vector<double> values;
    nodmodel::csv::read_index_name_value(kRef + "/" + file, names, values);
    return values;
}

nodmodel::State state_a() {
    nodmodel::State x{};
    x.fill(28.89);
    return x;
}

nodmodel::State state_b() {
    nodmodel::State x{};
    for (std::size_t i = 0; i < nodmodel::kNumMetabolites; ++i) {
        x[i] = 28.89 * (1 + 0.1 * std::sin(static_cast<double>(i + 1)));
    }
    return x;
}

}  // namespace

TEST_CASE("Vmaxvalues match MATLAB") {
    const nodmodel::Vmax vmax = nodmodel::vmaxvalues();
    const auto values = nodmodel::vmax_values(vmax);
    const std::vector<double> ref = reference_values("vmax.csv");
    REQUIRE(max_abs_diff(std::vector<double>(values.begin(), values.end()),
                         ref) < 1e-12);
}

TEST_CASE("kineticparams match MATLAB") {
    const nodmodel::Vmax vmax = nodmodel::vmaxvalues();
    const nodmodel::Params p = nodmodel::kineticparams(vmax);
    const auto values = nodmodel::param_values(p);
    const std::vector<double> ref = reference_values("params.csv");
    const std::vector<double> got(values.begin(), values.end());

    INFO("param names: " << [] {
        std::string s;
        for (const char* n : nodmodel::param_names()) {
            s += n;
            s += " ";
        }
        return s;
    }());

    REQUIRE(max_rel_diff(got, ref) < 1e-9);
}

TEST_CASE("nodModel_Flux matches MATLAB at fixed states") {
    const nodmodel::Vmax vmax = nodmodel::vmaxvalues();

    SECTION("state A") {
        const nodmodel::Flux flux = nodmodel::nodModel_Flux(0.0, state_a(), vmax);
        const std::vector<double> ref = reference_index_values("fluxA.csv");
        REQUIRE(max_abs_diff(std::vector<double>(flux.begin(), flux.end()),
                             ref) < 1e-8);
    }

    SECTION("state B") {
        const nodmodel::Flux flux = nodmodel::nodModel_Flux(0.0, state_b(), vmax);
        const std::vector<double> ref = reference_index_values("fluxB.csv");
        REQUIRE(max_abs_diff(std::vector<double>(flux.begin(), flux.end()),
                             ref) < 1e-8);
    }
}

TEST_CASE("nodModel_ODE matches MATLAB at fixed states") {
    const nodmodel::Vmax vmax = nodmodel::vmaxvalues();

    SECTION("state A") {
        const nodmodel::State dx = nodmodel::nodModel_ODE(0.0, state_a(), vmax);
        const std::vector<double> ref = reference_index_values("odeA.csv");
        REQUIRE(max_abs_diff(std::vector<double>(dx.begin(), dx.end()), ref) <
                1e-8);
    }

    SECTION("state B") {
        const nodmodel::State dx = nodmodel::nodModel_ODE(0.0, state_b(), vmax);
        const std::vector<double> ref = reference_index_values("odeB.csv");
        REQUIRE(max_abs_diff(std::vector<double>(dx.begin(), dx.end()), ref) <
                1e-8);
    }
}
