#include "../../include/pipeline/task_scheduler.h"

namespace astro
{

    void TaskScheduler::schedule(const std::function<void()> &fn)
    {
        threads_.emplace_back(fn);
    }

    void TaskScheduler::wait_all()
    {
        for (auto &t : threads_)
            if (t.joinable())
                t.join();
        threads_.clear();
    }

}