#include "../../include/gravity/orbit_integration.h"
#include "../../include/gravity/nbody_direct.h" // reuse acceleration

namespace astro
{

    static void compute_acc(const std::vector<Vec3> &pos,
                            const std::vector<double> &masses,
                            std::vector<Vec3> &acc,
                            double G)
    {
        NBodyDirect::compute_accelerations(pos, masses, acc, G);
    }

    void OrbitIntegrator::rk4_step(std::vector<Vec3> &pos,
                                   std::vector<Vec3> &vel,
                                   const std::vector<double> &masses,
                                   double dt,
                                   double G)
    {
        int n = pos.size();
        std::vector<Vec3> k1v(n), k1a(n);
        std::vector<Vec3> k2v(n), k2a(n);
        std::vector<Vec3> k3v(n), k3a(n);
        std::vector<Vec3> k4v(n), k4a(n);
        compute_acc(pos, masses, k1a, G);
        for (int i = 0; i < n; ++i)
        {
            k1v[i] = vel[i];
        }
        // k2
        std::vector<Vec3> pos2(n), vel2(n);
        for (int i = 0; i < n; ++i)
        {
            pos2[i].x = pos[i].x + k1v[i].x * dt / 2;
            pos2[i].y = pos[i].y + k1v[i].y * dt / 2;
            pos2[i].z = pos[i].z + k1v[i].z * dt / 2;
            vel2[i].x = vel[i].x + k1a[i].x * dt / 2;
            vel2[i].y = vel[i].y + k1a[i].y * dt / 2;
            vel2[i].z = vel[i].z + k1a[i].z * dt / 2;
        }
        compute_acc(pos2, masses, k2a, G);
        for (int i = 0; i < n; ++i)
            k2v[i] = vel2[i];
        // k3
        std::vector<Vec3> pos3(n), vel3(n);
        for (int i = 0; i < n; ++i)
        {
            pos3[i].x = pos[i].x + k2v[i].x * dt / 2;
            pos3[i].y = pos[i].y + k2v[i].y * dt / 2;
            pos3[i].z = pos[i].z + k2v[i].z * dt / 2;
            vel3[i].x = vel[i].x + k2a[i].x * dt / 2;
            vel3[i].y = vel[i].y + k2a[i].y * dt / 2;
            vel3[i].z = vel[i].z + k2a[i].z * dt / 2;
        }
        compute_acc(pos3, masses, k3a, G);
        for (int i = 0; i < n; ++i)
            k3v[i] = vel3[i];
        // k4
        std::vector<Vec3> pos4(n), vel4(n);
        for (int i = 0; i < n; ++i)
        {
            pos4[i].x = pos[i].x + k3v[i].x * dt;
            pos4[i].y = pos[i].y + k3v[i].y * dt;
            pos4[i].z = pos[i].z + k3v[i].z * dt;
            vel4[i].x = vel[i].x + k3a[i].x * dt;
            vel4[i].y = vel[i].y + k3a[i].y * dt;
            vel4[i].z = vel[i].z + k3a[i].z * dt;
        }
        compute_acc(pos4, masses, k4a, G);
        for (int i = 0; i < n; ++i)
            k4v[i] = vel4[i];
        // update
        for (int i = 0; i < n; ++i)
        {
            pos[i].x += dt * (k1v[i].x + 2 * k2v[i].x + 2 * k3v[i].x + k4v[i].x) / 6;
            pos[i].y += dt * (k1v[i].y + 2 * k2v[i].y + 2 * k3v[i].y + k4v[i].y) / 6;
            pos[i].z += dt * (k1v[i].z + 2 * k2v[i].z + 2 * k3v[i].z + k4v[i].z) / 6;
            vel[i].x += dt * (k1a[i].x + 2 * k2a[i].x + 2 * k3a[i].x + k4a[i].x) / 6;
            vel[i].y += dt * (k1a[i].y + 2 * k2a[i].y + 2 * k3a[i].y + k4a[i].y) / 6;
            vel[i].z += dt * (k1a[i].z + 2 * k2a[i].z + 2 * k3a[i].z + k4a[i].z) / 6;
        }
    }

} // namespace astro
