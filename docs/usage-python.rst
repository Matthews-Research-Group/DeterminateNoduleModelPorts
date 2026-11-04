Using the Python package
========================

.. code-block:: python

   import determinate_nodule_model as dnm

   vmax = dnm.vmaxvalues()
   params = dnm.kineticparams(vmax)

   state = [28.89] * dnm.kNumMetabolites
   flux = dnm.nodModel_Flux(0.0, state, vmax)
   dxdt = dnm.nodModel_ODE(0.0, state, vmax)

   sim = dnm.nodrunSimulation(vmax, 20000.0, state)
   print("gC/gN =", dnm.gcgn(sim.flux))
   print("steps =", sim.steps, "RHS evaluations =", sim.function_evals)

The public API mirrors the C++ names:

* :func:`determinate_nodule_model.vmaxvalues` returns a
  :class:`determinate_nodule_model.Vmax`.
* :func:`determinate_nodule_model.kineticparams` returns a
  :class:`determinate_nodule_model.Params`.
* :func:`determinate_nodule_model.nodModel_Flux` and
  :func:`determinate_nodule_model.nodModel_ODE` accept a length-60 sequence
  and return a ``list`` of floats.
* :func:`determinate_nodule_model.nodrunSimulation` returns a
  :class:`determinate_nodule_model.SimulationResult`.
* :func:`determinate_nodule_model.gcgn` returns the ``gC/gN`` ratio.

Working with the parameter structs
----------------------------------

``Vmax`` and ``Params`` expose their fields as attributes and also offer
name-ordered access:

.. code-block:: python

   vmax.HKI                      # attribute access
   vmax.to_dict()["HKI"]         # dict keyed by name
   vmax.keys(), vmax.values()    # parallel name/value lists

   params.PGI_KmG6P
   params.to_dict()["TKT1_Keq"]

Names are available without an instance through
:func:`determinate_nodule_model.metabolite_names`,
:func:`determinate_nodule_model.reaction_names`,
:func:`determinate_nodule_model.vmax_names` and
:func:`determinate_nodule_model.param_names`.

Integrator tolerances
---------------------

``nodrunSimulation`` accepts optional ``rel_tol`` and ``abs_tol`` keyword
arguments (default ``1e-6``):

.. code-block:: python

   sim = dnm.nodrunSimulation(vmax, 20000.0, state,
                              rel_tol=1e-8, abs_tol=1e-8)
