#pragma once

#include <array>
#include <cstddef>

#include "nodmodel/vmaxvalues.hpp"

/**
 * @file kineticparams.hpp
 * @brief Kinetic parameters (Km, Ki, Keq, ...) of the nodule model.
 */

namespace nodmodel {

/**
 * @brief Complete set of kinetic parameters, derived from a Vmax set.
 *
 * Field names follow the MATLAB `kineticparams(Vmax)` struct. Most members are
 * Michaelis constants (mM), inhibition constants (mM) or equilibrium constants
 * (dimensionless); the `*_Vmax` members are copied from the supplied Vmax.
 * Use param_values() to flatten the struct into a fixed, nameable order.
 */
struct Params {
    double constant_CoA;
    double NH4_MALratio;
    double NH4_GLYratio;
    double SourceMAL_KmMAL;
    double SourceMAL_Vmax;
    double SourceMAL_Keq;
    double SourceSUC_KmSUC;
    double SourceSUC_Vmax;
    double SourceFUM_KmFUM;
    double SourceFUM_Vmax;
    double ToNH4_KmB;
    double ToNH4_Vmax;
    double ALTNOut_Km;
    double ALTNOut_Vmax;
    double HKI_KmGLC;
    double HKI_KmG6P;
    double HKI_Keq;
    double HKI_Vmax;
    double PGI_KmG6P;
    double PGI_KmF6P;
    double PGI_Keq;
    double PGI_KiG6P_inh6PG;
    double PGI_Vmax;
    double PFK_KmF6P;
    double PFK_Vmax;
    double FBP_KmFDP;
    double FBP_Vmax;
    double FBA_KmFDP;
    double FBA_KmGAP;
    double FBA_KmDAP;
    double FBA_Keq;
    double FBA_KiFDP_inhR5P;
    double FBA_Vmax;
    double TPI_KmDAP;
    double TPI_KmGAP;
    double TPI_Ki3PG;
    double TPI_KiPEP;
    double TPI_Keq;
    double TPI_Vmax;
    double GDH_KmGAP;
    double GDH_KmPO4;
    double GDH_KmBPG;
    double GDH_Keq;
    double GDH_Vmax;
    double PGK_KmBPG;
    double PGK_KmPGA3;
    double PGK_Keq;
    double PGK_Vmax;
    double GPM_KmPGA3;
    double GPM_KmPGA2;
    double GPM_Keq;
    double GPM_Vmax;
    double ENO_KmPGA2;
    double ENO_KmPEP;
    double ENO_Keq;
    double ENO_Vmax;
    double PYK_KmPEP;
    double PYK_Vmax;
    double PDH_KmPYR;
    double PDH_KmCoA;
    double PDH_KiPYR;
    double PDH_Vmax;
    double ZWF_KmG6P;
    double ZWF_KiG6P_inhNH4;
    double ZWF_KmGL6P;
    double ZWF_Keq;
    double ZWF_KdG6P;
    double ZWF_KdGL6P;
    double ZWF_Vmax;
    double PGL_KmGL6P;
    double PGL_KmPGN;
    double PGL_Keq;
    double PGL_KiG6P;
    double PGL_Vmax;
    double GND_KmPGN;
    double GND_KmRB5P;
    double GND_KdRB5P;
    double GND_Keq;
    double GND_Vmax;
    double RPI_KmRB5P;
    double RPI_KmR5P;
    double RPI_Keq;
    double RPI_KiR5P_inhE4P;
    double RPI_KiRB5P_inhE4P;
    double RPI_KiR5P_inhGAP;
    double RPI_KiR5P_inhPGA3;
    double RPI_KiR5P_InhPGN;
    double RPI_Vmax;
    double RPE_KmX5P;
    double RPE_KmRB5P;
    double RPE_Keq;
    double RPE_Vmax;
    double TAL_Keq;
    double TAL_KmF6P;
    double TAL_KmE4P;
    double TAL_KmS7P;
    double TAL_KmGAP;
    double TAL_Vmax;
    double TKT1_Keq;
    double TKT1_KmP5P;
    double TKT2_KmP5P;
    double TKT1_KmGAP;
    double TKT1_KmF6P;
    double TKT1_Vmax;
    double TKT2_Keq;
    double TKT2_KmS7P;
    double TKT2_KmGAP;
    double TKT2_Vmax;
    double PEPC_KmPEP;
    double PEPC_KiMAL;
    double PEPC_KiGLU;
    double PEPC_KiASP;
    double PEPC_Vmax;
    double GLT_KmACCOA;
    double GLT_KmOAA;
    double GLT_KmCIT;
    double GLT_KmCOA;
    double GLT_KiOAA_inhOAA;
    double GLT_KiOAA_inh2kg;
    double GLT_Keq;
    double GLT_Vmax;
    double ACN1_KmCIT;
    double ACN1_KmACO;
    double ACN1_Keq;
    double ACN1_Vmax;
    double ACN2_KmACO;
    double ACN2_KmICIT;
    double ACN2_Keq;
    double ACN2_Vmax;
    double ICD_KmICIT;
    double ICD_KmAKG;
    double ICD_Ki2kg_inhICIT;
    double ICD_Keq;
    double ICD_Vmax;
    double LPD_KmAKG;
    double LPD_Vmax;
    double SK_KmSUCCOA;
    double SK_KmPO4;
    double SK_KmSUC;
    double SK_KmCOA;
    double SK_Keq;
    double SK_Vmax;
    double SDH_KmSUC;
    double SDH_KmFUM;
    double SDH_KiSUC_inhOAA;
    double SDH_Keq;
    double SDH_Vmax;
    double FUMA_KmFUM;
    double FUMA_KmMAL;
    double KiFUM_inhPEP;
    double KiFUM_inhPYR;
    double KiFUM_inhCIT;
    double KiFUM_inhAkg;
    double KiFUM_inhOAA;
    double FUMA_Keq;
    double FUMA_Vmax;
    double MDH_KmOAA;
    double MDH_KmMAL;
    double MDH_Keq;
    double MDH_Vmax;
    double ICL_KmICIT;
    double ICL_Vmax;
    double MALS_KmMAL;
    double MALS_KmACCOA;
    double MALS_KmGLX;
    double MALS_KiGLX_inhPYR;
    double MALS_KiGLX_inhOAA;
    double MALS_Keq;
    double MALS_Vmax;
    double GD_KmAKG;
    double GD_KmNH4;
    double GD_KmGLU;
    double GD_Ki_2kg_inhGLU;
    double GD_Keq;
    double GD_Vmax;
    double GS_KmGLU;
    double GS_KmNH4;
    double GS_KmGLN;
    double GS_Ki_GLU_inhGLN;
    double GS_Ki_NH4_inhGLN;
    double GS_Ki_GLN_InhALN;
    double GS_Ki_GLN_InhGLY;
    double GS_Keq;
    double GS_Vmax;
    double GOGAT_KmAKG;
    double GOGAT_KmGLN;
    double GOGAT_KiAKG_inhGLU;
    double GOGAT_KiAKG_inhOAA;
    double GOGAT_KiAKG_inhASP;
    double GOGAT_Vmax;
    double AGT_KmALN;
    double AGT_KmGLX;
    double AGT_KmPYR;
    double AGT_KmGLY;
    double AGT_KiGLX_inhPYR;
    double AGT_KiALN_inhPYR_Kis;
    double AGT_KiALN_inhPYR_Kii;
    double AGT_Keq;
    double AGT_Vmax;
    double ALTSS_KmPYR;
    double ALTSS_KmGLU;
    double ALTSS_KmALN;
    double ALTSS_KmAKG;
    double ALTSS_Keq;
    double ALTSS_Vmax;
    double PGDH_Km3PG;
    double PGDH_Km3PHP;
    double PGDH_Keq;
    double PGDH_Vmax;
    double PSTS_Km3PHP;
    double PSTS_KmGLU;
    double PSTS_KmSerine;
    double PSTS_KmAKG;
    double PSTS_Keq;
    double PSTS_Vmax;
    double SHMT_KmSerine;
    double SHMT_KmTHF;
    double SHMT_KmGLY;
    double SHMT_KmCH2THF;
    double SHMT_KiSRN_inhGLY;
    double SHMT_KiTHF_inhCH2THF;
    double SHMT_Keq;
    double SHMT_Vmax;
    double MTHFR_KmCH2THF;
    double MTHFR_KiCH2THF;
    double MTHFR_Vmax;
    double MTHFD_KmCHTHF;
    double MTHFD_Vmax;
    double GLYDC_KmGLY;
    double GLYDC_KmTHF;
    double GLYDC_KiGLY_inhSRN;
    double GLYDC_Vmax;
    double PRS_KmR5P;
    double PRS_KmPRPP;
    double PRS_KisR5P_inhPRPP;
    double PRS_KiiR5P_inhPRPP;
    double PRS_Keq;
    double PRS_Vmax;
    double PRAT_KmGLN;
    double PRAT_KmPRPP;
    double PRAT_KmPRA;
    double PRAT_KmGLU;
    double PRAT_KiGLN_inhNH4;
    double PRAT_KiGLN_inhGLU;
    double PRAT_KiPRPP_inhIMP;
    double PRAT_KiPRPP_inhXMP;
    double PRAT_Keq;
    double PRAT_Vmax;
    double GARS_KmPRA;
    double GARS_KmGLY;
    double GARS_KmGAR;
    double GARS_KmPO4;
    double GARS_Keq;
    double GARS_Vmax;
    double GARTF_KmCHOTHF;
    double GARTF_KmGAR;
    double GARTF_CHOTHF_inhTHF;
    double GARTF_Vmax;
    double FGAMS_KmFGAR;
    double FGAMS_KmGLN;
    double FGAMS_KiGLN_inhGLU;
    double FGAMS_KisFGAR_inhGLU;
    double FGAMS_KiiFGAR_inhGLU;
    double FGAMS_Vmax;
    double AIRS_KmFGAM;
    double AIRS_KiiFGAM_inhAIR;
    double AIRS_KisFGAM_inhAIR;
    double AIRS_Vmax;
    double CAIRS_KmAIR;
    double CAIRS_KmCAIR;
    double CAIRS_Keq;
    double CAIRS_Vmax;
    double SS_KmCAIR;
    double SS_KmASP;
    double SS_KmSAICAR;
    double SS_KmPO4;
    double SS_Keq;
    double SS_KiCAIR_inhIMP;
    double SS_Vmax;
    double ADSL_KmSAICAR;
    double ADSL_KmFUM;
    double ADSL_KmAICAR;
    double ADSL_Keq;
    double ADSL_Vmax;
    double AICARTF_KmCHOTHF;
    double AICARTF_KmAICAR;
    double AICARTF_Vmax;
    double IMPCH_KmFAICAR;
    double IMPCH_KmIMP;
    double IMPCH_Keq;
    double IMPCH_Vmax;
    double IMPDH_KmIMP;
    double IMPDH_Vmax;
    double NT_KmXMP;
    double NT_Vmax;
    double PNP_KmXao;
    double PNP_KmPO4;
    double PNP_Vmax;
    double XOR_KmXan;
    double XOR_KiXAN_inhUrate;
    double XOR_Vmax;
    double UOD_KmURATE;
    double UOD_KmO2;
    double UOD_Ki_Urate_inhXAN;
    double UOD_Vmax;
    double HIUHS_KmHIUH;
    double HIUHS_Vmax;
    double OHCUD_KmOHCU;
    double OHCUD_Vmax;
    double ATS_KmOAA;
    double ATS_KmGLU;
    double ATS_KmASP;
    double ATS_KmAKG;
    double ATS_KiAKG_inhGLU;
    double ATS_KiASP_inhGLU;
    double ATS_KiASP_inhOAA;
    double ATS_KiAKG_inhOAA;
    double ATS_KiOAA_inhOAA;
    double ATS_Keq;
    double ATS_Vmax;
};

inline constexpr std::size_t kNumParams = 320;

/**
 * @brief Compute all kinetic parameters for the given Vmax set.
 * @param vmax Maximal reaction rates (see vmaxvalues()).
 * @return Fully populated Params struct.
 */
Params kineticparams(const Vmax& vmax);

/**
 * @brief Field names of Params, in param_values() order.
 * @return Reference to the fixed array of `kNumParams` names.
 */
const std::array<const char*, kNumParams>& param_names();

/**
 * @brief Flatten a Params struct into a fixed-order array.
 * @param params Struct to flatten.
 * @return Values ordered exactly like param_names().
 */
std::array<double, kNumParams> param_values(const Params& params);

}  // namespace nodmodel
