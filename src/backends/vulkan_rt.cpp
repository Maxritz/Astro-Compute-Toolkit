#include "../../include/backends/vulkan_rt.h"
#include "../../include/backends/cpu_fallback.h"
#include <iostream>

namespace astro
{

    VulkanRT::VulkanRT()
    {
        init();
    }

    VulkanRT::~VulkanRT()
    {
        // cleanup
    }

    void VulkanRT::init()
    {
        // minimal stub: print info
        std::cout << "[VulkanRT] initializing (stub, using CPU)" << std::endl;
        initialized_ = true;
    }

    std::vector<KNNResult> VulkanRT::search(const std::vector<StarRecord> &stars,
                                            const Vec3 &query,
                                            int k)
    {
        if (!initialized_)
            init();
        std::cout << "[VulkanRT] performing k-NN search via CPU fallback" << std::endl;
        // just call CPU fallback for now
        CPUFallback cpu;
        return cpu.search(stars, query, k);
    }

}