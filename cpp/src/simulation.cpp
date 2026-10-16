#include "nodmodel/simulation.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>

#include <gsl/gsl_errno.h>
#include <gsl/gsl_matrix.h>
#include <gsl/gsl_odeiv2.h>

namespace nodmodel {
namespace {

struct Context {
    const Vmax* vmax;
    long evals = 0;
};

int func(double t, const double y[], double f[], void* params) {
    Context* ctx = static_cast<Context*>(params);
    ++ctx->evals;
    State x{};
    std::copy(y, y + kNumMetabolites, x.begin());
    const State dx = nodModel_ODE(t, x, *ctx->vmax);
    std::copy(dx.begin(), dx.end(), f);
    return GSL_SUCCESS;
}

int jac(double t, const double y[], double* dfdy, double dfdt[], void* params) {
    Context* ctx = static_cast<Context*>(params);
    State y0{};
    std::copy(y, y + kNumMetabolites, y0.begin());
    const State f0 = nodModel_ODE(t, y0, *ctx->vmax);

    for (std::size_t j = 0; j < kNumMetabolites; ++j) {
        State yp = y0;
        const double h =
            std::sqrt(std::numeric_limits<double>::epsilon()) *
            std::max(std::abs(y0[j]), 1.0);
        yp[j] += h;
        const State fp = nodModel_ODE(t, yp, *ctx->vmax);
        for (std::size_t i = 0; i < kNumMetabolites; ++i) {
            dfdy[i * kNumMetabolites + j] = (fp[i] - f0[i]) / h;
        }
    }
    std::fill(dfdt, dfdt + kNumMetabolites, 0.0);
    return GSL_SUCCESS;
}

}  // namespace

SimulationResult nodrunSimulation(const Vmax& vmax, double t_end,
                                  const State& x0, double rel_tol,
                                  double abs_tol) {
    Context ctx{&vmax};
    gsl_odeiv2_system sys = {func, jac, kNumMetabolites, &ctx};

    gsl_odeiv2_driver* driver = gsl_odeiv2_driver_alloc_y_new(
        &sys, gsl_odeiv2_step_msbdf, 1e-3, rel_tol, abs_tol);

    double t = 0.0;
    State x = x0;
    const int status = gsl_odeiv2_driver_apply(driver, &t, t_end, x.data());

    SimulationResult result;
    result.steps = static_cast<long>(driver->n);
    result.function_evals = ctx.evals;
    gsl_odeiv2_driver_free(driver);

    if (status != GSL_SUCCESS) {
        result.t = t;
        return result;
    }

    result.t = t;
    result.x = x;
    result.flux = nodModel_Flux(t_end, x, vmax);
    return result;
}

}  // namespace nodmodel
