C++ API
=======

All types live in the ``nodmodel`` namespace; headers are installed under
``include/nodmodel`` and included as ``<nodmodel/...>``.

Vmax values
-----------

.. doxygenstruct:: nodmodel::Vmax
   :members:

.. doxygenfunction:: nodmodel::vmaxvalues
.. doxygenfunction:: nodmodel::vmax_names
.. doxygenfunction:: nodmodel::vmax_values

Kinetic parameters
------------------

.. doxygenstruct:: nodmodel::Params
   :members:

.. doxygenfunction:: nodmodel::kineticparams
.. doxygenfunction:: nodmodel::param_names
.. doxygenfunction:: nodmodel::param_values

Model interface
---------------

.. doxygenfunction:: nodmodel::nodModel_Flux
.. doxygenfunction:: nodmodel::nodModel_ODE
.. doxygenfunction:: nodmodel::metabolite_names
.. doxygenfunction:: nodmodel::reaction_names

Simulation
----------

.. doxygenstruct:: nodmodel::SimulationResult
   :members:

.. doxygenfunction:: nodmodel::nodrunSimulation

Nitrogen-fixation efficiency
----------------------------

.. doxygenfunction:: nodmodel::gcgn

Reaction rate laws
------------------

.. doxygennamespace:: nodmodel::rxns

Generic rate laws
-----------------

.. doxygennamespace:: nodmodel::funs12

CSV helpers
-----------

.. doxygennamespace:: nodmodel::csv
