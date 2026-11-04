"""Tests for the Boost.Python bindings against the MATLAB reference CSVs.

The reference files are the same ones used by the C++ test suite
(``cpp/tests/reference``), produced by ``cpp/tools/generate_reference.m``.
"""
import csv
import math
from pathlib import Path

import pytest

import determinate_nodule_model as km

REFERENCE = Path(__file__).resolve().parents[2] / "cpp" / "tests" / "reference"

STATE_A = [28.89] * km.kNumMetabolites


def state_b():
    return [
        28.89 * (1 + 0.1 * math.sin(i + 1)) for i in range(km.kNumMetabolites)
    ]


def read_name_value(filename):
    out = {}
    with open(REFERENCE / filename, newline="") as f:
        for row in csv.reader(f):
            if row:
                out[row[0]] = float(row[1])
    return out


def read_index_name_value(filename):
    names, values = [], []
    with open(REFERENCE / filename, newline="") as f:
        for row in csv.reader(f):
            if row:
                names.append(row[1])
                values.append(float(row[2]))
    return names, values


def read_last_value(filename):
    with open(REFERENCE / filename, newline="") as f:
        row = next(csv.reader(f))
    return float(row[-1])


def combined_error(actual, expected):
    assert len(actual) == len(expected)
    return max(
        abs(a - e) / (1.0 + abs(e)) for a, e in zip(actual, expected)
    )


def test_dimensionality():
    assert km.kNumMetabolites == 60
    assert km.kNumFlux == 68
    assert km.kNumVmax == 67
    assert km.kNumParams == 320
    assert len(km.metabolite_names()) == 60
    assert len(km.reaction_names()) == 68
    assert len(km.vmax_names()) == 67
    assert len(km.param_names()) == 320
    assert km.metabolite_names()[0] == "GLC"
    assert km.reaction_names()[0] == "HKI"


def test_vmaxmatches_reference():
    vmax = km.vmaxvalues()
    ref = read_name_value("vmax.csv")
    assert set(km.vmax_names()) == set(ref)
    for name, expected in ref.items():
        assert getattr(vmax, name) == pytest.approx(expected, abs=1e-12)


def test_vmax_to_dict():
    vmax = km.vmaxvalues()
    d = vmax.to_dict()
    assert list(d.keys()) == list(km.vmax_names())
    assert all(abs(a - b) < 1e-12 for a, b in zip(d.values(), vmax.values()))


def test_params_match_reference():
    vmax = km.vmaxvalues()
    params = km.kineticparams(vmax)
    ref = read_name_value("params.csv")
    assert list(km.param_names()) == list(ref.keys())
    for name, expected in ref.items():
        assert getattr(params, name) == pytest.approx(expected, rel=1e-9)


def test_params_to_dict():
    params = km.kineticparams(km.vmaxvalues())
    d = params.to_dict()
    assert list(d.keys()) == list(km.param_names())
    for name in ("constant_CoA", "HKI_Vmax", "PFK_Vmax"):
        assert d[name] == getattr(params, name)


def test_flux_matches_reference():
    vmax = km.vmaxvalues()
    for filename, state in (("fluxA.csv", STATE_A), ("fluxB.csv", state_b())):
        _, ref = read_index_name_value(filename)
        got = km.nodModel_Flux(0.0, state, vmax)
        assert len(got) == km.kNumFlux
        assert max(abs(a - e) for a, e in zip(got, ref)) < 1e-8


def test_ode_matches_reference():
    vmax = km.vmaxvalues()
    for filename, state in (("odeA.csv", STATE_A), ("odeB.csv", state_b())):
        _, ref = read_index_name_value(filename)
        got = km.nodModel_ODE(0.0, state, vmax)
        assert len(got) == km.kNumMetabolites
        assert max(abs(a - e) for a, e in zip(got, ref)) < 1e-8


def test_wrong_state_length_rejected():
    vmax = km.vmaxvalues()
    with pytest.raises(Exception):
        km.nodModel_ODE(0.0, [28.89] * 10, vmax)


def test_simulation_matches_reference():
    sim = km.nodrunSimulation(km.vmaxvalues(), 20000.0, STATE_A)

    _, xss = read_index_name_value("sim_Xss.csv")
    _, fluxss = read_index_name_value("sim_FLUXss.csv")
    gcgn_ref = read_last_value("sim_gcgn.csv")

    assert sim.steps > 0
    assert sim.function_evals > 0
    assert combined_error(sim.x, xss) < 1e-7
    assert combined_error(sim.flux, fluxss) < 1e-7

    g = km.gcgn(sim.flux)
    assert abs(g - gcgn_ref) / (1.0 + abs(gcgn_ref)) < 1e-7


def test_simulation_accepts_keyword_tolerances():
    sim = km.nodrunSimulation(
        km.vmaxvalues(), 20000.0, STATE_A, rel_tol=1e-8, abs_tol=1e-8
    )
    _, xss = read_index_name_value("sim_Xss.csv")
    assert combined_error(sim.x, xss) < 1e-7
