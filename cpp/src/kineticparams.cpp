#include "nodmodel/kineticparams.hpp"

namespace nodmodel {
namespace {

// Equilibrium-constant helpers, mirroring kineticparams.m.
double Keq1(double Kcatf, double Kcatb, double KmA, double KmB) {
    return (Kcatf * KmB) / (Kcatb * KmA);
}

double Keq12(double Kcatf, double Kcatb, double KmA, double KmC, double KmD) {
    return (Kcatf * KmC * KmD) / ((Kcatb * Kcatb) * KmA);
}

double Keq2(double Kcatf, double Kcatb, double KmA, double KmB, double KmC,
            double KmD) {
    return (Kcatf * Kcatf) / (Kcatb * Kcatb) * (KmC * KmD) / (KmA * KmB);
}

}  // namespace

Params kineticparams(const Vmax& V) {
    Params p{};

    // Constants
    p.constant_CoA = 0.5;             // mM
    p.NH4_MALratio = 6.735 / 9.158;   // NH4/malate
    p.NH4_GLYratio = 6.735 / 0.005;   // NH4/glycine

    // Nutrients exchange
    p.SourceMAL_KmMAL = 1;
    p.SourceMAL_Vmax = V.MALOut;
    p.SourceMAL_Keq = 1;

    p.SourceSUC_KmSUC = 2.5;
    p.SourceSUC_Vmax = V.SUCOut;

    p.SourceFUM_KmFUM = 3.91;
    p.SourceFUM_Vmax = V.FUMOut;

    p.ToNH4_KmB = 0.5;
    p.ToNH4_Vmax = V.ToNH4;

    p.ALTNOut_Km = 0.0762;
    p.ALTNOut_Vmax = V.ALTNOut;

    // Glycolysis
    p.HKI_KmGLC = 0.075;
    p.HKI_KmG6P = 0.5;
    p.HKI_Keq = 850;
    p.HKI_Vmax = V.HKI;

    p.PGI_KmG6P = 0.27;
    p.PGI_KmF6P = 0.48;
    p.PGI_Keq = 0.276;
    p.PGI_KiG6P_inh6PG = 0.013;
    p.PGI_Vmax = V.PGI;

    p.PFK_KmF6P = 1.5;
    p.PFK_Vmax = V.PFK;

    p.FBP_KmFDP = 0.25;
    p.FBP_Vmax = V.FBP;

    p.FBA_KmFDP = 0.0167;
    p.FBA_KmGAP = 0.0605375;
    p.FBA_KmDAP = 0.104375;
    p.FBA_Keq = 0.19;
    p.FBA_KiFDP_inhR5P = 2.2;
    p.FBA_Vmax = V.FBA;

    p.TPI_KmDAP = 0.812;
    p.TPI_KmGAP = 0.245;
    p.TPI_Ki3PG = 0.4;
    p.TPI_KiPEP = 0.661;
    {
        double Kcat_DAP = 1080;
        double Kcat_GAP = 6170;
        p.TPI_Keq = Keq1(Kcat_DAP, Kcat_GAP, p.TPI_KmDAP, p.TPI_KmGAP);
    }
    p.TPI_Vmax = V.TPI;

    p.GDH_KmGAP = 0.074;
    p.GDH_KmPO4 = 9;
    p.GDH_KmBPG = 0.036;
    p.GDH_Keq = 20;
    p.GDH_Vmax = V.GDH;

    p.PGK_KmBPG = 0.1;
    p.PGK_KmPGA3 = 0.146;
    p.PGK_Keq = 100;
    p.PGK_Vmax = V.PGK;

    p.GPM_KmPGA3 = 0.1;
    p.GPM_KmPGA2 = 0.369;
    {
        double GPM_Kcat_PGA3 = 3.01;
        double GPM_Kcat_PGA2 = 4.01;
        p.GPM_Keq = Keq1(GPM_Kcat_PGA3, GPM_Kcat_PGA2, p.GPM_KmPGA3,
                         p.GPM_KmPGA2);
    }
    p.GPM_Vmax = V.GPM;

    p.ENO_KmPGA2 = 0.19;
    p.ENO_KmPEP = 0.534;
    p.ENO_Keq = 3;
    p.ENO_Vmax = V.ENO;

    p.PYK_KmPEP = 0.15;
    p.PYK_Vmax = V.PYK;

    p.PDH_KmPYR = 0.4;
    p.PDH_KmCoA = 0.00061;
    p.PDH_KiPYR = 31;
    p.PDH_Vmax = V.PDH;

    // PP pathway
    p.ZWF_KmG6P = 0.1073;
    p.ZWF_KiG6P_inhNH4 = 0.00226;
    p.ZWF_KmGL6P = 0.329;
    p.ZWF_Keq = 1000;
    p.ZWF_KdG6P = 0.192;
    p.ZWF_KdGL6P = 0.02;
    p.ZWF_Vmax = V.ZWF;

    p.PGL_KmGL6P = 0.83;
    p.PGL_KmPGN = 1;
    p.PGL_Keq = 42.7;
    p.PGL_KiG6P = 2;
    p.PGL_Vmax = V.PGL;

    p.GND_KmPGN = 0.01;
    p.GND_KmRB5P = 45.2;
    p.GND_KdRB5P = 0.044;
    p.GND_Keq = 10;
    p.GND_Vmax = V.GND;

    p.RPI_KmRB5P = 0.01;
    p.RPI_KmR5P = 0.88;
    p.RPI_Keq = 0.333;
    p.RPI_KiR5P_inhE4P = 0.1;
    p.RPI_KiRB5P_inhE4P = 0.14;
    p.RPI_KiR5P_inhGAP = 0.5;
    p.RPI_KiR5P_inhPGA3 = 1.2;
    p.RPI_KiR5P_InhPGN = 7;
    p.RPI_Vmax = V.RPI;

    p.RPE_KmX5P = 0.067;
    p.RPE_KmRB5P = 2.5;
    p.RPE_Keq = 1;
    p.RPE_Vmax = V.RPE;

    p.TAL_Keq = 26.6266;
    p.TAL_KmF6P = 1.2;
    p.TAL_KmE4P = 0.09;
    p.TAL_KmS7P = 0.285;
    p.TAL_KmGAP = 0.038;
    p.TAL_Vmax = V.TAL;

    p.TKT1_Keq = 1;
    p.TKT1_KmP5P = 0.616;
    p.TKT2_KmP5P = 0.118;
    p.TKT1_KmGAP = 0.2727;
    p.TKT1_KmF6P = 0.5443;
    p.TKT1_Vmax = V.TKT1;

    p.TKT2_Keq = 1000;
    p.TKT2_KmS7P = 0.01576;
    p.TKT2_KmGAP = 0.09078;
    p.TKT2_Vmax = V.TKT2;

    // PEP to OAA
    p.PEPC_KmPEP = 0.09;
    p.PEPC_KiMAL = 37.1;
    p.PEPC_KiGLU = 11.5;
    p.PEPC_KiASP = 12.6;
    p.PEPC_Vmax = V.PEPC;

    // TCA cycle
    p.GLT_KmACCOA = 0.12;
    p.GLT_KmOAA = 0.02;
    p.GLT_KmCIT = 1.16;
    p.GLT_KmCOA = 0.0001;
    p.GLT_KiOAA_inhOAA = 0.033;
    p.GLT_KiOAA_inh2kg = 0.76;
    p.GLT_Keq = 8300;
    p.GLT_Vmax = V.GLT;

    p.ACN1_KmCIT = 0.1;
    p.ACN1_KmACO = 0.3;
    {
        double ACN1_Kcat_CIT = 5.3;
        double ACN1_Kcat_ACO = 5.2;
        p.ACN1_Keq = Keq1(ACN1_Kcat_CIT, ACN1_Kcat_ACO, p.ACN1_KmCIT,
                          p.ACN1_KmACO);
    }
    p.ACN1_Vmax = V.ACN1;

    p.ACN2_KmACO = 0.2;
    p.ACN2_KmICIT = 0.58;
    {
        double ACN2_Kcat_ACO = 5.2;
        double ACN2_Kcat_ICIT = 1.1;
        p.ACN2_Keq = Keq1(ACN2_Kcat_ACO, ACN2_Kcat_ICIT, p.ACN2_KmACO,
                          p.ACN2_KmICIT);
    }
    p.ACN2_Vmax = V.ACN2;

    p.ICD_KmICIT = 0.01;
    p.ICD_KmAKG = 0.5;
    p.ICD_Ki2kg_inhICIT = 0.012;
    {
        double ICD_Kcat_ICIT = 51.8;
        double ICD_Kcat_AKG = 172.667;
        p.ICD_Keq = Keq1(ICD_Kcat_ICIT, ICD_Kcat_AKG, p.ICD_KmICIT,
                         p.ICD_KmAKG);
    }
    p.ICD_Vmax = V.ICD;

    p.LPD_KmAKG = 10;
    p.LPD_Vmax = V.LPD;

    p.SK_KmSUCCOA = 0.41;
    p.SK_KmPO4 = 0.72;
    p.SK_KmSUC = 1.5;
    p.SK_KmCOA = 0.1;
    p.SK_Keq = 1000;
    p.SK_Vmax = V.SK;

    p.SDH_KmSUC = 0.005;
    p.SDH_KmFUM = 0.02;
    p.SDH_KiSUC_inhOAA = 0.00007;
    p.SDH_Keq = 1000;
    p.SDH_Vmax = V.SDH;

    p.FUMA_KmFUM = 0.1;
    p.FUMA_KmMAL = 0.3;
    p.KiFUM_inhPEP = 0.7;
    p.KiFUM_inhPYR = 1.6;
    p.KiFUM_inhCIT = 0.5;
    p.KiFUM_inhAkg = 0.8;
    p.KiFUM_inhOAA = 1.2;
    p.FUMA_Keq = 310;
    p.FUMA_Vmax = V.FUMA;

    p.MDH_KmOAA = 0.018;
    p.MDH_KmMAL = 2.6;
    p.MDH_Keq = 0.5;
    p.MDH_Vmax = V.MDH;

    // Glyoxylate shunt
    p.ICL_KmICIT = 8;
    p.ICL_Vmax = V.ICL;

    p.MALS_KmMAL = 8;
    p.MALS_KmACCOA = 0.8;
    p.MALS_KmGLX = 30;
    p.MALS_KiGLX_inhPYR = 0.54;
    p.MALS_KiGLX_inhOAA = 1.5;
    p.MALS_Keq = 100;
    p.MALS_Vmax = V.MALS;

    // GS/GOGAT
    p.GD_KmAKG = 2.1;
    p.GD_KmNH4 = 15.8;
    p.GD_KmGLU = 1.67;
    p.GD_Ki_2kg_inhGLU = 20;
    {
        double GD_Kcat_AKG = 165.3;
        double GD_Kcat_GLU = 121.2;
        p.GD_Keq = Keq12(GD_Kcat_GLU, GD_Kcat_AKG, p.GD_KmGLU, p.GD_KmAKG,
                         p.GD_KmNH4);
    }
    p.GD_Vmax = V.GD;

    p.GS_KmGLU = 9;
    p.GS_KmNH4 = 5.2;
    p.GS_KmGLN = 1.3;
    p.GS_Ki_GLU_inhGLN = 6.6;
    p.GS_Ki_NH4_inhGLN = 7.4;
    p.GS_Ki_GLN_InhALN = 0.03;
    p.GS_Ki_GLN_InhGLY = 0.1;
    p.GS_Keq = 1000;
    p.GS_Vmax = V.GS;

    p.GOGAT_KmAKG = 0.039;
    p.GOGAT_KmGLN = 4;
    p.GOGAT_KiAKG_inhGLU = 0.7;
    p.GOGAT_KiAKG_inhOAA = 5;
    p.GOGAT_KiAKG_inhASP = 2.7;
    p.GOGAT_Vmax = V.GOGAT;

    // Alanine metabolism
    p.AGT_KmALN = 0.31;
    p.AGT_KmGLX = 0.23;
    p.AGT_KmPYR = 0.21;
    p.AGT_KmGLY = 22;
    p.AGT_KiGLX_inhPYR = 2.3;
    p.AGT_KiALN_inhPYR_Kis = 15.8;
    p.AGT_KiALN_inhPYR_Kii = 22.8;
    {
        double AGT_Kcat_ALN = 45;
        double AGT_Kcat_GLY = 10.33;
        p.AGT_Keq = Keq2(AGT_Kcat_ALN, AGT_Kcat_GLY, p.AGT_KmALN,
                         p.AGT_KmGLX, p.AGT_KmPYR, p.AGT_KmGLY);
    }
    p.AGT_Vmax = V.AGT;

    p.ALTSS_KmPYR = 0.11;
    p.ALTSS_KmGLU = 0.68;
    p.ALTSS_KmALN = 0.4;
    p.ALTSS_KmAKG = 0.25;
    {
        double ALTSS_KcatALN = 4.98;
        double ALTSS_KcatPYR = 6.86;
        p.ALTSS_Keq = Keq2(ALTSS_KcatPYR, ALTSS_KcatALN, p.ALTSS_KmPYR,
                           p.ALTSS_KmGLU, p.ALTSS_KmALN, p.ALTSS_KmAKG);
    }
    p.ALTSS_Vmax = V.ALTSS;

    // Glycine and serine
    p.PGDH_Km3PG = 0.29;
    p.PGDH_Km3PHP = 0.1;
    p.PGDH_Keq = 10;
    p.PGDH_Vmax = V.PGDH;

    p.PSTS_Km3PHP = 0.08;
    p.PSTS_KmGLU = 5;
    p.PSTS_KmSerine = 0.225;
    p.PSTS_KmAKG = 0.0651;
    {
        double PSTS_Kcat_3PHP = 1.75;
        double PSTS_Kcat_AKG = 0.63;
        p.PSTS_Keq = Keq2(PSTS_Kcat_3PHP, PSTS_Kcat_AKG, p.PSTS_Km3PHP,
                          p.PSTS_KmGLU, p.PSTS_KmSerine, p.PSTS_KmAKG);
    }
    p.PSTS_Vmax = V.newPSTS;

    p.SHMT_KmSerine = 2.5;
    p.SHMT_KmTHF = 0.25;
    p.SHMT_KmGLY = 0.66;
    p.SHMT_KmCH2THF = 0.98;
    p.SHMT_KiSRN_inhGLY = 3;
    p.SHMT_KiTHF_inhCH2THF = 2.9;
    p.SHMT_Keq = 10;
    p.SHMT_Vmax = V.SHMT;

    p.MTHFR_KmCH2THF = 0.0004;
    p.MTHFR_KiCH2THF = 0.061;
    p.MTHFR_Vmax = V.MTHFR;

    p.MTHFD_KmCHTHF = 0.026;
    p.MTHFD_Vmax = V.MTHFD;

    p.GLYDC_KmGLY = 6;
    p.GLYDC_KmTHF = 7;
    p.GLYDC_KiGLY_inhSRN = 4;
    p.GLYDC_Vmax = V.GLYDC;

    // de novo Purine synthesis
    p.PRS_KmR5P = 0.11;
    p.PRS_KmPRPP = 0.5;
    p.PRS_KisR5P_inhPRPP = 0.82;
    p.PRS_KiiR5P_inhPRPP = 1.7;
    p.PRS_Keq = 0.1;
    p.PRS_Vmax = V.PRS;

    p.PRAT_KmGLN = 18;
    p.PRAT_KmPRPP = 0.4;
    p.PRAT_KmPRA = 0.8;
    p.PRAT_KmGLU = 20;
    p.PRAT_KiGLN_inhNH4 = 16;
    p.PRAT_KiGLN_inhGLU = 30;
    p.PRAT_KiPRPP_inhIMP = 1.7;
    p.PRAT_KiPRPP_inhXMP = 1.2;
    p.PRAT_Keq = 1e3;
    p.PRAT_Vmax = V.PRAT;

    p.GARS_KmPRA = 7;
    p.GARS_KmGLY = 0.27;
    p.GARS_KmGAR = 0.3;
    p.GARS_KmPO4 = 0.54;
    {
        double GARS_Kcat_GLY = 7;
        double GARS_Kcat_GAR = 2.3;
        p.GARS_Keq = Keq2(GARS_Kcat_GLY, GARS_Kcat_GAR, p.GARS_KmPRA,
                          p.GARS_KmGLY, p.GARS_KmGAR, p.GARS_KmPO4);
    }
    p.GARS_Vmax = V.GARS;

    p.GARTF_KmCHOTHF = 0.2;
    p.GARTF_KmGAR = 19.2;
    p.GARTF_CHOTHF_inhTHF = 0.012;
    p.GARTF_Vmax = V.GARTF;

    p.FGAMS_KmFGAR = 4.68;
    p.FGAMS_KmGLN = 0.03;
    p.FGAMS_KiGLN_inhGLU = 1.6;
    p.FGAMS_KisFGAR_inhGLU = 13;
    p.FGAMS_KiiFGAR_inhGLU = 52;
    p.FGAMS_Vmax = V.FGAMS;

    p.AIRS_KmFGAM = 2.7;
    p.AIRS_KiiFGAM_inhAIR = 0.0647;
    p.AIRS_KisFGAM_inhAIR = 0.0654;
    p.AIRS_Vmax = V.AIRS;

    p.CAIRS_KmAIR = 0.76;
    p.CAIRS_KmCAIR = 1;
    {
        double CAIRS_Kcat_AIR = 40;
        double CAIR_Kcat_CAIR = 20;
        p.CAIRS_Keq = Keq1(CAIRS_Kcat_AIR, CAIR_Kcat_CAIR, p.CAIRS_KmAIR,
                           p.CAIRS_KmCAIR);
    }
    p.CAIRS_Vmax = V.CAIRS;

    p.SS_KmCAIR = 0.5;
    p.SS_KmASP = 1.4;
    p.SS_KmSAICAR = 1.5;
    p.SS_KmPO4 = 0.1;
    p.SS_Keq = 10;
    p.SS_KiCAIR_inhIMP = 9.1;
    p.SS_Vmax = V.SS;

    p.ADSL_KmSAICAR = 1;
    p.ADSL_KmFUM = 0.52;
    p.ADSL_KmAICAR = 0.009;
    {
        double ADSL_Kcat_SAICAR = 337;
        double ADSL_Kcat_FUM = 2.9;
        p.ADSL_Keq = Keq12(ADSL_Kcat_SAICAR, ADSL_Kcat_FUM, p.ADSL_KmSAICAR,
                           p.ADSL_KmFUM, p.ADSL_KmAICAR);
    }
    p.ADSL_Vmax = V.ADSL;

    p.AICARTF_KmCHOTHF = 0.2;
    p.AICARTF_KmAICAR = 0.31;
    p.AICARTF_Vmax = V.AICARTF;

    p.IMPCH_KmFAICAR = 0.78;
    p.IMPCH_KmIMP = 0.5;
    {
        double IMPCH_Kcat_FAICAR = 1.32;
        double IMPCH_Kcat_IMP = 0.5;
        p.IMPCH_Keq = Keq1(IMPCH_Kcat_FAICAR, IMPCH_Kcat_IMP, p.IMPCH_KmFAICAR,
                           p.IMPCH_KmIMP);
    }
    p.IMPCH_Vmax = V.IMPCH;

    p.IMPDH_KmIMP = 0.5;
    p.IMPDH_Vmax = V.IMPDH;

    p.NT_KmXMP = 0.77;
    p.NT_Vmax = V.NT;

    p.PNP_KmXao = 0.51;
    p.PNP_KmPO4 = 0.76;
    p.PNP_Vmax = V.PNP;

    p.XOR_KmXan = 0.005;
    p.XOR_KiXAN_inhUrate = 0.18;
    p.XOR_Vmax = V.XOR;

    p.UOD_KmURATE = 0.01;
    p.UOD_KmO2 = 0.031;
    p.UOD_Ki_Urate_inhXAN = 0.01;
    p.UOD_Vmax = V.UOD;

    p.HIUHS_KmHIUH = 0.015;
    p.HIUHS_Vmax = V.HIUHS;

    p.OHCUD_KmOHCU = 0.151;
    p.OHCUD_Vmax = V.OHCUD;

    // Aspartate metabolism
    p.ATS_KmOAA = 0.02;
    p.ATS_KmGLU = 12;
    p.ATS_KmASP = 0.05;
    p.ATS_KmAKG = 0.2;
    p.ATS_KiAKG_inhGLU = 10;
    p.ATS_KiASP_inhGLU = 12;
    p.ATS_KiASP_inhOAA = 0.027;
    p.ATS_KiAKG_inhOAA = 0.056;
    p.ATS_KiOAA_inhOAA = 0.2;
    {
        double ATS_VmaxOAA = 320;
        double ATS_VmaxAKG = 160;
        p.ATS_Keq = Keq2(ATS_VmaxOAA, ATS_VmaxAKG, p.ATS_KmOAA, p.ATS_KmGLU,
                         p.ATS_KmASP, p.ATS_KmAKG);
    }
    p.ATS_Vmax = V.SS;  // NOTE: matches kineticparams.m (uses Vmax.SS)

    return p;
}

}  // namespace nodmodel
