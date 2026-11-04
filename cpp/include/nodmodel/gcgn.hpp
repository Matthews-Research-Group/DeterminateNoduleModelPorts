#pragma once

#include "nodmodel/nodmodel.hpp"

/**
 * @file gcgn.hpp
 * @brief Nitrogen-fixation efficiency of the nodule model.
 */

namespace nodmodel {

/**
 * @brief Nitrogen-fixation efficiency gC/gN.
 *
 * Computes the ratio of carbon consumed to nitrogen fixed from a flux vector,
 * mirroring MATLAB `gcgn.m`. When called on the flux of a completed
 * simulation this is the headline efficiency reported in the paper.
 *
 * @param v Reaction flux vector (mM/s), size kNumFlux.
 * @return Carbon-per-nitrogen ratio (gC/gN).
 */
double gcgn(const Flux& v);

}  // namespace nodmodel
