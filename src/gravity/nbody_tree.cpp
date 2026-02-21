#include "../../include/gravity/nbody_tree.h"
#include <cmath>
#include <memory>
#include <array>
#include <algorithm> // for std::min/std::max

namespace astro
{

    struct OctreeNode
    {
        Vec3 center;
        Vec3 com; // center of mass
        double mass = 0;
        double size = 0;
        std::vector<int> indices;
        std::unique_ptr<OctreeNode> children[8];
    };

    static int child_index(const Vec3 &center, const Vec3 &pos)
    {
        int idx = 0;
        if (pos.x > center.x)
            idx |= 1;
        if (pos.y > center.y)
            idx |= 2;
        if (pos.z > center.z)
            idx |= 4;
        return idx;
    }

    static std::unique_ptr<OctreeNode> build_tree(const std::vector<Vec3> &pos, const std::vector<double> &mass, const std::vector<int> &inds, const Vec3 &center, double size)
    {
        auto node = std::make_unique<OctreeNode>();
        node->center = center;
        node->size = size;
        node->indices = inds;
        // compute mass and com
        Vec3 com{0, 0, 0};
        double msum = 0;
        for (int i : inds)
        {
            msum += mass[i];
            com.x += mass[i] * pos[i].x;
            com.y += mass[i] * pos[i].y;
            com.z += mass[i] * pos[i].z;
        }
        if (msum > 0)
        {
            com.x /= msum;
            com.y /= msum;
            com.z /= msum;
        }
        node->mass = msum;
        node->com = com;
        if (inds.size() <= 1)
            return node;
        // subdivide
        std::array<std::vector<int>, 8> child_inds;
        for (int i : inds)
        {
            int ci = child_index(center, pos[i]);
            child_inds[ci].push_back(i);
        }
        double h = size / 2;
        for (int ci = 0; ci < 8; ++ci)
        {
            if (child_inds[ci].empty())
                continue;
            Vec3 c = center;
            c.x += (ci & 1 ? h / 2 : -h / 2);
            c.y += (ci & 2 ? h / 2 : -h / 2);
            c.z += (ci & 4 ? h / 2 : -h / 2);
            node->children[ci] = build_tree(pos, mass, child_inds[ci], c, h);
        }
        return node;
    }

    static void accumulate_acc(const OctreeNode *node, const Vec3 &query, double qmass, Vec3 &acc, double theta, double G)
    {
        if (!node || node->mass == 0)
            return;
        double dx = node->com.x - query.x;
        double dy = node->com.y - query.y;
        double dz = node->com.z - query.z;
        double r2 = dx * dx + dy * dy + dz * dz + 1e-12;
        double r = sqrt(r2);
        if ((node->size / r) < theta || node->indices.size() <= 1)
        {
            double invr3 = 1.0 / (r2 * r);
            double factor = G * node->mass * invr3;
            acc.x += dx * factor;
            acc.y += dy * factor;
            acc.z += dz * factor;
        }
        else
        {
            for (int i = 0; i < 8; ++i)
                if (node->children[i])
                    accumulate_acc(node->children[i].get(), query, qmass, acc, theta, G);
        }
    }

    void NBodyTree::compute_accelerations(const std::vector<Vec3> &positions,
                                          const std::vector<double> &masses,
                                          std::vector<Vec3> &accelerations,
                                          double theta,
                                          double G)
    {
        size_t n = positions.size();
        accelerations.assign(n, {0, 0, 0});
        if (n == 0)
            return;
        // find bounding cube
        Vec3 min = positions[0], max = positions[0];
        for (const auto &p : positions)
        {
            min.x = std::min(min.x, p.x);
            min.y = std::min(min.y, p.y);
            min.z = std::min(min.z, p.z);
            max.x = std::max(max.x, p.x);
            max.y = std::max(max.y, p.y);
            max.z = std::max(max.z, p.z);
        }
        Vec3 center{(min.x + max.x) / 2, (min.y + max.y) / 2, (min.z + max.z) / 2};
        double size = std::max({max.x - min.x, max.y - min.y, max.z - min.z});
        std::vector<int> inds(n);
        for (int i = 0; i < (int)n; ++i)
            inds[i] = i;
        auto root = build_tree(positions, masses, inds, center, size);
        for (int i = 0; i < (int)n; ++i)
        {
            accumulate_acc(root.get(), positions[i], masses[i], accelerations[i], theta, G);
        }
    }

} // namespace astro
