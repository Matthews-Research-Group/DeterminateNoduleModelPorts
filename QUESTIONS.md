# Open Questions


# Answered questions

- Check that new repos should be under Matthews-Research-Group Yes
- How do you envision running the simulations in the future? Mostly steady state, maybe some parameter sweeps
- Do you want to be able to get a time series of metabolites over the course of the simulation? Yes
- Should Vmax/kinentic parameters/state be read from a file? Currently kinetic parameters are updated from array of Vmax, but will other parameters be updated as well? Yes
- Should parameter exploration be part of the C++/Python libraries? (Currently include solvers for the ODE equations, but parameter exploration is left as a use case) Yes
- Will additional metabolites be added in the future? How flexible should the interface be? Probably not
- Will you want to run different simulations with different sets of metabolites? Probably not
- How will the model fit into BioCro? FBA? What would the inputs/outputs be (e.g. Vmax values as input, Nitrogen fixation efficiency/rate as output)? glucose concentration, allantonalt, MAL out, ratio of C/N bacteria to nodule
  - Input parameters to start that BioCro may not change
  - List of output parameters that won't be passed to BioCro
- Will this model be combined with a gene regulator network model at some point like ePhotosynthesis? No
- Are there any additional test cases that should be included as part of the test? (e.g Would it be useful to reproduce the figures from the paper using the C++/Python code as a sanity check? One/two figures in particular since the full run would be difficult?) - Figure 1, Figure S2
   - Current tests
     - Check that results from C++/Python versions match results produced by MATLAB for initial & constrained sampling
     - Check steady state reached for default values
     - Check that values (concentrations, fluxes) are within expected ranges
     - Test that final values from MATLAB/C++/Python for Vmax in data/alldata.mat
- There is currently no LICENSE file, please select a license -> MPI
- Should the C++/Python packages be split into separate repos or merged into the MATLAB repo? Yes to split from Megan, No from Rourou
- Should the C++/Python packages be published to PyPI/conda-forge? Yes
- Should parameters be dynamically gettable/settable? Yes
