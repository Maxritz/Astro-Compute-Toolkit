#pragma once
#include <string>
#include <memory>

namespace astro
{

    class Config
    {
    public:
        Config();
        bool load(const std::string &filename);
        std::string get(const std::string &key, const std::string &def = "") const;
        int get_int(const std::string &key, int def = 0) const;
        double get_double(const std::string &key, double def = 0.0) const;

    private:
        struct Impl;
        std::unique_ptr<Impl> impl_;
    };

} // namespace astro
