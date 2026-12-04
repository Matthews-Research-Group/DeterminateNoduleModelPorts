# Change Log
All notable changes to this project will be documented in this file.
This project adheres to [Semantic Versioning](http://semver.org/).

<!-- insertion marker -->

## 1.0.0 - 2026-12-03

Initial release of the C++ and Python ports of DeterminateNoduleModel.

### Features

- C++ port of the MATLAB code in cpp as CMake project using GSL solver and Catch2 tests
- Python port of the MATLAB code via a Boost.Python C++ extension using the C++ port core. Built via sckit-build-core and CMake
- Ported Vmax/Params structs and accessors, funs12, rxns, nodModel_Flux/nodModel_ODE, gcgn, simulation
- C++ package is discoverable via find_package on install

### Documentation

- Documentation generated via sphinx/doxygen
- GHA workflow to build and deploy documentation

### Testing

- C++/Python tests verify Vmax, params, fluxes, ODEs and the steady-state simulation all match the MATLAB reference via the CSVs produced by MATLAB (cpp/tools/generate_reference.m)
- gen_structs.py emits python/src/struct_fields.inc so the wrapped fields cannot drift from the MATLAB reference
- C++ consumer test to verify the installed package can be located via find_package

### Miscellaneous Tasks

- githooks to enforce changelog format for use with git-cliff to produce CHANGELOG.md
- Add CI workflows for the C++ and Python test suites and upload JUnit results
- pixi environments/tasks for running tests and performing devops tasks (e.g. setting up hooks, managing submodule, building docs)
- MATLAB model repo as a submodule (currently recursive to cpp branch)
- Joint conda recipe in conda.recipe for C++ and Python packages with pixi task ``build-conda`` to build it and GHA workflow to test this
