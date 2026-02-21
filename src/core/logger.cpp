#include "../../include/core/logger.h"
#include <iostream>
#include <atomic>

namespace astro
{

    namespace
    {
        std::atomic<LogLevel> g_level{LogLevel::Info};
        std::mutex g_mutex;
        const char *level_str(LogLevel l)
        {
            switch (l)
            {
            case LogLevel::Debug:
                return "DEBUG";
            case LogLevel::Info:
                return "INFO";
            case LogLevel::Warn:
                return "WARN";
            case LogLevel::Error:
                return "ERROR";
            }
            return "?";
        }
    }

    void Logger::set_level(LogLevel level)
    {
        g_level = level;
    }

    void Logger::log(LogLevel level, const std::string &msg)
    {
        if (level < g_level)
            return;
        std::lock_guard<std::mutex> lock(g_mutex);
        std::cerr << "[" << level_str(level) << "] " << msg << std::endl;
    }
    void Logger::debug(const std::string &msg) { log(LogLevel::Debug, msg); }
    void Logger::info(const std::string &msg) { log(LogLevel::Info, msg); }
    void Logger::warn(const std::string &msg) { log(LogLevel::Warn, msg); }
    void Logger::error(const std::string &msg) { log(LogLevel::Error, msg); }

} // namespace astro
