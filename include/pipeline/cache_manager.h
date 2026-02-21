#pragma once
#include <unordered_map>
#include <string>
#include <any>

namespace astro
{

    class CacheManager
    {
    public:
        void put(const std::string &key, const std::any &value);
        std::any get(const std::string &key) const;
        bool exists(const std::string &key) const;

    private:
        std::unordered_map<std::string, std::any> cache_;
    };

}