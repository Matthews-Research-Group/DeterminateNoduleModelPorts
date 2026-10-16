#!/usr/bin/env python3
"""Generate C++ struct headers and field accessors from MATLAB reference CSVs.

The Vmax and Params structs mirror the MATLAB structs produced by
Vmaxvalues() and kineticparams(Vmax). Field names and ordering are taken
directly from cpp/tests/reference/vmax.csv and params.csv so the C++ types
cannot drift from the MATLAB source.

Besides the struct definitions this emits name/value accessor functions,
which stand in for the struct reflection MATLAB gets for free (used by the
tests to compare every field against the reference CSVs).
"""
import csv
import pathlib

HERE = pathlib.Path(__file__).resolve().parent
CPP = HERE.parent
REF = CPP / "tests" / "reference"
INC = CPP / "include" / "nodmodel"
SRC = CPP / "src"
PY_SRC = CPP.parent / "python" / "src"


def read_names(path):
    names = []
    with open(path, newline="") as f:
        for row in csv.reader(f):
            if row:
                names.append(row[0])
    return names


def write_vmax_header(names):
    lines = [
        "#pragma once",
        "",
        "#include <array>",
        "#include <cstddef>",
        "",
        "namespace nodmodel {",
        "",
        "// Representative Vmax values (mM/s), mirroring MATLAB Vmaxvalues().",
        "struct Vmax {",
    ]
    lines += [f"    double {n};" for n in names]
    lines += [
        "};",
        "",
        f"inline constexpr std::size_t kNumVmax = {len(names)};",
        "",
        "Vmax vmaxvalues();",
        "",
        "const std::array<const char*, kNumVmax>& vmax_names();",
        "std::array<double, kNumVmax> vmax_values(const Vmax& vmax);",
        "",
        "}  // namespace nodmodel",
        "",
    ]
    (INC / "vmaxvalues.hpp").write_text("\n".join(lines))


def write_params_header(names):
    lines = [
        "#pragma once",
        "",
        "#include <array>",
        "#include <cstddef>",
        "",
        "#include \"nodmodel/vmaxvalues.hpp\"",
        "",
        "namespace nodmodel {",
        "",
        "// Kinetic parameters, mirroring MATLAB kineticparams(Vmax).",
        "struct Params {",
    ]
    lines += [f"    double {n};" for n in names]
    lines += [
        "};",
        "",
        f"inline constexpr std::size_t kNumParams = {len(names)};",
        "",
        "Params kineticparams(const Vmax& vmax);",
        "",
        "const std::array<const char*, kNumParams>& param_names();",
        "std::array<double, kNumParams> param_values(const Params& params);",
        "",
        "}  // namespace nodmodel",
        "",
    ]
    (INC / "kineticparams.hpp").write_text("\n".join(lines))


def array_literal(names, expr):
    lines = ["        "]
    width = 0
    for i, n in enumerate(names):
        item = expr(n)
        line_len = len(item) + 2
        if width + line_len > 76:
            lines.append("        ")
            width = 0
        lines[-1] += f"{item}, "
        width += line_len
    lines[-1] = lines[-1].rstrip(", ")
    return "\n".join(lines)


def read_index_names(path):
    names = []
    with open(path, newline="") as f:
        for row in csv.reader(f):
            if row:
                names.append(row[1])
    return names


def write_accessors(vmax_names_, param_names_):
    metab = read_index_names(REF / "stateA.csv")
    react = read_index_names(REF / "fluxA.csv")
    lines = [
        '#include "nodmodel/kineticparams.hpp"',
        '#include "nodmodel/nodmodel.hpp"',
        '#include "nodmodel/vmaxvalues.hpp"',
        "",
        "namespace nodmodel {",
        "",
        "const std::array<const char*, kNumVmax>& vmax_names() {",
        "    static const std::array<const char*, kNumVmax> names = {",
        array_literal(vmax_names_, lambda n: f'"{n}"'),
        "    };",
        "    return names;",
        "}",
        "",
        "std::array<double, kNumVmax> vmax_values(const Vmax& v) {",
        "    return {",
        array_literal(vmax_names_, lambda n: f"v.{n}"),
        "    };",
        "}",
        "",
        "const std::array<const char*, kNumParams>& param_names() {",
        "    static const std::array<const char*, kNumParams> names = {",
        array_literal(param_names_, lambda n: f'"{n}"'),
        "    };",
        "    return names;",
        "}",
        "",
        "std::array<double, kNumParams> param_values(const Params& p) {",
        "    return {",
        array_literal(param_names_, lambda n: f"p.{n}"),
        "    };",
        "}",
        "",
        "const std::array<const char*, kNumMetabolites>& metabolite_names() {",
        "    static const std::array<const char*, kNumMetabolites> names = {",
        array_literal(metab, lambda n: f'"{n}"'),
        "    };",
        "    return names;",
        "}",
        "",
        "const std::array<const char*, kNumFlux>& reaction_names() {",
        "    static const std::array<const char*, kNumFlux> names = {",
        array_literal(react, lambda n: f'"{n}"'),
        "    };",
        "    return names;",
        "}",
        "",
        "}  // namespace nodmodel",
        "",
    ]
    (SRC / "struct_accessors.cpp").write_text("\n".join(lines))


def macro_list(macro_name, names, per_line=8):
    lines = [f"#define {macro_name}(F) \\"]
    for i in range(0, len(names), per_line):
        chunk = names[i:i + per_line]
        body = " ".join(f"F({n})" for n in chunk)
        suffix = " \\" if i + per_line < len(names) else ""
        lines.append(f"    {body}{suffix}")
    return lines


def write_python_fields(vmax_names_, param_names_):
    """Emit field-list macros used by the Boost.Python bindings.

    C++ has no reflection, so the field names are enumerated once here and
    reused by python/src/bindings.cpp to define one property per struct field.
    """
    PY_SRC.mkdir(parents=True, exist_ok=True)
    lines = [
        "// Generated by cpp/tools/gen_structs.py -- do not edit.",
        "",
    ]
    lines += macro_list("NODMODEL_VMAX_FIELDS", vmax_names_)
    lines.append("")
    lines += macro_list("NODMODEL_PARAM_FIELDS", param_names_)
    lines.append("")
    (PY_SRC / "struct_fields.inc").write_text("\n".join(lines))


if __name__ == "__main__":
    vn = read_names(REF / "vmax.csv")
    pn = read_names(REF / "params.csv")
    write_vmax_header(vn)
    write_params_header(pn)
    write_accessors(vn, pn)
    write_python_fields(vn, pn)
    print(
        "wrote headers, struct_accessors.cpp and struct_fields.inc "
        f"({len(vn)} vmax, {len(pn)} params)"
    )
