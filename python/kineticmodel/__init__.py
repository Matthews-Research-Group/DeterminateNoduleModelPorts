"""Python bindings for the determinate nodule kinetic model.

This package wraps the C++ port in ``cpp/`` (itself a port of the MATLAB
``kineticmodel/`` package) using Boost.Python.  The compiled extension is
``kineticmodel._kineticmodel``.

Typical use:

    import kineticmodel as km

    vmax = km.vmaxvalues()
    params = km.kineticparams(vmax)
    flux = km.nodModel_Flux(0.0, [28.89] * km.kNumMetabolites, vmax)

    sim = km.nodrunSimulation(vmax, 20000.0, [28.89] * km.kNumMetabolites)
    print(sim.x[-1], km.gcgn(sim.flux))
"""

try:
    from ._kineticmodel import (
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
        "kineticmodel._kineticmodel is not built. Run `pixi run python-build` "
        "from the repository root, then retry."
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
