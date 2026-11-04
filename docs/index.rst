determinate_nodule_model
========================

A kinetic model of the determinate nodule, provided as a C++ library and a
Python extension built from the same core. The original MATLAB reference
implementation lives in the ``kineticmodel/`` directory and is the source of
truth for all rate laws and parameters.

The model state has 60 metabolite concentrations and 68 reaction fluxes; the
headline output is the nitrogen-fixation efficiency ``gC/gN`` returned by
``nodmodel::gcgn`` (C++) or ``determinate_nodule_model.gcgn`` (Python).

.. toctree::
   :maxdepth: 2
   :caption: User guide

   installation
   usage-cpp
   usage-python

.. toctree::
   :maxdepth: 2
   :caption: API reference

   api-cpp
   api-python

Indices and tables
------------------

* :ref:`genindex`
* :ref:`search`
