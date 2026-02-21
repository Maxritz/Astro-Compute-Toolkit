#include "../../include/hydro/riemann_solvers.h"
#include <algorithm>
#include <cmath>

namespace astro
{

    static double sound_speed(const Riemann::State &s, double gamma)
    {
        return sqrt(gamma * s.pressure / s.density);
    }

    Riemann::Flux Riemann::hllc(const State &L, const State &R, double gamma)
    {
        double aL = sound_speed(L, gamma);
        double aR = sound_speed(R, gamma);
        double SL = std::min(L.velocity - aL, R.velocity - aR);
        double SR = std::max(L.velocity + aL, R.velocity + aR);
        double rhoL = L.density, rhoR = R.density;
        double uL = L.velocity, uR = R.velocity;
        double pL = L.pressure, pR = R.pressure;
        double FL_rho = rhoL * uL;
        double FR_rho = rhoR * uR;
        double FL_mom = rhoL * uL * uL + pL;
        double FR_mom = rhoR * uR * uR + pR;
        double EL = pL / (gamma - 1) + 0.5 * rhoL * uL * uL;
        double ER = pR / (gamma - 1) + 0.5 * rhoR * uR * uR;
        double FL_E = uL * (EL + pL);
        double FR_E = uR * (ER + pR);
        if (0 <= SL)
            return {FL_rho, FL_mom, FL_E};
        if (0 >= SR)
            return {FR_rho, FR_mom, FR_E};
        double SM = (pR - pL + rhoL * uL * (SL - uL) - rhoR * uR * (SR - uR)) / (rhoL * (SL - uL) - rhoR * (SR - uR));
        double rhoSL = rhoL * (SL - uL) / (SL - SM);
        double rhoSR = rhoR * (SR - uR) / (SR - SM);
        double pSL = pL + rhoL * (SL - uL) * (SM - uL);
        double pSR = pR + rhoR * (SR - uR) * (SM - uR);
        if (0 <= SM)
        {
            double rho = rhoSL;
            double u = SM;
            double p = pSL;
            double E = EL + (SM - uL) * (rhoSL * SM + pSL / (SM - uL));
            return {rho * u, rho * u * u + p, u * (E + p)};
        }
        else
        {
            double rho = rhoSR;
            double u = SM;
            double p = pSR;
            double E = ER + (SM - uR) * (rhoSR * SM + pSR / (SM - uR));
            return {rho * u, rho * u * u + p, u * (E + p)};
        }
    }

} // namespace astro
