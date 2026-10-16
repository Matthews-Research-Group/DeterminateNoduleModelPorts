#include "nodmodel/vmaxvalues.hpp"

namespace nodmodel {

// Representative Vmax values (mM/s), from MATLAB kineticmodel/Vmaxvalues.m.
Vmax vmaxvalues() {
    Vmax v{};
    v.HKI = 1.4030;
    v.PGI = 39.6214;
    v.PFK = 87.4470;
    v.FBP = 0.6260;
    v.FBA = 145.2675;
    v.TPI = 28.3463;
    v.GDH = 17.2829;
    v.PGK = 28.1421;
    v.GPM = 9.7705;
    v.ENO = 48.7363;
    v.PYK = 8.48;
    v.PDH = 23.7473;

    v.ZWF = 7.6515;
    v.PGL = 15.1955;
    v.GND = 23.1939;
    v.RPI = 35.2822;
    v.RPE = 29.6251;
    v.TKT1 = 44.8547;
    v.TKT2 = 23.6068;
    v.TAL = 194.9490;

    v.PEPC = 182.7443;
    v.MDH = 89.4005;

    v.GLT = 42.8119;
    v.ACN1 = 0.5242;
    v.ACN2 = 33.0352;
    v.ICD = 15.2452;
    v.LPD = 13.8152;
    v.SK = 13.9847;
    v.SDH = 38.9974;
    v.FUMA = 49.2702;

    v.MALOut = 35.1608;
    v.SUCOut = 38.8171;
    v.FUMOut = 34.2317;

    v.ICL = 23.2118;
    v.MALS = 37.7381;

    v.ToNH4 = 35.6552;

    v.GS = 67.4701;
    v.GOGAT = 28.0679;
    v.GD = 39.0702;

    v.ALTSS = 42.6011;
    v.AGT = 34.6567;
    v.ATS = 33.2227;

    v.PGDH = 78.8421;
    v.newPSTS = 48.6037;
    v.SHMT = 50.2165;
    v.MTHFR = 37.0929;
    v.MTHFD = 33.6116;

    v.GLYDC = 15.5885;

    v.PRS = 24.5065;
    v.PRAT = 88.6053;
    v.GARS = 49.8305;
    v.GARTF = 38.6837;
    v.FGAMS = 26.4922;
    v.AIRS = 30.2061;
    v.CAIRS = 41.0892;
    v.SS = 65.5894;
    v.ADSL = 31.8505;
    v.AICARTF = 27.2697;
    v.IMPCH = 34.4853;
    v.IMPDH = 32.2680;
    v.NT = 32.5546;
    v.PNP = 35.3355;
    v.XOR = 27.1451;
    v.UOD = 39.3584;
    v.HIUHS = 37.4714;
    v.OHCUD = 25.9862;
    v.ALTNOut = 44.0429;
    return v;
}

}  // namespace nodmodel
