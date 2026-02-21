#pragma once
#include <string>
#include <mutex>

namespace astro
{

    enum class LogLevel
    {
        Debug,
        Info,
        Warn,
        Error
    };

    class Logger
    {
    public:
        static void set_level(LogLevel level);
        static void log(LogLevel level, const std::string &msg);
        static void debug(const std::string &msg);
        static void info(const std::string &msg);
        static void warn(const std::string &msg);
        static void error(const std::string &msg);
    };

} // namespace astro
