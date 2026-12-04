# Change Log
The following are the notable changes made to the [MATLAB Determinate nodule kinetic model](https://github.com/Matthews-Research-Group/DeterminateNoduleModel) repository.

<!-- insertion marker -->

## 1.0.1 - 2026-12-03

### Features

- Extract the gcgn fitness function from nodModel_Run.m into kineticmodel/gcgn.m so it is reusable (reproduce scripts call gcgn). Done to increase modularity and allow testing for comparison against C++/Python ports

### Testing

- MATLAB integration and regression tests for the kinetic model (tests/test_kineticmodel) including 19 tests covering:
  - SteadyStateTest: default ODE run reaches steady state, concentrations stay non-negative, N-fixation/ALTN-export fluxes are in range.
  - FluxConsistencyTest: mass balance (dx/dt ~ 0), all fluxes finite.
  - IntegrationTest: reproduces the Figure 8 control run from
    matlab/reproduce/Main_figures.m (rebuilds Vmax from alldata.mat's newVmax_stats_table) and checks gCgN/Nfix; plus a perturbation check.
  - GcgnTest: verifies the gC/gN fitness helper.
  - BatchSamplingTest: regresses against reference fixtures captured from a single LHS batch of explore_params_initial.m and explore_params.m; re-runs stored parameter vectors and checks Xss/Slope/FLUXss match.
- Test framework, runnable via `matlab -batch run_tests`, that is run as part of the .github/workflows/matlab-tests.yml GHA workflow.
- Add tests/test_kineticmodel/data/generate_batch_data.m, a single-process harness that mirrors the sampling logic (rng(42), lhsdesign_loguniform, ranges, shared-TKT handling) to produce initial_sampling_batch.mat and constrained_sampling_batch.mat fixtures. convergence (max|dx/dt| < 4e-6) holds for ~0.1% of random draws, so the batch fixtures store the first successful batch samples with their converged flag; the tests verify exact reproducibility either way.
- Updated error tolerances for BatchSamplingTest to be less strict to allow for differences between operating systems

### Documentation

- Updated README with a link to the C++/Python ports repository

