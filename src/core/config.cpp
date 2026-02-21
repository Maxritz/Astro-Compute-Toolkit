#include "../../include/core/config.h"
#include <unordered_map>
#include <fstream>
#include <sstream>

namespace astro
{

    struct Config::Impl
    {
        // simple key=value store
        std::unordered_map<std::string, std::string> data;
    };

    Config::Config() : impl_(new Impl) {}

    bool Config::load(const std::string &filename)
    {
        std::ifstream in(filename);
        if (!in)
            return false;
        std::string line;
        while (std::getline(in, line))
        {
            // ignore comments and empty lines
            if (line.empty() || line[0] == '#')
                continue;
            auto pos = line.find('=');
            if (pos == std::string::npos)
                continue;
            std::string key = line.substr(0, pos);
            std::string val = line.substr(pos + 1);
            impl_->data[key] = val;
        }
        return true;
    }

    std::string Config::get(const std::string &key, const std::string &def) const
    {
        auto it = impl_->data.find(key);
        if (it != impl_->data.end())
            return it->second;
        return def;
    }
    int Config::get_int(const std::string &key, int def) const
    {
        auto it = impl_->data.find(key);
        if (it != impl_->data.end())
        {
            try
            {
                return std::stoi(it->second);
            }
            catch (...)
            {
            }
        }
        return def;
    }
    double Config::get_double(const std::string &key, double def) const
    {
        auto it = impl_->data.find(key);
        if (it != impl_->data.end())
        {
            try
            {
                return std::stod(it->second);
            }
            catch (...)
            {
            }
        }
        return def;
    }

} // namespace astro
