Installation
============

The repository contains two installable packages built from the same C++ core:

* the C++ library **determinate_nodule_model** (``cpp/``), which exports the
  CMake package ``determinate_nodule_model`` and the target
  ``determinate_nodule_model::nodmodel``;
* the Python extension **determinate_nodule_model** (``python/``), a
  Boost.Python module importable as ``determinate_nodule_model``.

The original MATLAB implementation is in ``kineticmodel/`` and is used as the
reference for the ported code.

Prerequisites
-------------

The easiest way to get every dependency (CMake, Ninja, a C++ compiler, GSL,
Boost.Python, Python, Doxygen and Sphinx) is `pixi <https://pixi.sh>`_:

.. code-block:: console

   git clone https://github.com/Matthews-Research-Group/DeterminateNoduleModelPorts.git
   cd DeterminateNoduleModelPorts
   pixi install


Installing the C++ package
--------------------------

Build the library, the ``nodmodel_run`` command-line tool and the test suite:

.. code-block:: console

   pixi run -e cpp build-cpp
   pixi run -e cpp test-cpp

Install into a local prefix and consume it from another CMake project:

.. code-block:: console

   pixi run -e cpp install-cpp --prefix cpp/install

.. code-block:: cmake

   find_package(determinate_nodule_model REQUIRED)
   target_link_libraries(my_app PRIVATE determinate_nodule_model::nodmodel)

Configure the consuming project with
``-DCMAKE_PREFIX_PATH=/path/to/DeterminateNoduleModelPorts/cpp/install``. The
``pixi run -e cpp test-cpp-consumer`` task performs exactly this check
automatically.

The only transitive dependency is GSL, which the installed package config
looks up with ``find_dependency(GSL)``.

Installing the Python package
-----------------------------

Install the extension into the current environment with pip (scikit-build-core
drives CMake, so Boost.Python, GSL, CMake and Ninja must be available):

.. code-block:: console

   pixi run -e python install-python

Equivalently, from an environment that already provides those dependencies:

.. code-block:: console

   pip install .

Verify the import:

.. code-block:: console

   python -c "import determinate_nodule_model as dnm; print(dnm.__version__)"

Run the Python test suite with:

.. code-block:: console

   pixi run -e python test-python


Building this documentation
---------------------------

.. code-block:: console

   pixi run -e docs docs

The HTML output is written to ``docs/_build/html``. The task regenerates the
Doxygen XML and then runs Sphinx, which combines the C++ API (via Breathe) and
the Python API (via autodoc).
