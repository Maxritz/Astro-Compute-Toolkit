#include "../../include/pipeline/workflow.h"
#include <queue>
#include <set>

namespace astro
{

    void Workflow::add_task(const std::string &name, Task task, const std::vector<std::string> &deps)
    {
        tasks_[name] = task;
        deps_[name] = deps;
    }

    void Workflow::run()
    {
        std::set<std::string> done;
        bool progress = true;
        while (done.size() < tasks_.size() && progress)
        {
            progress = false;
            for (auto &p : tasks_)
            {
                const auto &name = p.first;
                if (done.count(name))
                    continue;
                bool ready = true;
                for (auto &d : deps_[name])
                    if (!done.count(d))
                    {
                        ready = false;
                        break;
                    }
                if (ready)
                {
                    p.second();
                    done.insert(name);
                    progress = true;
                }
            }
        }
    }

}