#pragma once
#include <functional>
#include <thread>
#include <vector>

namespace astro
{

    class TaskScheduler
    {
    public:
        void schedule(const std::function<void()> &fn);
        void wait_all();

    private:
        std::vector<std::thread> threads_;
    };

}