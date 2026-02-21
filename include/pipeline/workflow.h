#pragma once
#include <functional>
#include <vector>
#include <unordered_map>
#include <string>

namespace astro
{

    class Workflow
    {
    public:
        using Task = std::function<void()>;
        void add_task(const std::string &name, Task task, const std::vector<std::string> &deps = {});
        void run();

    private:
        std::unordered_map<std::string, Task> tasks_;
        std::unordered_map<std::string, std::vector<std::string>> deps_;
    };

}