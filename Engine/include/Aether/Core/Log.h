#pragma once

#include <memory>

#include <spdlog/spdlog.h>
#include <spdlog/fmt/ostr.h>

namespace Aether
{
    class Log
    {
    public:
        static void Init();

        static std::shared_ptr<spdlog::logger>& GetCoreLogger()
        {
            return s_CoreLogger;
        }

        static std::shared_ptr<spdlog::logger>& GetClientLogger()
        {
            return s_ClientLogger;
        }

    private:
        static std::shared_ptr<spdlog::logger> s_CoreLogger;
        static std::shared_ptr<spdlog::logger> s_ClientLogger;
    };
}

//--------------------------------------------------
// Core Logger Macros
//--------------------------------------------------

#define AE_CORE_TRACE(...)     ::Aether::Log::GetCoreLogger()->trace(__VA_ARGS__)
#define AE_CORE_INFO(...)      ::Aether::Log::GetCoreLogger()->info(__VA_ARGS__)
#define AE_CORE_WARN(...)      ::Aether::Log::GetCoreLogger()->warn(__VA_ARGS__)
#define AE_CORE_ERROR(...)     ::Aether::Log::GetCoreLogger()->error(__VA_ARGS__)
#define AE_CORE_CRITICAL(...)  ::Aether::Log::GetCoreLogger()->critical(__VA_ARGS__)

//--------------------------------------------------
// Client Logger Macros
//--------------------------------------------------

#define AE_TRACE(...)          ::Aether::Log::GetClientLogger()->trace(__VA_ARGS__)
#define AE_INFO(...)           ::Aether::Log::GetClientLogger()->info(__VA_ARGS__)
#define AE_WARN(...)           ::Aether::Log::GetClientLogger()->warn(__VA_ARGS__)
#define AE_ERROR(...)          ::Aether::Log::GetClientLogger()->error(__VA_ARGS__)
#define AE_CRITICAL(...)       ::Aether::Log::GetClientLogger()->critical(__VA_ARGS__)