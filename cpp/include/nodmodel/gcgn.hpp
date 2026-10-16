#pragma once

#include "nodmodel/nodmodel.hpp"

namespace nodmodel {

// Nitrogen fixation efficiency gC/gN, mirroring MATLAB gcgn.m.
double gcgn(const Flux& v);

}  // namespace nodmodel
