#pragma once

#include "nodmodel/kineticparams.hpp"

/**
 * @file rxns.hpp
 * @brief Reaction rate laws used by the nodule model.
 */

namespace nodmodel {
namespace rxns {

/**
 * @brief Reaction rate laws, mirroring MATLAB `rxns.m`.
 *
 * Only the reactions referenced by nodModel_Flux are ported. `rxns.m` also
 * defines a number of reactions (PGM, PCK, PDC, ALDH, ACS, SSADH, GABAPT1,
 * GABAPT2, GG, ASNS, ASNA, ASPA, PSPH, PATF, GLYDH, PGAP, AMTF) that are not
 * used by the model and reference kinetic parameters which `kineticparams.m`
 * never defines, so they are omitted here.
 *
 * Every function takes the kinetic parameters as its first argument and the
 * relevant metabolite concentrations afterwards, and returns a flux (mM/s).
 */

/// @name Glycolysis
/// @{
double HKI(const Params& p, double GLC, double G6P);
double PGI(const Params& p, double G6P, double F6P);
double PFK(const Params& p, double F6P);
double FBP(const Params& p, double FDP);
double FBA(const Params& p, double FDP, double GAP, double DAP);
double TPI(const Params& p, double DAP, double GAP, double PGA3, double PEP);
double GDH(const Params& p, double GAP, double BPG);
double PGK(const Params& p, double BPG, double PGA3);
double GPM(const Params& p, double PGA3, double PGA2);
double ENO(const Params& p, double PGA2, double PEP);
double PYK(const Params& p, double PEP);
double PDH(const Params& p, double PYR);
/// @}

/// @name Pentose phosphate pathway
/// @{
double ZWF(const Params& p, double G6P, double GL6P);
double PGL(const Params& p, double GL6P, double PGN, double G6P);
double GND(const Params& p, double PGN, double RB5P);
double RPE(const Params& p, double X5P, double RB5P);
double RPI(const Params& p, double RB5P, double R5P, double E4P, double GAP,
           double PGA3, double PGN);
double TAL(const Params& p, double F6P, double E4P, double S7P, double GAP);
double TKT1(const Params& p, double GAP, double F6P, double S7P, double X5P,
            double E4P, double R5P);
double TKT2(const Params& p, double GAP, double F6P, double S7P, double X5P,
            double E4P, double R5P);
/// @}

/// @name Anaplerotic reactions
/// @{
double PEPC(const Params& p, double PEP, double MAL);
/// @}

/// @name TCA cycle
/// @{
double GLT(const Params& p, double ACCOA, double OAA, double CIT, double AKG);
double ACN1(const Params& p, double CIT, double ACO);
double ACN2(const Params& p, double ACO, double ICIT);
double ICD(const Params& p, double ICIT, double AKG);
double LPD(const Params& p, double AKG);
double SK(const Params& p, double SUCCOA);
double SDH(const Params& p, double SUC, double FUM, double OAA);
double FUMA(const Params& p, double FUM, double MAL, double PEP, double PYR,
            double CIT, double AKG, double OAA);
double MDH(const Params& p, double OAA, double MAL);
/// @}

/// @name Glyoxylate shunt
/// @{
double ICL(const Params& p, double ICIT);
double MALS(const Params& p, double ACCOA, double GLX, double MAL, double PYR,
            double OAA);
/// @}

/// @name GS/GOGAT nitrogen assimilation
/// @{
double GD(const Params& p, double GLU, double AKG, double NH4);
double GOGAT(const Params& p, double GLN, double AKG, double GLU, double OAA,
             double ASP);
double GS(const Params& p, double GLU, double NH4, double GLN, double ALN,
          double GLY);
/// @}

/// @name De novo purine synthesis
/// @{
double PRS(const Params& p, double R5P, double PRPP);
double PRAT(const Params& p, double PRPP, double GLN, double PRA, double GLU,
            double NH4, double IMP);
double GARS(const Params& p, double PRA, double GLY, double GAR);
double GARTF(const Params& p, double GAR, double CHOTHF, double THF);
double FGAMS(const Params& p, double FGAR, double GLN, double GLU);
double AIRS(const Params& p, double FGAM);
double CAIRS(const Params& p, double AIR);
double SS(const Params& p, double CAIR, double ASP);
double ADSL(const Params& p, double SAICAR, double FUM, double AICAR);
double AICARTF(const Params& p, double AICAR, double CHOTHF);
double IMPCH(const Params& p, double FAICAR, double IMP);
double IMPDH(const Params& p, double IMP);
double NT(const Params& p, double XMP);
double PNP(const Params& p, double XAO);
double XOR(const Params& p, double XAN, double URATE);
double UOD(const Params& p, double URATE, double XAN);
double HIUHS(const Params& p, double HIUH);
double OHCUD(const Params& p, double OHCU);
/// @}

/// @name Aspartate metabolism
/// @{
double ATS(const Params& p, double OAA, double GLU, double ASP, double AKG);
/// @}

/// @name Alanine metabolism
/// @{
double ALTSS(const Params& p, double PYR, double GLU, double ALN, double AKG);
/// @}

/// @name Glycine and serine metabolism
/// @{
double PGDH(const Params& p, double PGA3, double PHP3);
double newPSTS(const Params& p, double PHP3, double GLU, double SRN, double AKG);
double SHMT(const Params& p, double SRN, double THF, double GLY, double CH2THF);
double MTHFR(const Params& p, double CH2THF);
double MTHFD(const Params& p, double CHTHF);
double GLYDC(const Params& p, double GLY, double THF);
double AGT(const Params& p, double ALN, double GLX, double PYR, double GLY);
/// @}

/// @name Metabolite transfer
/// @{
double ALTNOut(const Params& p, double ALTN);
double MALOut(const Params& p, double MAL);
double SUCOut(const Params& p, double SUC);
double FUMOut(const Params& p, double FUM);
/// @}

}  // namespace rxns
}  // namespace nodmodel
