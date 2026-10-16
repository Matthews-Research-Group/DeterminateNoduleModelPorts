#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

#include "nodmodel/csv.hpp"
#include "nodmodel/gcgn.hpp"
#include "nodmodel/nodmodel.hpp"
#include "nodmodel/simulation.hpp"
#include "nodmodel/vmaxvalues.hpp"

namespace {

void usage(const char* prog) {
    std::cerr << "usage: " << prog
              << " [--t-end T] [--out-dir DIR] [--rel-tol R] [--abs-tol A]\n"
              << "  integrates the nodule kinetic model from the baseline\n"
              << "  initial condition (all metabolites = 28.89) and writes\n"
              << "  <out-dir>/xss.csv, <out-dir>/fluxss.csv, <out-dir>/gcgn.csv\n";
}

}  // namespace

int main(int argc, char** argv) {
    double t_end = 20000.0;
    double rel_tol = 1e-6;
    double abs_tol = 1e-6;
    std::string out_dir = ".";

    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        auto next = [&]() -> std::string {
            if (i + 1 >= argc) {
                usage(argv[0]);
                std::exit(2);
            }
            return argv[++i];
        };
        if (arg == "--t-end") {
            t_end = std::stod(next());
        } else if (arg == "--out-dir") {
            out_dir = next();
        } else if (arg == "--rel-tol") {
            rel_tol = std::stod(next());
        } else if (arg == "--abs-tol") {
            abs_tol = std::stod(next());
        } else if (arg == "-h" || arg == "--help") {
            usage(argv[0]);
            return 0;
        } else {
            std::cerr << "unknown argument: " << arg << "\n";
            usage(argv[0]);
            return 2;
        }
    }

    const nodmodel::Vmax vmax = nodmodel::vmaxvalues();

    nodmodel::State x0{};
    x0.fill(28.89);

    std::cerr << "integrating to t=" << t_end << " ...\n";
    const nodmodel::SimulationResult sim =
        nodmodel::nodrunSimulation(vmax, t_end, x0, rel_tol, abs_tol);

    const auto& x_names = nodmodel::metabolite_names();
    const auto& f_names = nodmodel::reaction_names();

    std::vector<std::string> xn(x_names.begin(), x_names.end());
    std::vector<std::string> fn(f_names.begin(), f_names.end());
    std::vector<double> xv(sim.x.begin(), sim.x.end());
    std::vector<double> fv(sim.flux.begin(), sim.flux.end());

    nodmodel::csv::write_name_value(out_dir + "/xss.csv", xn, xv);
    nodmodel::csv::write_name_value(out_dir + "/fluxss.csv", fn, fv);

    const double g = nodmodel::gcgn(sim.flux);
    std::vector<std::string> gn{"gcgn"};
    nodmodel::csv::write_name_value(out_dir + "/gcgn.csv", gn, {g});

    std::cerr << "steps=" << sim.steps << " nfe=" << sim.function_evals
              << " gcgn=" << g << "\n";
    return 0;
}
