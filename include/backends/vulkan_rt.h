#pragma once
#include "backend_base.h"
#include <vector>

namespace astro
{

    class VulkanRT : public Backend
    {
    public:
        VulkanRT();
        ~VulkanRT();
        std::vector<KNNResult> search(const std::vector<StarRecord> &stars,
                                      const Vec3 &query,
                                      int k) override;

    private:
        // handle to Vulkan device etc.
        bool initialized_ = false;
        void init();
    };

}