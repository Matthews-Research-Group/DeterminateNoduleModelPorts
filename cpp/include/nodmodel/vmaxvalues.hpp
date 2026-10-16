#pragma once

#include <array>
#include <cstddef>

namespace nodmodel {

// Representative Vmax values (mM/s), mirroring MATLAB Vmaxvalues().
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

Vmax vmaxvalues();

const std::array<const char*, kNumVmax>& vmax_names();
std::array<double, kNumVmax> vmax_values(const Vmax& vmax);

}  // namespace nodmodel
