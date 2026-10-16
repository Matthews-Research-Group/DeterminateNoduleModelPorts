#include "nodmodel/gcgn.hpp"

namespace nodmodel {

double gcgn(const Flux& v) {
    const double CO2fluxout = v[14] + v[11] + v[29] + v[30] + v[23] * 4 +
                              v[32] * 4 + v[34] * 4 + v[60] * 2 + v[66];
    const double CO2fluxin = v[53] + v[21];
    const double CO2efflux = CO2fluxout - CO2fluxin;
    const double NH4fluxout = v[67];
    return 12 * CO2efflux / (14 * 4 * NH4fluxout);
}

}  // namespace nodmodel
