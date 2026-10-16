#include "nodmodel/rxns.hpp"

#include "nodmodel/funs12.hpp"

namespace nodmodel {
namespace rxns {

using funs12::Function_for_1sub_ternary;
using funs12::Function_for_2sub_pingpong;
using funs12::Function_for_Den;
using funs12::Function_for_Revers1;
using funs12::Function_for_Revers12;
using funs12::Function_for_Revers21;
using funs12::Function_for_Revers22;
using funs12::Function_for_TKT1;
using funs12::Function_for_TKT2;

// Glycolysis
double HKI(const Params& p, double GLC, double G6P) {
    return Function_for_Revers1(GLC, G6P, p.HKI_Vmax, p.HKI_KmGLC, p.HKI_KmG6P,
                                p.HKI_Keq);
}

double PGI(const Params& p, double G6P, double F6P) {
    return Function_for_Revers1(G6P, F6P, p.PGI_Vmax, p.PGI_KmG6P, p.PGI_KmF6P,
                                p.PGI_Keq);
}

double PFK(const Params& p, double F6P) {
    return Function_for_1sub_ternary(F6P, p.PFK_KmF6P, p.PFK_Vmax);
}

double FBP(const Params& p, double FDP) {
    return Function_for_1sub_ternary(FDP, p.FBP_KmFDP, p.FBP_Vmax);
}

double FBA(const Params& p, double FDP, double GAP, double DAP) {
    return Function_for_Revers12(FDP, GAP, DAP, p.FBA_Vmax, p.FBA_KmFDP,
                                 p.FBA_KmGAP, p.FBA_KmDAP, p.FBA_Keq);
}

double TPI(const Params& p, double DAP, double GAP, double PGA3, double PEP) {
    return (p.TPI_Vmax * DAP) * (DAP - GAP / p.TPI_Keq) / (p.TPI_KmDAP) /
           (1 + GAP / p.TPI_KmGAP + DAP / p.TPI_KmDAP + PGA3 / p.TPI_Ki3PG +
            PEP / p.TPI_KiPEP);
}

double GDH(const Params& p, double GAP, double BPG) {
    return Function_for_Revers1(GAP, BPG, p.GDH_Vmax, p.GDH_KmGAP, p.GDH_KmBPG,
                                p.GDH_Keq);
}

double PGK(const Params& p, double BPG, double PGA3) {
    return Function_for_Revers1(BPG, PGA3, p.PGK_Vmax, p.PGK_KmBPG,
                                p.PGK_KmPGA3, p.PGK_Keq);
}

double GPM(const Params& p, double PGA3, double PGA2) {
    return Function_for_Revers1(PGA3, PGA2, p.GPM_Vmax, p.GPM_KmPGA3,
                                p.GPM_KmPGA2, p.GPM_Keq);
}

double ENO(const Params& p, double PGA2, double PEP) {
    return Function_for_Revers1(PGA2, PEP, p.ENO_Vmax, p.ENO_KmPGA2,
                                p.ENO_KmPEP, p.ENO_Keq);
}

double PYK(const Params& p, double PEP) {
    return Function_for_1sub_ternary(PEP, p.PYK_KmPEP, p.PYK_Vmax);
}

double PDH(const Params& p, double PYR) {
    double PDH_KmPYR_new = p.PDH_KmPYR * (1 + PYR / p.PDH_KiPYR);
    return Function_for_1sub_ternary(PYR, PDH_KmPYR_new, p.PDH_Vmax);
}

// PP pathway
double ZWF(const Params& p, double G6P, double GL6P) {
    return (p.ZWF_Vmax) * (G6P - GL6P / p.ZWF_Keq) / (p.ZWF_KdG6P) /
           (1 + G6P / p.ZWF_KdG6P + GL6P / p.ZWF_KdGL6P);
}

double PGL(const Params& p, double GL6P, double PGN, double G6P) {
    return (p.PGL_Vmax) * (GL6P - PGN / p.PGL_Keq) / (p.PGL_KmGL6P) /
           (1 + GL6P / p.PGL_KmGL6P + PGN / p.PGL_KmPGN + G6P / p.PGL_KiG6P);
}

double GND(const Params& p, double PGN, double RB5P) {
    return p.GND_Vmax * (PGN - RB5P / p.GND_Keq) / (p.GND_KmPGN) /
           (1 + PGN / p.GND_KmPGN + RB5P / p.GND_KdRB5P);
}

double RPE(const Params& p, double X5P, double RB5P) {
    return Function_for_Revers1(X5P, RB5P, p.RPE_Vmax, p.RPE_KmX5P,
                                p.RPE_KmRB5P, p.RPE_Keq);
}

double RPI(const Params& p, double RB5P, double R5P, double E4P, double GAP,
           double PGA3, double PGN) {
    return (p.RPI_Vmax / (1 + PGN / p.RPI_KiR5P_InhPGN)) *
           (RB5P - R5P / p.RPI_Keq) /
           (p.RPI_KmRB5P * (1 + E4P / p.RPI_KiRB5P_inhE4P)) /
           (1 + RB5P / (p.RPI_KmRB5P * (1 + E4P / p.RPI_KiRB5P_inhE4P)) +
            R5P / (p.RPI_KmR5P *
                   (1 + E4P / p.RPI_KiR5P_inhE4P + GAP / p.RPI_KiR5P_inhGAP +
                    PGA3 / p.RPI_KiR5P_inhPGA3)));
}

double TAL(const Params& p, double F6P, double E4P, double S7P, double GAP) {
    return Function_for_Revers22(F6P, E4P, S7P, GAP, p.TAL_Vmax, p.TAL_KmF6P,
                                 p.TAL_KmE4P, p.TAL_KmS7P, p.TAL_KmGAP,
                                 p.TAL_Keq);
}

double TKT1(const Params& p, double GAP, double F6P, double S7P, double X5P,
            double E4P, double R5P) {
    double Den = Function_for_Den(GAP, F6P, S7P, X5P, E4P, R5P, p.TKT1_KmGAP,
                                  p.TKT1_KmF6P, p.TKT2_KmS7P, p.TKT2_KmGAP,
                                  p.TKT2_KmP5P, p.TKT1_KmP5P);
    return Function_for_TKT1(F6P, GAP, E4P, X5P, p.TKT1_Vmax, p.TKT1_Keq,
                             p.TKT2_KmP5P, p.TKT1_KmP5P, Den);
}

double TKT2(const Params& p, double GAP, double F6P, double S7P, double X5P,
            double E4P, double R5P) {
    double Den = Function_for_Den(GAP, F6P, S7P, X5P, E4P, R5P, p.TKT1_KmGAP,
                                  p.TKT1_KmF6P, p.TKT2_KmS7P, p.TKT2_KmGAP,
                                  p.TKT2_KmP5P, p.TKT1_KmP5P);
    return Function_for_TKT2(S7P, GAP, R5P, X5P, p.TKT2_Vmax, p.TKT2_Keq,
                             p.TKT2_KmP5P, p.TKT1_KmP5P, Den);
}

// Anaplerotic reactions
double PEPC(const Params& p, double PEP, double MAL) {
    double PEPC_KmPEP_new = p.PEPC_KmPEP * (1 + (MAL / p.PEPC_KiMAL));
    return p.PEPC_Vmax * PEP / (PEP + PEPC_KmPEP_new);
}

// TCA cycle
double GLT(const Params& p, double ACCOA, double OAA, double CIT, double AKG) {
    double GLT_KmOAA_new =
        p.GLT_KmOAA *
        (1 + OAA / p.GLT_KiOAA_inhOAA + AKG / p.GLT_KiOAA_inh2kg);
    return Function_for_Revers21(ACCOA, OAA, CIT, p.GLT_Vmax, p.GLT_KmACCOA,
                                 GLT_KmOAA_new, p.GLT_KmCIT, p.GLT_Keq);
}

double ACN1(const Params& p, double CIT, double ACO) {
    return Function_for_Revers1(CIT, ACO, p.ACN1_Vmax, p.ACN1_KmCIT,
                                p.ACN1_KmACO, p.ACN1_Keq);
}

double ACN2(const Params& p, double ACO, double ICIT) {
    return Function_for_Revers1(ACO, ICIT, p.ACN2_Vmax, p.ACN2_KmACO,
                                p.ACN2_KmICIT, p.ACN2_Keq);
}

double ICD(const Params& p, double ICIT, double AKG) {
    double ICD_KmAKG_new = p.ICD_KmAKG * (1 + ICIT / p.ICD_Ki2kg_inhICIT);
    return Function_for_Revers1(ICIT, AKG, p.ICD_Vmax, p.ICD_KmICIT,
                                ICD_KmAKG_new, p.ICD_Keq);
}

double LPD(const Params& p, double AKG) {
    return Function_for_1sub_ternary(AKG, p.LPD_KmAKG, p.LPD_Vmax);
}

double SK(const Params& p, double SUCCOA) {
    return Function_for_1sub_ternary(SUCCOA, p.SK_KmSUCCOA, p.SK_Vmax);
}

double SDH(const Params& p, double SUC, double FUM, double OAA) {
    double SDH_KmSUC_new = p.SDH_KmSUC * (1 + OAA / p.SDH_KiSUC_inhOAA);
    return Function_for_Revers1(SUC, FUM, p.SDH_Vmax, SDH_KmSUC_new,
                                p.SDH_KmFUM, p.SDH_Keq);
}

double FUMA(const Params& p, double FUM, double MAL, double PEP, double PYR,
            double CIT, double AKG, double OAA) {
    double FUMA_KmFUM_new =
        p.FUMA_KmFUM *
        (1 + PEP / p.KiFUM_inhPEP + PYR / p.KiFUM_inhPYR +
         CIT / p.KiFUM_inhCIT + AKG / p.KiFUM_inhAkg + OAA / p.KiFUM_inhOAA);
    return Function_for_Revers1(FUM, MAL, p.FUMA_Vmax, FUMA_KmFUM_new,
                                p.FUMA_KmMAL, p.FUMA_Keq);
}

double MDH(const Params& p, double OAA, double MAL) {
    return Function_for_Revers1(OAA, MAL, p.MDH_Vmax, p.MDH_KmOAA,
                                p.MDH_KmMAL, p.MDH_Keq);
}

// Glyoxylate shunt
double ICL(const Params& p, double ICIT) {
    return Function_for_1sub_ternary(ICIT, p.ICL_KmICIT, p.ICL_Vmax);
}

double MALS(const Params& p, double ACCOA, double GLX, double MAL, double PYR,
            double OAA) {
    double MALS_KmGLX_new =
        p.MALS_KmGLX *
        (1 + PYR / p.MALS_KiGLX_inhPYR + OAA / p.MALS_KiGLX_inhOAA);
    return Function_for_Revers21(ACCOA, GLX, MAL, p.MALS_Vmax, p.MALS_KmACCOA,
                                 MALS_KmGLX_new, p.MALS_KmMAL, p.MALS_Keq);
}

// GS/GOGAT
double GD(const Params& p, double GLU, double AKG, double NH4) {
    double GD_KmAKG_new = p.GD_KmAKG * (1 + GLU / p.GD_Ki_2kg_inhGLU);
    return Function_for_Revers12(GLU, AKG, NH4, p.GD_Vmax, p.GD_KmGLU,
                                 GD_KmAKG_new, p.GD_KmNH4, p.GD_Keq);
}

double GOGAT(const Params& p, double GLN, double AKG, double GLU, double OAA,
             double ASP) {
    return p.GOGAT_Vmax * GLN * AKG /
           (p.GOGAT_KmAKG *
                (1 + (GLU / p.GOGAT_KiAKG_inhGLU) +
                 (OAA / p.GOGAT_KiAKG_inhOAA) + (ASP / p.GOGAT_KiAKG_inhASP)) *
                GLN +
            p.GOGAT_KmGLN * AKG + GLN * AKG);
}

double GS(const Params& p, double GLU, double NH4, double GLN, double ALN,
          double GLY) {
    double GS_Vmaxnew =
        p.GS_Vmax / (1 + GLN / p.GS_Ki_GLU_inhGLN + GLN / p.GS_Ki_NH4_inhGLN);
    double GS_KmGLNnew =
        p.GS_KmGLN * (1 + ALN / p.GS_Ki_GLN_InhALN + GLY / p.GS_Ki_GLN_InhGLY);
    return Function_for_Revers21(GLU, NH4, GLN, GS_Vmaxnew, p.GS_KmGLU,
                                 p.GS_KmNH4, GS_KmGLNnew, p.GS_Keq);
}

// de novo Purine synthesis
double PRS(const Params& p, double R5P, double PRPP) {
    double PRS_KmR5P_new = p.PRS_KmR5P * (1 + PRPP / p.PRS_KisR5P_inhPRPP);
    double PRS_R5P_new = R5P * (1 + PRPP / p.PRS_KiiR5P_inhPRPP);
    return Function_for_Revers1(PRS_R5P_new, PRPP, p.PRS_Vmax, PRS_KmR5P_new,
                                p.PRS_KmPRPP, p.PRS_Keq);
}

double PRAT(const Params& p, double PRPP, double GLN, double PRA, double GLU,
            double NH4, double IMP) {
    double PRAT_KmPRPP_new = p.PRAT_KmPRPP * (1 + IMP / p.PRAT_KiPRPP_inhIMP);
    double PRAT_KmGLN_new =
        p.PRAT_KmGLN * (1 + NH4 / p.PRAT_KiGLN_inhNH4 + GLU / p.PRAT_KiGLN_inhGLU);
    return Function_for_Revers22(PRPP, GLN, PRA, GLU, p.PRAT_Vmax,
                                 PRAT_KmPRPP_new, PRAT_KmGLN_new, p.PRAT_KmPRA,
                                 p.PRAT_KmGLU, p.PRAT_Keq);
}

double GARS(const Params& p, double PRA, double GLY, double GAR) {
    return Function_for_Revers21(PRA, GLY, GAR, p.GARS_Vmax, p.GARS_KmPRA,
                                 p.GARS_KmGLY, p.GARS_KmGAR, p.GARS_Keq);
}

double GARTF(const Params& p, double GAR, double CHOTHF, double THF) {
    double GARTF_KmCHOTHFnew =
        p.GARTF_KmCHOTHF * (1 + THF / p.GARTF_CHOTHF_inhTHF);
    return Function_for_2sub_pingpong(GAR, CHOTHF, p.GARTF_Vmax, p.GARTF_KmGAR,
                                      GARTF_KmCHOTHFnew);
}

double FGAMS(const Params& p, double FGAR, double GLN, double GLU) {
    double FGAMS_KmFGAR_new =
        p.FGAMS_KmFGAR * (1 + GLU / p.FGAMS_KisFGAR_inhGLU);
    double FGAR_new = FGAR * (1 + GLU / p.FGAMS_KiiFGAR_inhGLU);
    double FGAMS_KmGLN_new = p.FGAMS_KmGLN * (1 + GLU / p.FGAMS_KiGLN_inhGLU);
    return Function_for_2sub_pingpong(FGAR_new, GLN, p.FGAMS_Vmax,
                                      FGAMS_KmFGAR_new, FGAMS_KmGLN_new);
}

double AIRS(const Params& p, double FGAM) {
    return Function_for_1sub_ternary(FGAM, p.AIRS_KmFGAM, p.AIRS_Vmax);
}

double CAIRS(const Params& p, double AIR) {
    return Function_for_1sub_ternary(AIR, p.CAIRS_KmAIR, p.CAIRS_Vmax);
}

double SS(const Params& p, double CAIR, double ASP) {
    return Function_for_2sub_pingpong(CAIR, ASP, p.SS_Vmax, p.SS_KmCAIR,
                                      p.SS_KmASP);
}

double ADSL(const Params& p, double SAICAR, double FUM, double AICAR) {
    return Function_for_Revers12(SAICAR, FUM, AICAR, p.ADSL_Vmax,
                                 p.ADSL_KmSAICAR, p.ADSL_KmFUM,
                                 p.ADSL_KmAICAR, p.ADSL_Keq);
}

double AICARTF(const Params& p, double AICAR, double CHOTHF) {
    return Function_for_2sub_pingpong(AICAR, CHOTHF, p.AICARTF_Vmax,
                                      p.AICARTF_KmAICAR, p.AICARTF_KmCHOTHF);
}

double IMPCH(const Params& p, double FAICAR, double IMP) {
    return Function_for_Revers1(FAICAR, IMP, p.IMPCH_Vmax, p.IMPCH_KmFAICAR,
                                p.IMPCH_KmIMP, p.IMPCH_Keq);
}

double IMPDH(const Params& p, double IMP) {
    return Function_for_1sub_ternary(IMP, p.IMPDH_KmIMP, p.IMPDH_Vmax);
}

double NT(const Params& p, double XMP) {
    return Function_for_1sub_ternary(XMP, p.NT_KmXMP, p.NT_Vmax);
}

double PNP(const Params& p, double XAO) {
    return Function_for_1sub_ternary(XAO, p.PNP_KmXao, p.PNP_Vmax);
}

double XOR(const Params& p, double XAN, double URATE) {
    double XOR_KmXAN_new = p.XOR_KmXan * (1 + URATE / p.XOR_KiXAN_inhUrate);
    return Function_for_1sub_ternary(XAN, XOR_KmXAN_new, p.XOR_Vmax);
}

double UOD(const Params& p, double URATE, double XAN) {
    double UOD_KmURATE_new = p.UOD_KmURATE * (1 + XAN / p.UOD_Ki_Urate_inhXAN);
    return Function_for_1sub_ternary(URATE, UOD_KmURATE_new, p.UOD_Vmax);
}

double HIUHS(const Params& p, double HIUH) {
    return Function_for_1sub_ternary(HIUH, p.HIUHS_KmHIUH, p.HIUHS_Vmax);
}

double OHCUD(const Params& p, double OHCU) {
    return Function_for_1sub_ternary(OHCU, p.OHCUD_KmOHCU, p.OHCUD_Vmax);
}

// Aspartate metabolism
double ATS(const Params& p, double OAA, double GLU, double ASP, double AKG) {
    double ATS_KmASPnew = p.ATS_KmASP * (1 + GLU / p.ATS_KiASP_inhGLU);
    double ATS_KmAKGnew = p.ATS_KmAKG * (1 + OAA / p.ATS_KiAKG_inhOAA);
    double ATS_KmOAAnew = p.ATS_KmOAA * (1 + OAA / p.ATS_KiOAA_inhOAA);
    return Function_for_Revers22(OAA, GLU, ASP, AKG, p.ATS_Vmax, ATS_KmOAAnew,
                                 p.ATS_KmGLU, ATS_KmASPnew, ATS_KmAKGnew,
                                 p.ATS_Keq);
}

// Alanine metabolism
double ALTSS(const Params& p, double PYR, double GLU, double ALN, double AKG) {
    return Function_for_Revers22(PYR, GLU, ALN, AKG, p.ALTSS_Vmax,
                                 p.ALTSS_KmPYR, p.ALTSS_KmGLU, p.ALTSS_KmALN,
                                 p.ALTSS_KmAKG, p.ALTSS_Keq);
}

// Glycine and serine
double PGDH(const Params& p, double PGA3, double PHP3) {
    return Function_for_Revers1(PGA3, PHP3, p.PGDH_Vmax, p.PGDH_Km3PG,
                                p.PGDH_Km3PHP, p.PGDH_Keq);
}

double newPSTS(const Params& p, double PHP3, double GLU, double SRN,
               double AKG) {
    return Function_for_Revers22(PHP3, GLU, SRN, AKG, p.PSTS_Vmax,
                                 p.PSTS_Km3PHP, p.PSTS_KmGLU, p.PSTS_KmSerine,
                                 p.PSTS_KmAKG, p.PSTS_Keq);
}

double SHMT(const Params& p, double SRN, double THF, double GLY,
            double CH2THF) {
    double SHMT_KmSerine_new = p.SHMT_KmSerine * (1 + GLY / p.SHMT_KiSRN_inhGLY);
    double SHMT_Vmax_new =
        p.SHMT_Vmax / (1 + CH2THF / p.SHMT_KiTHF_inhCH2THF);
    return Function_for_Revers22(SRN, THF, GLY, CH2THF, SHMT_Vmax_new,
                                 SHMT_KmSerine_new, p.SHMT_KmTHF, p.SHMT_KmGLY,
                                 p.SHMT_KmCH2THF, p.SHMT_Keq);
}

double MTHFR(const Params& p, double CH2THF) {
    double MTHFR_KmCH2THF_new =
        p.MTHFR_KmCH2THF * (1 + CH2THF / p.MTHFR_KiCH2THF);
    return Function_for_1sub_ternary(CH2THF, MTHFR_KmCH2THF_new, p.MTHFR_Vmax);
}

double MTHFD(const Params& p, double CHTHF) {
    return Function_for_1sub_ternary(CHTHF, p.MTHFD_KmCHTHF, p.MTHFD_Vmax);
}

double GLYDC(const Params& p, double GLY, double THF) {
    return Function_for_2sub_pingpong(GLY, THF, p.GLYDC_Vmax, p.GLYDC_KmGLY,
                                      p.GLYDC_KmTHF);
}

double AGT(const Params& p, double ALN, double GLX, double PYR, double GLY) {
    double AGT_KmALN_new = p.AGT_KmALN * (1 + PYR / p.AGT_KiALN_inhPYR_Kii);
    double ALN_new = ALN * (1 + PYR / p.AGT_KiALN_inhPYR_Kis);
    double AGT_KmGLX_new = p.AGT_KmGLX * (1 + PYR / p.AGT_KiGLX_inhPYR);
    return Function_for_Revers22(ALN_new, GLX, PYR, GLY, p.AGT_Vmax,
                                 AGT_KmALN_new, AGT_KmGLX_new, p.AGT_KmPYR,
                                 p.AGT_KmGLY, p.AGT_Keq);
}

// Metabolite transfer
double ALTNOut(const Params& p, double ALTN) {
    return Function_for_1sub_ternary(ALTN, p.ALTNOut_Km, p.ALTNOut_Vmax);
}

double MALOut(const Params& p, double MAL) {
    return Function_for_1sub_ternary(MAL, p.SourceMAL_KmMAL, p.SourceMAL_Vmax);
}

double SUCOut(const Params& p, double SUC) {
    return Function_for_1sub_ternary(SUC, p.SourceSUC_KmSUC, p.SourceSUC_Vmax);
}

double FUMOut(const Params& p, double FUM) {
    return Function_for_1sub_ternary(FUM, p.SourceFUM_KmFUM, p.SourceFUM_Vmax);
}

}  // namespace rxns
}  // namespace nodmodel
