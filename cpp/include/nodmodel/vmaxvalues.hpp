#pragma once

#include <array>
#include <cstddef>

/**
 * @file vmaxvalues.hpp
 * @brief Maximal reaction rates (Vmax) of the determinate nodule model.
 */

namespace nodmodel {

/**
 * @brief Maximal reaction rates for every reaction in the model (mM/s).
 *
 * Field names match the MATLAB `Vmaxvalues()` struct; each member is the
 * maximal rate of the reaction with the same name. Use vmax_values() to get
 * the members in a fixed, nameable order.
 */
struct Vmax {
    double HKI;
    double PGI;
    double PFK;
    double FBP;
    double FBA;
    double TPI;
    double GDH;
    double PGK;
    double GPM;
    double ENO;
    double PYK;
    double PDH;
    double ZWF;
    double PGL;
    double GND;
    double RPI;
    double RPE;
    double TKT1;
    double TKT2;
    double TAL;
    double PEPC;
    double MDH;
    double GLT;
    double ACN1;
    double ACN2;
    double ICD;
    double LPD;
    double SK;
    double SDH;
    double FUMA;
    double MALOut;
    double SUCOut;
    double FUMOut;
    double ICL;
    double MALS;
    double ToNH4;
    double GS;
    double GOGAT;
    double GD;
    double ALTSS;
    double AGT;
    double ATS;
    double PGDH;
    double newPSTS;
    double SHMT;
    double MTHFR;
    double MTHFD;
    double GLYDC;
    double PRS;
    double PRAT;
    double GARS;
    double GARTF;
    double FGAMS;
    double AIRS;
    double CAIRS;
    double SS;
    double ADSL;
    double AICARTF;
    double IMPCH;
    double IMPDH;
    double NT;
    double PNP;
    double XOR;
    double UOD;
    double HIUHS;
    double OHCUD;
    double ALTNOut;
};

inline constexpr std::size_t kNumVmax = 67;

/**
 * @brief Return the representative Vmax set used by the model.
 * @return A fully populated Vmax struct (mM/s).
 */
Vmax vmaxvalues();

/**
 * @brief Field names of Vmax, in vmax_values() order.
 * @return Reference to the fixed array of `kNumVmax` names.
 */
const std::array<const char*, kNumVmax>& vmax_names();

/**
 * @brief Flatten a Vmax struct into a fixed-order array.
 * @param vmax Struct to flatten.
 * @return Values ordered exactly like vmax_names().
 */
std::array<double, kNumVmax> vmax_values(const Vmax& vmax);

}  // namespace nodmodel
