Using the C++ package
======================

A minimal program that integrates the model from a uniform initial state and
prints the steady-state nitrogen-fixation efficiency:

.. code-block:: cpp

   #include <array>
   #include <iostream>

   #include <nodmodel/gcgn.hpp>
   #include <nodmodel/nodmodel.hpp>
   #include <nodmodel/simulation.hpp>

   int main() {
       const nodmodel::Vmax vmax = nodmodel::vmaxvalues();

       nodmodel::State x0{};
       x0.fill(28.89);

       const nodmodel::SimulationResult sim =
           nodmodel::nodrunSimulation(vmax, 20000.0, x0);

       std::cout << "gC/gN = " << nodmodel::gcgn(sim.flux) << "\n";
   }

Link it against the exported target after installing the package:

.. code-block:: cmake

   find_package(determinate_nodule_model REQUIRED)
   add_executable(example main.cpp)
   target_link_libraries(example PRIVATE determinate_nodule_model::nodmodel)

Evaluating individual terms
---------------------------

* ``nodmodel::vmaxvalues()`` returns the representative Vmax struct.
* ``nodmodel::kineticparams(vmax)`` derives all :cpp:struct:`nodmodel::Params`.
* ``nodmodel::nodModel_Flux(t, x, vmax)`` evaluates all 68 reaction fluxes.
* ``nodmodel::nodModel_ODE(t, x, vmax)`` evaluates ``dx/dt``.
* ``nodmodel::gcgn(flux)`` returns the carbon-per-nitrogen ratio.

The state and flux vectors are ``std::array`` types of fixed size, with entry
order given by ``metabolite_names()`` and ``reaction_names()``.

Command-line tool
-----------------

``pixi run -e cpp run`` builds and runs ``nodmodel_run`` from ``cpp/build``.
After installation the executable is available as ``nodmodel_run`` in the
install prefix's ``bin`` directory.

.. code-block:: text

   nodmodel_run [--t-end T] [--out-dir DIR] [--rel-tol R] [--abs-tol A]

The tool integrates from the baseline initial condition (all metabolites at
28.89) and writes ``xss.csv``, ``fluxss.csv`` and ``gcgn.csv`` into
``--out-dir`` (the current directory by default).
