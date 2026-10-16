#include "nodmodel/nodmodel.hpp"

#include "nodmodel/kineticparams.hpp"
#include "nodmodel/rxns.hpp"

namespace nodmodel {
namespace {

// Flux indices, following the assembly order of nodModel_Flux.m.
enum FluxIdx {
    f_HKI = 0, f_PGI, f_PFK, f_FBP, f_FBA, f_TPI, f_GDH, f_PGK, f_GPM, f_ENO,
    f_PYK, f_PDH,
    f_ZWF, f_PGL, f_GND, f_RPE, f_RPI, f_TKT1, f_TKT2, f_TAL,
    f_PRS, f_PEPC, f_MDH, f_MALOut, f_GLT, f_ACN1, f_ACN2, f_ICL, f_MALS,
    f_ICDH, f_LPD, f_SK, f_SUCOut, f_SDH, f_FUMOut, f_FUMA,
    f_ToNH4, f_GS, f_GOGAT, f_GD,
    f_PRAT, f_PGDH, f_PSTS, f_SHMT, f_GARS, f_GARTF, f_FGAMS,
    f_ALTSS, f_AGT, f_MTHFR, f_MTHFD, f_GLYDC,
    f_AIRS, f_CAIRS, f_SS, f_ATS, f_ADSL, f_AICARTF, f_IMPCH, f_IMPDH,
    f_GLYsink, f_NT, f_PNP, f_XOR, f_UOD, f_HIUHS, f_OHCUD, f_ALTNOut
};

}  // namespace

Flux nodModel_Flux(double /*t*/, const State& x, const Vmax& vmax) {
    const Params p = kineticparams(vmax);

    // metabolites
    const double GLC = x[0];
    const double G6P = x[1];
    const double F6P = x[2];
    const double FDP = x[3];
    const double GAP = x[4];
    const double DAP = x[5];
    const double BPG = x[6];
    const double PGA3 = x[7];
    const double PGA2 = x[8];
    const double PEP = x[9];
    const double PYR = x[10];
    // PP pathway
    const double GL6P = x[11];
    const double PGN = x[12];
    const double RB5P = x[13];
    const double R5P = x[14];
    const double X5P = x[15];
    const double E4P = x[16];
    const double S7P = x[17];
    // TCA cycle
    const double OAA = x[18];
    const double MAL = x[19];
    const double ACCOA = x[20];
    const double CIT = x[21];
    const double ACO = x[22];
    const double ICIT = x[23];
    const double AKG = x[24];
    const double GLX = x[25];
    const double SUCCOA = x[26];
    const double SUC = x[27];
    const double FUM = x[28];
    const double B = x[29];
    // GS/GOGAT
    const double NH4 = x[30];
    const double GLU = x[31];
    const double GLN = x[32];
    // Purine
    const double PRPP = x[33];
    // glycine and serine
    const double PHP3 = x[34];
    const double SRN = x[35];
    const double GLY = x[36];
    const double PRA = x[37];
    const double GAR = x[38];
    const double FGAR = x[39];
    const double ALN = x[40];
    const double THF = x[41];
    const double CH2THF = x[42];
    const double CHTHF = x[43];
    const double CHOTHF = x[44];
    const double FGAM = x[45];
    const double AIR = x[46];
    const double CAIR = x[47];
    const double ASP = x[48];
    const double SAICAR = x[49];
    const double AICAR = x[50];
    const double FAICAR = x[51];
    const double IMP = x[52];
    const double XMP = x[53];
    const double XAO = x[54];
    const double XAN = x[55];
    const double URATE = x[56];
    const double HIUH = x[57];
    const double OHCU = x[58];
    const double ALTN = x[59];

    Flux f{};

    // Metabolite transfer
    const double MALOut = rxns::MALOut(p, MAL);
    const double SUCOut = rxns::SUCOut(p, SUC);
    const double FUMOut = rxns::FUMOut(p, FUM);
    const double ToNH4 = p.ToNH4_Vmax * B / (p.ToNH4_KmB + B);

    // Glycolysis
    f[f_HKI] = rxns::HKI(p, GLC, G6P);
    f[f_PGI] = rxns::PGI(p, G6P, F6P);
    f[f_PFK] = rxns::PFK(p, F6P);
    f[f_FBP] = rxns::FBP(p, FDP);
    f[f_FBA] = rxns::FBA(p, FDP, GAP, DAP);
    f[f_TPI] = rxns::TPI(p, DAP, GAP, PGA3, PEP);
    f[f_GDH] = rxns::GDH(p, GAP, BPG);
    f[f_PGK] = rxns::PGK(p, BPG, PGA3);
    f[f_GPM] = rxns::GPM(p, PGA3, PGA2);
    f[f_ENO] = rxns::ENO(p, PGA2, PEP);
    f[f_PYK] = rxns::PYK(p, PEP);
    f[f_PDH] = rxns::PDH(p, PYR);

    // PP pathway
    f[f_ZWF] = rxns::ZWF(p, G6P, GL6P);
    f[f_PGL] = rxns::PGL(p, GL6P, PGN, G6P);
    f[f_GND] = rxns::GND(p, PGN, RB5P);
    f[f_RPE] = rxns::RPE(p, X5P, RB5P);
    f[f_RPI] = rxns::RPI(p, RB5P, R5P, E4P, GAP, PGA3, PGN);
    f[f_TKT1] = rxns::TKT1(p, GAP, F6P, S7P, X5P, E4P, R5P);
    f[f_TKT2] = rxns::TKT2(p, GAP, F6P, S7P, X5P, E4P, R5P);
    f[f_TAL] = rxns::TAL(p, F6P, E4P, S7P, GAP);

    // Anaplerotic reactions
    f[f_PEPC] = rxns::PEPC(p, PEP, MAL);

    // TCA cycle
    f[f_MDH] = rxns::MDH(p, OAA, MAL);
    f[f_GLT] = rxns::GLT(p, ACCOA, OAA, CIT, AKG);
    f[f_ACN1] = rxns::ACN1(p, CIT, ACO);
    f[f_ACN2] = rxns::ACN2(p, ACO, ICIT);
    f[f_ICDH] = rxns::ICD(p, ICIT, AKG);
    f[f_LPD] = rxns::LPD(p, AKG);
    f[f_SK] = rxns::SK(p, SUCCOA);
    f[f_FUMA] = rxns::FUMA(p, FUM, MAL, PEP, PYR, CIT, AKG, OAA);
    f[f_SDH] = rxns::SDH(p, SUC, FUM, OAA);

    f[f_ICL] = rxns::ICL(p, ICIT);
    f[f_MALS] = rxns::MALS(p, ACCOA, GLX, MAL, PYR, OAA);

    // GS/GOGAT
    f[f_GS] = rxns::GS(p, GLU, NH4, GLN, ALN, GLY);
    f[f_GOGAT] = rxns::GOGAT(p, GLN, AKG, GLU, OAA, ASP);
    f[f_GD] = rxns::GD(p, GLU, AKG, NH4);

    // Alanine metabolism
    f[f_ALTSS] = rxns::ALTSS(p, PYR, GLU, ALN, AKG);
    f[f_AGT] = rxns::AGT(p, ALN, GLX, PYR, GLY);

    // glycine and serine
    f[f_PGDH] = rxns::PGDH(p, PGA3, PHP3);
    f[f_PSTS] = rxns::newPSTS(p, PHP3, GLU, SRN, AKG);
    f[f_SHMT] = rxns::SHMT(p, SRN, THF, GLY, CH2THF);
    f[f_MTHFR] = rxns::MTHFR(p, CH2THF);
    f[f_MTHFD] = rxns::MTHFD(p, CHTHF);
    f[f_GLYDC] = rxns::GLYDC(p, GLY, THF);
    const double GLYsink = MALOut * (0.005 / 9.158);

    // de novo purine synthesis
    f[f_PRS] = rxns::PRS(p, R5P, PRPP);
    f[f_PRAT] = rxns::PRAT(p, PRPP, GLN, PRA, GLU, NH4, IMP);
    f[f_GARS] = rxns::GARS(p, PRA, GLY, GAR);
    f[f_GARTF] = rxns::GARTF(p, GAR, CHOTHF, THF);
    f[f_FGAMS] = rxns::FGAMS(p, FGAR, GLN, GLU);
    f[f_AIRS] = rxns::AIRS(p, FGAM);
    f[f_CAIRS] = rxns::CAIRS(p, AIR);
    f[f_SS] = rxns::SS(p, CAIR, ASP);
    f[f_ADSL] = rxns::ADSL(p, SAICAR, FUM, AICAR);
    f[f_AICARTF] = rxns::AICARTF(p, AICAR, CHOTHF);
    f[f_IMPCH] = rxns::IMPCH(p, FAICAR, IMP);
    f[f_IMPDH] = rxns::IMPDH(p, IMP);
    f[f_NT] = rxns::NT(p, XMP);
    f[f_PNP] = rxns::PNP(p, XAO);
    f[f_XOR] = rxns::XOR(p, XAN, URATE);
    f[f_UOD] = rxns::UOD(p, URATE, XAN);
    f[f_HIUHS] = rxns::HIUHS(p, HIUH);
    f[f_OHCUD] = rxns::OHCUD(p, OHCU);
    f[f_ALTNOut] = rxns::ALTNOut(p, ALTN);

    // Aspartate metabolism
    f[f_ATS] = rxns::ATS(p, OAA, GLU, ASP, AKG);

    f[f_MALOut] = MALOut;
    f[f_SUCOut] = SUCOut;
    f[f_FUMOut] = FUMOut;
    f[f_ToNH4] = ToNH4;
    f[f_GLYsink] = GLYsink;

    return f;
}

State nodModel_ODE(double t, const State& x, const Vmax& vmax) {
    const Flux v = nodModel_Flux(t, x, vmax);

    const double v_HKI = v[f_HKI];
    const double v_PGI = v[f_PGI];
    const double v_PFK = v[f_PFK];
    const double v_FBP = v[f_FBP];
    const double v_FBA = v[f_FBA];
    const double v_TPI = v[f_TPI];
    const double v_GDH = v[f_GDH];
    const double v_PGK = v[f_PGK];
    const double v_GPM = v[f_GPM];
    const double v_ENO = v[f_ENO];
    const double v_PYK = v[f_PYK];
    const double v_PDH = v[f_PDH];
    const double v_ZWF = v[f_ZWF];
    const double v_PGL = v[f_PGL];
    const double v_GND = v[f_GND];
    const double v_RPE = v[f_RPE];
    const double v_RPI = v[f_RPI];
    const double v_TKT1 = v[f_TKT1];
    const double v_TKT2 = v[f_TKT2];
    const double v_TAL = v[f_TAL];
    const double v_PRS = v[f_PRS];
    const double v_PEPC = v[f_PEPC];
    const double v_MDH = v[f_MDH];
    const double v_MALOut = v[f_MALOut];
    const double v_GLT = v[f_GLT];
    const double v_ACN1 = v[f_ACN1];
    const double v_ACN2 = v[f_ACN2];
    const double v_ICL = v[f_ICL];
    const double v_MALS = v[f_MALS];
    const double v_ICDH = v[f_ICDH];
    const double v_LPD = v[f_LPD];
    const double v_SK = v[f_SK];
    const double v_SUCOut = v[f_SUCOut];
    const double v_SDH = v[f_SDH];
    const double v_FUMOut = v[f_FUMOut];
    const double v_FUMA = v[f_FUMA];
    const double v_ToNH4 = v[f_ToNH4];
    const double v_GS = v[f_GS];
    const double v_GOGAT = v[f_GOGAT];
    const double v_GD = v[f_GD];
    const double v_PRAT = v[f_PRAT];
    const double v_PGDH = v[f_PGDH];
    const double v_PSTS = v[f_PSTS];
    const double v_SHMT = v[f_SHMT];
    const double v_GARS = v[f_GARS];
    const double v_GARTF = v[f_GARTF];
    const double v_FGAMS = v[f_FGAMS];
    const double v_ALTSS = v[f_ALTSS];
    const double v_AGT = v[f_AGT];
    const double v_MTHFR = v[f_MTHFR];
    const double v_MTHFD = v[f_MTHFD];
    const double v_GLYDC = v[f_GLYDC];
    const double v_AIRS = v[f_AIRS];
    const double v_CAIRS = v[f_CAIRS];
    const double v_SS = v[f_SS];
    const double v_ATS = v[f_ATS];
    const double v_ADSL = v[f_ADSL];
    const double v_AICARTF = v[f_AICARTF];
    const double v_IMPCH = v[f_IMPCH];
    const double v_IMPDH = v[f_IMPDH];
    const double v_GLYsink = v[f_GLYsink];
    const double v_NT = v[f_NT];
    const double v_PNP = v[f_PNP];
    const double v_XOR = v[f_XOR];
    const double v_UOD = v[f_UOD];
    const double v_HIUHS = v[f_HIUHS];
    const double v_OHCUD = v[f_OHCUD];
    const double v_ALTNOut = v[f_ALTNOut];

    State dx{};
    dx[0] = 0;  // GLC
    dx[1] = v_HKI - v_PGI - v_ZWF;                                   // G6P
    dx[2] = v_PGI - v_PFK + v_FBP - v_TKT1 - v_TAL;                  // F6P
    dx[3] = v_PFK - v_FBA - v_FBP;                                   // FDP
    dx[4] = v_FBA + v_TPI - v_GDH + v_TAL - v_TKT1 - v_TKT2;         // GAP
    dx[5] = v_FBA - v_TPI;                                           // DAP
    dx[6] = v_GDH - v_PGK;                                           // BPG
    dx[7] = v_PGK - v_GPM - v_PGDH;                                  // PGA3
    dx[8] = v_GPM - v_ENO;                                           // PGA2
    dx[9] = v_ENO - v_PYK - v_PEPC;                                  // PEP
    dx[10] = v_PYK - v_PDH - v_ALTSS + v_AGT;                        // PYR
    dx[11] = v_ZWF - v_PGL;                                          // GL6P
    dx[12] = v_PGL - v_GND;                                          // PGN
    dx[13] = v_GND + v_RPE - v_RPI;                                  // RB5P
    dx[14] = v_RPI + v_TKT2 - v_PRS;                                 // R5P
    dx[15] = v_TKT1 + v_TKT2 - v_RPE;                                // X5P
    dx[16] = v_TKT1 - v_TAL;                                         // E4P
    dx[17] = v_TAL - v_TKT2;                                         // S7P
    dx[18] = v_PEPC - v_MDH - v_GLT - v_ATS;                         // OAA
    dx[19] = v_MDH - v_MALOut + v_FUMA + v_MALS;                     // MAL
    dx[20] = v_PDH - v_GLT - v_MALS;                                 // ACCOA
    dx[21] = v_GLT - v_ACN1;                                         // CIT
    dx[22] = v_ACN1 - v_ACN2;                                        // ACO
    dx[23] = v_ACN2 - v_ICDH - v_ICL;                                // ICIT
    dx[24] = v_ICDH - v_LPD - v_GOGAT + v_GD + v_PSTS + v_ALTSS + v_ATS;  // AKG
    dx[25] = v_ICL - v_MALS - v_AGT;                                 // GLX
    dx[26] = v_LPD - v_SK;                                           // SUCCOA
    dx[27] = v_SK - v_SUCOut + v_ICL - v_SDH;                        // SUC
    dx[28] = v_SDH - v_FUMOut - v_FUMA + v_ADSL;                     // FUM
    dx[29] = v_MALOut + v_GLYsink - ((9.158 + 0.005) / 6.735) * v_ToNH4;  // B
    dx[30] = v_ToNH4 - v_GS + v_GD + v_GLYDC;                        // NH4
    dx[31] = -v_GS + 2 * v_GOGAT - v_GD - v_PSTS + v_PRAT - v_ALTSS +
             v_FGAMS - v_ATS;                                        // GLU
    dx[32] = v_GS - v_GOGAT - v_PRAT - v_FGAMS;                      // GLN
    dx[33] = v_PRS - v_PRAT;                                         // PRPP
    dx[34] = v_PGDH - v_PSTS;                                        // PHP3
    dx[35] = v_PSTS - v_SHMT;                                        // SRN
    dx[36] = v_SHMT - v_GARS + v_AGT - v_GLYDC - v_GLYsink;          // GLY
    dx[37] = v_PRAT - v_GARS;                                        // PRA
    dx[38] = v_GARS - v_GARTF;                                       // GAR
    dx[39] = v_GARTF - v_FGAMS;                                      // FGAR
    dx[40] = v_ALTSS - v_AGT;                                        // ALN
    dx[41] = -v_SHMT + v_GARTF - v_GLYDC + v_AICARTF;                // THF
    dx[42] = v_SHMT - v_MTHFR + v_GLYDC;                             // CH2THF
    dx[43] = v_MTHFR - v_MTHFD;                                      // CHTHF
    dx[44] = v_MTHFD - v_GARTF - v_AICARTF;                          // CHOTHF
    dx[45] = v_FGAMS - v_AIRS;                                       // FGAM
    dx[46] = v_AIRS - v_CAIRS;                                       // AIR
    dx[47] = v_CAIRS - v_SS;                                         // CAIR
    dx[48] = v_ATS - v_SS;                                           // ASP
    dx[49] = v_SS - v_ADSL;                                          // SAICAR
    dx[50] = v_ADSL - v_AICARTF;                                     // AICAR
    dx[51] = v_AICARTF - v_IMPCH;                                    // FAICAR
    dx[52] = v_IMPCH - v_IMPDH;                                      // IMP
    dx[53] = v_IMPDH - v_NT;                                         // XMP
    dx[54] = v_NT - v_PNP;                                           // XAO
    dx[55] = v_PNP - v_XOR;                                          // XAN
    dx[56] = v_XOR - v_UOD;                                          // URATE
    dx[57] = v_UOD - v_HIUHS;                                        // HIUH
    dx[58] = v_HIUHS - v_OHCUD;                                      // OHCU
    dx[59] = v_OHCUD - v_ALTNOut;                                    // ALTN

    return dx;
}

}  // namespace nodmodel
