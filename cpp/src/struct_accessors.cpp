#include "nodmodel/kineticparams.hpp"
#include "nodmodel/nodmodel.hpp"
#include "nodmodel/vmaxvalues.hpp"

namespace nodmodel {

const std::array<const char*, kNumVmax>& vmax_names() {
    static const std::array<const char*, kNumVmax> names = {
        "HKI", "PGI", "PFK", "FBP", "FBA", "TPI", "GDH", "PGK", "GPM", "ENO", 
        "PYK", "PDH", "ZWF", "PGL", "GND", "RPI", "RPE", "TKT1", "TKT2", "TAL", 
        "PEPC", "MDH", "GLT", "ACN1", "ACN2", "ICD", "LPD", "SK", "SDH", "FUMA", 
        "MALOut", "SUCOut", "FUMOut", "ICL", "MALS", "ToNH4", "GS", "GOGAT", "GD", 
        "ALTSS", "AGT", "ATS", "PGDH", "newPSTS", "SHMT", "MTHFR", "MTHFD", 
        "GLYDC", "PRS", "PRAT", "GARS", "GARTF", "FGAMS", "AIRS", "CAIRS", "SS", 
        "ADSL", "AICARTF", "IMPCH", "IMPDH", "NT", "PNP", "XOR", "UOD", "HIUHS", 
        "OHCUD", "ALTNOut"
    };
    return names;
}

std::array<double, kNumVmax> vmax_values(const Vmax& v) {
    return {
        v.HKI, v.PGI, v.PFK, v.FBP, v.FBA, v.TPI, v.GDH, v.PGK, v.GPM, v.ENO, 
        v.PYK, v.PDH, v.ZWF, v.PGL, v.GND, v.RPI, v.RPE, v.TKT1, v.TKT2, v.TAL, 
        v.PEPC, v.MDH, v.GLT, v.ACN1, v.ACN2, v.ICD, v.LPD, v.SK, v.SDH, v.FUMA, 
        v.MALOut, v.SUCOut, v.FUMOut, v.ICL, v.MALS, v.ToNH4, v.GS, v.GOGAT, v.GD, 
        v.ALTSS, v.AGT, v.ATS, v.PGDH, v.newPSTS, v.SHMT, v.MTHFR, v.MTHFD, 
        v.GLYDC, v.PRS, v.PRAT, v.GARS, v.GARTF, v.FGAMS, v.AIRS, v.CAIRS, v.SS, 
        v.ADSL, v.AICARTF, v.IMPCH, v.IMPDH, v.NT, v.PNP, v.XOR, v.UOD, v.HIUHS, 
        v.OHCUD, v.ALTNOut
    };
}

const std::array<const char*, kNumParams>& param_names() {
    static const std::array<const char*, kNumParams> names = {
        "constant_CoA", "NH4_MALratio", "NH4_GLYratio", "SourceMAL_KmMAL", 
        "SourceMAL_Vmax", "SourceMAL_Keq", "SourceSUC_KmSUC", "SourceSUC_Vmax", 
        "SourceFUM_KmFUM", "SourceFUM_Vmax", "ToNH4_KmB", "ToNH4_Vmax", 
        "ALTNOut_Km", "ALTNOut_Vmax", "HKI_KmGLC", "HKI_KmG6P", "HKI_Keq", 
        "HKI_Vmax", "PGI_KmG6P", "PGI_KmF6P", "PGI_Keq", "PGI_KiG6P_inh6PG", 
        "PGI_Vmax", "PFK_KmF6P", "PFK_Vmax", "FBP_KmFDP", "FBP_Vmax", "FBA_KmFDP", 
        "FBA_KmGAP", "FBA_KmDAP", "FBA_Keq", "FBA_KiFDP_inhR5P", "FBA_Vmax", 
        "TPI_KmDAP", "TPI_KmGAP", "TPI_Ki3PG", "TPI_KiPEP", "TPI_Keq", "TPI_Vmax", 
        "GDH_KmGAP", "GDH_KmPO4", "GDH_KmBPG", "GDH_Keq", "GDH_Vmax", "PGK_KmBPG", 
        "PGK_KmPGA3", "PGK_Keq", "PGK_Vmax", "GPM_KmPGA3", "GPM_KmPGA2", "GPM_Keq", 
        "GPM_Vmax", "ENO_KmPGA2", "ENO_KmPEP", "ENO_Keq", "ENO_Vmax", "PYK_KmPEP", 
        "PYK_Vmax", "PDH_KmPYR", "PDH_KmCoA", "PDH_KiPYR", "PDH_Vmax", "ZWF_KmG6P", 
        "ZWF_KiG6P_inhNH4", "ZWF_KmGL6P", "ZWF_Keq", "ZWF_KdG6P", "ZWF_KdGL6P", 
        "ZWF_Vmax", "PGL_KmGL6P", "PGL_KmPGN", "PGL_Keq", "PGL_KiG6P", "PGL_Vmax", 
        "GND_KmPGN", "GND_KmRB5P", "GND_KdRB5P", "GND_Keq", "GND_Vmax", 
        "RPI_KmRB5P", "RPI_KmR5P", "RPI_Keq", "RPI_KiR5P_inhE4P", 
        "RPI_KiRB5P_inhE4P", "RPI_KiR5P_inhGAP", "RPI_KiR5P_inhPGA3", 
        "RPI_KiR5P_InhPGN", "RPI_Vmax", "RPE_KmX5P", "RPE_KmRB5P", "RPE_Keq", 
        "RPE_Vmax", "TAL_Keq", "TAL_KmF6P", "TAL_KmE4P", "TAL_KmS7P", "TAL_KmGAP", 
        "TAL_Vmax", "TKT1_Keq", "TKT1_KmP5P", "TKT2_KmP5P", "TKT1_KmGAP", 
        "TKT1_KmF6P", "TKT1_Vmax", "TKT2_Keq", "TKT2_KmS7P", "TKT2_KmGAP", 
        "TKT2_Vmax", "PEPC_KmPEP", "PEPC_KiMAL", "PEPC_KiGLU", "PEPC_KiASP", 
        "PEPC_Vmax", "GLT_KmACCOA", "GLT_KmOAA", "GLT_KmCIT", "GLT_KmCOA", 
        "GLT_KiOAA_inhOAA", "GLT_KiOAA_inh2kg", "GLT_Keq", "GLT_Vmax", 
        "ACN1_KmCIT", "ACN1_KmACO", "ACN1_Keq", "ACN1_Vmax", "ACN2_KmACO", 
        "ACN2_KmICIT", "ACN2_Keq", "ACN2_Vmax", "ICD_KmICIT", "ICD_KmAKG", 
        "ICD_Ki2kg_inhICIT", "ICD_Keq", "ICD_Vmax", "LPD_KmAKG", "LPD_Vmax", 
        "SK_KmSUCCOA", "SK_KmPO4", "SK_KmSUC", "SK_KmCOA", "SK_Keq", "SK_Vmax", 
        "SDH_KmSUC", "SDH_KmFUM", "SDH_KiSUC_inhOAA", "SDH_Keq", "SDH_Vmax", 
        "FUMA_KmFUM", "FUMA_KmMAL", "KiFUM_inhPEP", "KiFUM_inhPYR", "KiFUM_inhCIT", 
        "KiFUM_inhAkg", "KiFUM_inhOAA", "FUMA_Keq", "FUMA_Vmax", "MDH_KmOAA", 
        "MDH_KmMAL", "MDH_Keq", "MDH_Vmax", "ICL_KmICIT", "ICL_Vmax", "MALS_KmMAL", 
        "MALS_KmACCOA", "MALS_KmGLX", "MALS_KiGLX_inhPYR", "MALS_KiGLX_inhOAA", 
        "MALS_Keq", "MALS_Vmax", "GD_KmAKG", "GD_KmNH4", "GD_KmGLU", 
        "GD_Ki_2kg_inhGLU", "GD_Keq", "GD_Vmax", "GS_KmGLU", "GS_KmNH4", 
        "GS_KmGLN", "GS_Ki_GLU_inhGLN", "GS_Ki_NH4_inhGLN", "GS_Ki_GLN_InhALN", 
        "GS_Ki_GLN_InhGLY", "GS_Keq", "GS_Vmax", "GOGAT_KmAKG", "GOGAT_KmGLN", 
        "GOGAT_KiAKG_inhGLU", "GOGAT_KiAKG_inhOAA", "GOGAT_KiAKG_inhASP", 
        "GOGAT_Vmax", "AGT_KmALN", "AGT_KmGLX", "AGT_KmPYR", "AGT_KmGLY", 
        "AGT_KiGLX_inhPYR", "AGT_KiALN_inhPYR_Kis", "AGT_KiALN_inhPYR_Kii", 
        "AGT_Keq", "AGT_Vmax", "ALTSS_KmPYR", "ALTSS_KmGLU", "ALTSS_KmALN", 
        "ALTSS_KmAKG", "ALTSS_Keq", "ALTSS_Vmax", "PGDH_Km3PG", "PGDH_Km3PHP", 
        "PGDH_Keq", "PGDH_Vmax", "PSTS_Km3PHP", "PSTS_KmGLU", "PSTS_KmSerine", 
        "PSTS_KmAKG", "PSTS_Keq", "PSTS_Vmax", "SHMT_KmSerine", "SHMT_KmTHF", 
        "SHMT_KmGLY", "SHMT_KmCH2THF", "SHMT_KiSRN_inhGLY", "SHMT_KiTHF_inhCH2THF", 
        "SHMT_Keq", "SHMT_Vmax", "MTHFR_KmCH2THF", "MTHFR_KiCH2THF", "MTHFR_Vmax", 
        "MTHFD_KmCHTHF", "MTHFD_Vmax", "GLYDC_KmGLY", "GLYDC_KmTHF", 
        "GLYDC_KiGLY_inhSRN", "GLYDC_Vmax", "PRS_KmR5P", "PRS_KmPRPP", 
        "PRS_KisR5P_inhPRPP", "PRS_KiiR5P_inhPRPP", "PRS_Keq", "PRS_Vmax", 
        "PRAT_KmGLN", "PRAT_KmPRPP", "PRAT_KmPRA", "PRAT_KmGLU", 
        "PRAT_KiGLN_inhNH4", "PRAT_KiGLN_inhGLU", "PRAT_KiPRPP_inhIMP", 
        "PRAT_KiPRPP_inhXMP", "PRAT_Keq", "PRAT_Vmax", "GARS_KmPRA", "GARS_KmGLY", 
        "GARS_KmGAR", "GARS_KmPO4", "GARS_Keq", "GARS_Vmax", "GARTF_KmCHOTHF", 
        "GARTF_KmGAR", "GARTF_CHOTHF_inhTHF", "GARTF_Vmax", "FGAMS_KmFGAR", 
        "FGAMS_KmGLN", "FGAMS_KiGLN_inhGLU", "FGAMS_KisFGAR_inhGLU", 
        "FGAMS_KiiFGAR_inhGLU", "FGAMS_Vmax", "AIRS_KmFGAM", "AIRS_KiiFGAM_inhAIR", 
        "AIRS_KisFGAM_inhAIR", "AIRS_Vmax", "CAIRS_KmAIR", "CAIRS_KmCAIR", 
        "CAIRS_Keq", "CAIRS_Vmax", "SS_KmCAIR", "SS_KmASP", "SS_KmSAICAR", 
        "SS_KmPO4", "SS_Keq", "SS_KiCAIR_inhIMP", "SS_Vmax", "ADSL_KmSAICAR", 
        "ADSL_KmFUM", "ADSL_KmAICAR", "ADSL_Keq", "ADSL_Vmax", "AICARTF_KmCHOTHF", 
        "AICARTF_KmAICAR", "AICARTF_Vmax", "IMPCH_KmFAICAR", "IMPCH_KmIMP", 
        "IMPCH_Keq", "IMPCH_Vmax", "IMPDH_KmIMP", "IMPDH_Vmax", "NT_KmXMP", 
        "NT_Vmax", "PNP_KmXao", "PNP_KmPO4", "PNP_Vmax", "XOR_KmXan", 
        "XOR_KiXAN_inhUrate", "XOR_Vmax", "UOD_KmURATE", "UOD_KmO2", 
        "UOD_Ki_Urate_inhXAN", "UOD_Vmax", "HIUHS_KmHIUH", "HIUHS_Vmax", 
        "OHCUD_KmOHCU", "OHCUD_Vmax", "ATS_KmOAA", "ATS_KmGLU", "ATS_KmASP", 
        "ATS_KmAKG", "ATS_KiAKG_inhGLU", "ATS_KiASP_inhGLU", "ATS_KiASP_inhOAA", 
        "ATS_KiAKG_inhOAA", "ATS_KiOAA_inhOAA", "ATS_Keq", "ATS_Vmax"
    };
    return names;
}

std::array<double, kNumParams> param_values(const Params& p) {
    return {
        p.constant_CoA, p.NH4_MALratio, p.NH4_GLYratio, p.SourceMAL_KmMAL, 
        p.SourceMAL_Vmax, p.SourceMAL_Keq, p.SourceSUC_KmSUC, p.SourceSUC_Vmax, 
        p.SourceFUM_KmFUM, p.SourceFUM_Vmax, p.ToNH4_KmB, p.ToNH4_Vmax, 
        p.ALTNOut_Km, p.ALTNOut_Vmax, p.HKI_KmGLC, p.HKI_KmG6P, p.HKI_Keq, 
        p.HKI_Vmax, p.PGI_KmG6P, p.PGI_KmF6P, p.PGI_Keq, p.PGI_KiG6P_inh6PG, 
        p.PGI_Vmax, p.PFK_KmF6P, p.PFK_Vmax, p.FBP_KmFDP, p.FBP_Vmax, p.FBA_KmFDP, 
        p.FBA_KmGAP, p.FBA_KmDAP, p.FBA_Keq, p.FBA_KiFDP_inhR5P, p.FBA_Vmax, 
        p.TPI_KmDAP, p.TPI_KmGAP, p.TPI_Ki3PG, p.TPI_KiPEP, p.TPI_Keq, p.TPI_Vmax, 
        p.GDH_KmGAP, p.GDH_KmPO4, p.GDH_KmBPG, p.GDH_Keq, p.GDH_Vmax, p.PGK_KmBPG, 
        p.PGK_KmPGA3, p.PGK_Keq, p.PGK_Vmax, p.GPM_KmPGA3, p.GPM_KmPGA2, p.GPM_Keq, 
        p.GPM_Vmax, p.ENO_KmPGA2, p.ENO_KmPEP, p.ENO_Keq, p.ENO_Vmax, p.PYK_KmPEP, 
        p.PYK_Vmax, p.PDH_KmPYR, p.PDH_KmCoA, p.PDH_KiPYR, p.PDH_Vmax, p.ZWF_KmG6P, 
        p.ZWF_KiG6P_inhNH4, p.ZWF_KmGL6P, p.ZWF_Keq, p.ZWF_KdG6P, p.ZWF_KdGL6P, 
        p.ZWF_Vmax, p.PGL_KmGL6P, p.PGL_KmPGN, p.PGL_Keq, p.PGL_KiG6P, p.PGL_Vmax, 
        p.GND_KmPGN, p.GND_KmRB5P, p.GND_KdRB5P, p.GND_Keq, p.GND_Vmax, 
        p.RPI_KmRB5P, p.RPI_KmR5P, p.RPI_Keq, p.RPI_KiR5P_inhE4P, 
        p.RPI_KiRB5P_inhE4P, p.RPI_KiR5P_inhGAP, p.RPI_KiR5P_inhPGA3, 
        p.RPI_KiR5P_InhPGN, p.RPI_Vmax, p.RPE_KmX5P, p.RPE_KmRB5P, p.RPE_Keq, 
        p.RPE_Vmax, p.TAL_Keq, p.TAL_KmF6P, p.TAL_KmE4P, p.TAL_KmS7P, p.TAL_KmGAP, 
        p.TAL_Vmax, p.TKT1_Keq, p.TKT1_KmP5P, p.TKT2_KmP5P, p.TKT1_KmGAP, 
        p.TKT1_KmF6P, p.TKT1_Vmax, p.TKT2_Keq, p.TKT2_KmS7P, p.TKT2_KmGAP, 
        p.TKT2_Vmax, p.PEPC_KmPEP, p.PEPC_KiMAL, p.PEPC_KiGLU, p.PEPC_KiASP, 
        p.PEPC_Vmax, p.GLT_KmACCOA, p.GLT_KmOAA, p.GLT_KmCIT, p.GLT_KmCOA, 
        p.GLT_KiOAA_inhOAA, p.GLT_KiOAA_inh2kg, p.GLT_Keq, p.GLT_Vmax, 
        p.ACN1_KmCIT, p.ACN1_KmACO, p.ACN1_Keq, p.ACN1_Vmax, p.ACN2_KmACO, 
        p.ACN2_KmICIT, p.ACN2_Keq, p.ACN2_Vmax, p.ICD_KmICIT, p.ICD_KmAKG, 
        p.ICD_Ki2kg_inhICIT, p.ICD_Keq, p.ICD_Vmax, p.LPD_KmAKG, p.LPD_Vmax, 
        p.SK_KmSUCCOA, p.SK_KmPO4, p.SK_KmSUC, p.SK_KmCOA, p.SK_Keq, p.SK_Vmax, 
        p.SDH_KmSUC, p.SDH_KmFUM, p.SDH_KiSUC_inhOAA, p.SDH_Keq, p.SDH_Vmax, 
        p.FUMA_KmFUM, p.FUMA_KmMAL, p.KiFUM_inhPEP, p.KiFUM_inhPYR, p.KiFUM_inhCIT, 
        p.KiFUM_inhAkg, p.KiFUM_inhOAA, p.FUMA_Keq, p.FUMA_Vmax, p.MDH_KmOAA, 
        p.MDH_KmMAL, p.MDH_Keq, p.MDH_Vmax, p.ICL_KmICIT, p.ICL_Vmax, p.MALS_KmMAL, 
        p.MALS_KmACCOA, p.MALS_KmGLX, p.MALS_KiGLX_inhPYR, p.MALS_KiGLX_inhOAA, 
        p.MALS_Keq, p.MALS_Vmax, p.GD_KmAKG, p.GD_KmNH4, p.GD_KmGLU, 
        p.GD_Ki_2kg_inhGLU, p.GD_Keq, p.GD_Vmax, p.GS_KmGLU, p.GS_KmNH4, 
        p.GS_KmGLN, p.GS_Ki_GLU_inhGLN, p.GS_Ki_NH4_inhGLN, p.GS_Ki_GLN_InhALN, 
        p.GS_Ki_GLN_InhGLY, p.GS_Keq, p.GS_Vmax, p.GOGAT_KmAKG, p.GOGAT_KmGLN, 
        p.GOGAT_KiAKG_inhGLU, p.GOGAT_KiAKG_inhOAA, p.GOGAT_KiAKG_inhASP, 
        p.GOGAT_Vmax, p.AGT_KmALN, p.AGT_KmGLX, p.AGT_KmPYR, p.AGT_KmGLY, 
        p.AGT_KiGLX_inhPYR, p.AGT_KiALN_inhPYR_Kis, p.AGT_KiALN_inhPYR_Kii, 
        p.AGT_Keq, p.AGT_Vmax, p.ALTSS_KmPYR, p.ALTSS_KmGLU, p.ALTSS_KmALN, 
        p.ALTSS_KmAKG, p.ALTSS_Keq, p.ALTSS_Vmax, p.PGDH_Km3PG, p.PGDH_Km3PHP, 
        p.PGDH_Keq, p.PGDH_Vmax, p.PSTS_Km3PHP, p.PSTS_KmGLU, p.PSTS_KmSerine, 
        p.PSTS_KmAKG, p.PSTS_Keq, p.PSTS_Vmax, p.SHMT_KmSerine, p.SHMT_KmTHF, 
        p.SHMT_KmGLY, p.SHMT_KmCH2THF, p.SHMT_KiSRN_inhGLY, p.SHMT_KiTHF_inhCH2THF, 
        p.SHMT_Keq, p.SHMT_Vmax, p.MTHFR_KmCH2THF, p.MTHFR_KiCH2THF, p.MTHFR_Vmax, 
        p.MTHFD_KmCHTHF, p.MTHFD_Vmax, p.GLYDC_KmGLY, p.GLYDC_KmTHF, 
        p.GLYDC_KiGLY_inhSRN, p.GLYDC_Vmax, p.PRS_KmR5P, p.PRS_KmPRPP, 
        p.PRS_KisR5P_inhPRPP, p.PRS_KiiR5P_inhPRPP, p.PRS_Keq, p.PRS_Vmax, 
        p.PRAT_KmGLN, p.PRAT_KmPRPP, p.PRAT_KmPRA, p.PRAT_KmGLU, 
        p.PRAT_KiGLN_inhNH4, p.PRAT_KiGLN_inhGLU, p.PRAT_KiPRPP_inhIMP, 
        p.PRAT_KiPRPP_inhXMP, p.PRAT_Keq, p.PRAT_Vmax, p.GARS_KmPRA, p.GARS_KmGLY, 
        p.GARS_KmGAR, p.GARS_KmPO4, p.GARS_Keq, p.GARS_Vmax, p.GARTF_KmCHOTHF, 
        p.GARTF_KmGAR, p.GARTF_CHOTHF_inhTHF, p.GARTF_Vmax, p.FGAMS_KmFGAR, 
        p.FGAMS_KmGLN, p.FGAMS_KiGLN_inhGLU, p.FGAMS_KisFGAR_inhGLU, 
        p.FGAMS_KiiFGAR_inhGLU, p.FGAMS_Vmax, p.AIRS_KmFGAM, p.AIRS_KiiFGAM_inhAIR, 
        p.AIRS_KisFGAM_inhAIR, p.AIRS_Vmax, p.CAIRS_KmAIR, p.CAIRS_KmCAIR, 
        p.CAIRS_Keq, p.CAIRS_Vmax, p.SS_KmCAIR, p.SS_KmASP, p.SS_KmSAICAR, 
        p.SS_KmPO4, p.SS_Keq, p.SS_KiCAIR_inhIMP, p.SS_Vmax, p.ADSL_KmSAICAR, 
        p.ADSL_KmFUM, p.ADSL_KmAICAR, p.ADSL_Keq, p.ADSL_Vmax, p.AICARTF_KmCHOTHF, 
        p.AICARTF_KmAICAR, p.AICARTF_Vmax, p.IMPCH_KmFAICAR, p.IMPCH_KmIMP, 
        p.IMPCH_Keq, p.IMPCH_Vmax, p.IMPDH_KmIMP, p.IMPDH_Vmax, p.NT_KmXMP, 
        p.NT_Vmax, p.PNP_KmXao, p.PNP_KmPO4, p.PNP_Vmax, p.XOR_KmXan, 
        p.XOR_KiXAN_inhUrate, p.XOR_Vmax, p.UOD_KmURATE, p.UOD_KmO2, 
        p.UOD_Ki_Urate_inhXAN, p.UOD_Vmax, p.HIUHS_KmHIUH, p.HIUHS_Vmax, 
        p.OHCUD_KmOHCU, p.OHCUD_Vmax, p.ATS_KmOAA, p.ATS_KmGLU, p.ATS_KmASP, 
        p.ATS_KmAKG, p.ATS_KiAKG_inhGLU, p.ATS_KiASP_inhGLU, p.ATS_KiASP_inhOAA, 
        p.ATS_KiAKG_inhOAA, p.ATS_KiOAA_inhOAA, p.ATS_Keq, p.ATS_Vmax
    };
}

const std::array<const char*, kNumMetabolites>& metabolite_names() {
    static const std::array<const char*, kNumMetabolites> names = {
        "GLC", "G6P", "F6P", "FDP", "GAP", "DAP", "BPG", "PGA3", "PGA2", "PEP", 
        "PYR", "GL6P", "PGN", "RB5P", "R5P", "X5P", "E4P", "S7P", "OAA", "MAL", 
        "ACCOA", "CIT", "ACO", "ICIT", "AKG", "GLX", "SUCCOA", "SUC", "FUM", "B", 
        "NH4", "GLU", "GLN", "PRPP", "PHP3", "SRN", "GLY", "PRA", "GAR", "FGAR", 
        "ALN", "THF", "CH2THF", "CHTHF", "CHOTHF", "FGAM", "AIR", "CAIR", "ASP", 
        "SAICAR", "AICAR", "FAICAR", "IMP", "XMP", "XAO", "XAN", "URATE", "HIUH", 
        "OHCU", "ALTN"
    };
    return names;
}

const std::array<const char*, kNumFlux>& reaction_names() {
    static const std::array<const char*, kNumFlux> names = {
        "HKI", "PGI", "PFK", "FBP", "FBA", "TPI", "GDH", "PGK", "GPM", "ENO", 
        "PYK", "PDH", "ZWF", "PGL", "GND", "RPE", "RPI", "TKT1", "TKT2", "TAL", 
        "PRS", "PEPC", "MDH", "MALOut", "GLT", "ACN1", "ACN2", "ICL", "MALS", 
        "ICDH", "LPD", "SK", "SUCOut", "SDH", "FUMOut", "FUMA", "ToNH4", "GS", 
        "GOGAT", "GD", "PRAT", "PGDH", "PSTS", "SHMT", "GARS", "GARTF", "FGAMS", 
        "ALTSS", "AGT", "MTHFR", "MTHFD", "GLYDC", "AIRS", "CAIRS", "SS", "ATS", 
        "ADSL", "AICARTF", "IMPCH", "IMPDH", "GLYsink", "NT", "PNP", "XOR", "UOD", 
        "HIUHS", "OHCUD", "ALTNOut"
    };
    return names;
}

}  // namespace nodmodel
