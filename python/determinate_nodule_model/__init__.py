"""Python bindings for the determinate nodule kinetic model.

This package wraps the C++ package in ``cpp/`` (itself a port of the MATLAB
``kineticmodel/`` package) using Boost.Python.  The compiled extension is
``determinate_nodule_model._core``.

Typical use:

    import determinate_nodule_model as dnm

    vmax = dnm.vmaxvalues()
    params = dnm.kineticparams(vmax)
    flux = dnm.nodModel_Flux(0.0, [28.89] * dnm.kNumMetabolites, vmax)

    sim = dnm.nodrunSimulation(vmax, 20000.0, [28.89] * dnm.kNumMetabolites)
    print(sim.x[-1], dnm.gcgn(sim.flux))
"""

try:
    from ._core import (
        Params,
        SimulationResult,
        Vmax,
        gcgn,
        kineticparams,
        metabolite_names,
        nodModel_Flux,
        nodModel_ODE,
        nodrunSimulation,
        param_names,
        reaction_names,
        vmax_names,
        vmaxvalues,
        kNumFlux,
        kNumMetabolites,
        kNumParams,
        kNumVmax,
    )
except ImportError as exc:  # pragma: no cover - build-time guidance
    raise ImportError(
        "determinate_nodule_model._core is not built. Install the package "
        "with `pip install ./python` (or `pixi run python-install`)."
    ) from exc

__all__ = [
    "Params",
    "SimulationResult",
    "Vmax",
    "gcgn",
    "kineticparams",
    "metabolite_names",
    "nodModel_Flux",
    "nodModel_ODE",
    "nodrunSimulation",
    "param_names",
    "reaction_names",
    "vmax_names",
    "vmaxvalues",
    "kNumFlux",
    "kNumMetabolites",
    "kNumParams",
    "kNumVmax",
]

__version__ = "0.1.0"
