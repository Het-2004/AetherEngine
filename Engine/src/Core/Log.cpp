#include "Aether/Core/Log.h"

#include <spdlog/sinks/stdout_color_sinks.h>

namespace Aether
{
    std::shared_ptr<spdlog::logger> Log::s_CoreLogger;
    std::shared_ptr<spdlog::logger> Log::s_ClientLogger;

    void Log::Init()
    {
        // Enable colored output
        spdlog::set_pattern("%^[%T] %n: %v%$");

        // Engine Logger
        s_CoreLogger = spdlog::stdout_color_mt("AETHER");
        s_CoreLogger->set_level(spdlog::level::trace);

        // Client Logger
        s_ClientLogger = spdlog::stdout_color_mt("APP");
        s_ClientLogger->set_level(spdlog::level::trace);

        AE_CORE_INFO("Logger Initialized.");
    }
}