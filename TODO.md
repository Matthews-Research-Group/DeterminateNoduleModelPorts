For MATLAB release

- Ask for admin permissions on DeterminateNoduleModel repository
- Fix tests on cpp
- Add tests for creating Figure 1, Figure S2
- Synchronize tests from cpp to matlab-only-packaging
  - Add tests/run_matlab_tests.sh and tests/run_tests.m
- Split C++/Python into separate repository under Matthews-Research-Group
  - Add new git remote for new repo
  - Pull in changes from cpp branch to main on new repo
  - Only publish docs from main
  - Verify tests
  - Update run_tests.m to use submodule or add it to MATLAB repo?
- Add link to README in MATLAB repo to the C++/Python repo
- PR to add changes with notes:
    - MIT LICENSE that attributes copyright to paper authors and email for Rourou Ji
    - MATLAB unit, answer, and integration tests
    - Github Actions Workflow for CI of added tests on Linux, OSX, & Windows
- Finish setting up Zenodo for repo (need admin permissions on repos to add zenodo archive)
- Create release
- Update cpp .gitmodules with URL of original MATLAB repo

C++/Python Features

- Add setter/getter by string for Vmax, kinetic params, state
- Update contributors in pixi & docs
- Run parameter sweep/exploration
- Output time series
- Read parameters from file
- Interface for BioCro/FBA
  - glucose concentration, allantonalt, MAL out, ratio of C/N bacteria to nodule
  - Input parameters to start that BioCro may not change
  - List of output parameters that won't be passed to BioCro

C++/Python DevOps

- Verify documentation
- Add conda recipe, enable pixi build-conda task, add GHA workflow to build conda recipe
- Update pyproject.toml with documentation link and changelog
- Set up Zenodo
- Create release
- Publish to PyPI
- Publish to conda-forge