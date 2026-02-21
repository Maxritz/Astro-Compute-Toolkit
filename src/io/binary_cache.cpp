#include "../../include/io/binary_cache.h"
#include <fstream>
#include <vector>
#include <string>

namespace astro
{

    bool BinaryCache::save(const std::string &path, const std::vector<StarRecord> &stars)
    {
        std::ofstream ofs(path, std::ios::binary);
        if (!ofs)
            return false;
        size_t n = stars.size();
        ofs.write(reinterpret_cast<const char *>(&n), sizeof(n));
        for (const auto &s : stars)
        {
            size_t idlen = s.id.size();
            ofs.write(reinterpret_cast<const char *>(&idlen), sizeof(idlen));
            ofs.write(s.id.data(), idlen);
            ofs.write(reinterpret_cast<const char *>(&s.pos.x), sizeof(double));
            ofs.write(reinterpret_cast<const char *>(&s.pos.y), sizeof(double));
            ofs.write(reinterpret_cast<const char *>(&s.pos.z), sizeof(double));
            ofs.write(reinterpret_cast<const char *>(&s.mag), sizeof(double));
        }
        return true;
    }

    std::vector<StarRecord> BinaryCache::load(const std::string &path)
    {
        std::vector<StarRecord> stars;
        std::ifstream ifs(path, std::ios::binary);
        if (!ifs)
            return stars;
        size_t n;
        ifs.read(reinterpret_cast<char *>(&n), sizeof(n));
        for (size_t i = 0; i < n; ++i)
        {
            StarRecord s;
            size_t idlen;
            ifs.read(reinterpret_cast<char *>(&idlen), sizeof(idlen));
            s.id.resize(idlen);
            ifs.read(&s.id[0], idlen);
            ifs.read(reinterpret_cast<char *>(&s.pos.x), sizeof(double));
            ifs.read(reinterpret_cast<char *>(&s.pos.y), sizeof(double));
            ifs.read(reinterpret_cast<char *>(&s.pos.z), sizeof(double));
            ifs.read(reinterpret_cast<char *>(&s.mag), sizeof(double));
            stars.push_back(s);
        }
        return stars;
    }

} // namespace astro
