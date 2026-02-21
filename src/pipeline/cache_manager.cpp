#include "../../include/pipeline/cache_manager.h"

namespace astro
{

    void CacheManager::put(const std::string &key, const std::any &value)
    {
        cache_[key] = value;
    }

    std::any CacheManager::get(const std::string &key) const
    {
        auto it = cache_.find(key);
        if (it != cache_.end())
            return it->second;
        return {};
    }

    bool CacheManager::exists(const std::string &key) const
    {
        return cache_.count(key) > 0;
    }

}