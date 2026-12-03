# Determinate nodule kinetic model C++/Python libraries

<!--intro-start-->

This GitHub repository contains C++/Python ports of the [MATLAB Determinate nodule kinetic model](https://github.com/Matthews-Research-Group/DeterminateNoduleModel) released for the following publication:

Rourou Ji, Joshua A.M. Kaste, Megan L. Matthews, [Kinetic model of a determinate legume root nodule reveals plant metabolic characteristics for more efficient nitrogen fixation symbiosis](https://www.sciencedirect.com/science/article/pii/S1096717626001485), Metabolic Engineering, Volume 99, 2027, 102553, ISSN 1096-7176, https://doi.org/10.1016/j.ymben.2026.102553.
   
Author: rourouj2@illinois.edu

---

<!--intro-end-->

## Contents
This repository includes two packages: a C++ package and a Python C++ extension package that wraps the C++ package.

**cpp**: Source code, cmake packaging, and tests for the C++ port of the model.
  
**python**: Source code, Python packaging, and tests for the Python port of the model created as a Python C++ extension built from the same core as the C++ port.
  
**matlab**: Git submodule pointing to the [repository](https://github.com/Matthews-Research-Group/DeterminateNoduleModel) containing the source code and tests for the original MATLAB model. This repository serves as the source of truth for all rate laws and parameters reproduced in the C++ and Python ports. This directory will only be populated if `--recurse-submodules` is passed when cloning this repository or if you run `git submodule update --init` within the repository after cloning without the `--recurse-submodules` option.

---

## Documentation
Additional documentation on the C++/Python ports can be found [here](https://Matthews-Research-Group.github.io/DeterminateNoduleModelPorts)

