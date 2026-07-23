#pragma once

#include <string>

namespace Aether
{
    class Log
    {
    public:
        static void Trace(const std::string& message);
        static void Debug(const std::string& message);
        static void Info(const std::string& message);
        static void Warn(const std::string& message);
        static void Error(const std::string& message);
        static void Fatal(const std::string& message);

    private:
        static void SetConsoleColor(unsigned short color);
        static void ResetConsoleColor();

        static std::string GetTimeString();

        static void Print(
            const char* level,
            unsigned short color,
            const std::string& message);
    };
}

#define AE_TRACE(message) ::Aether::Log::Trace(message)
#define AE_DEBUG(message) ::Aether::Log::Debug(message)
#define AE_INFO(message)  ::Aether::Log::Info(message)
#define AE_WARN(message)  ::Aether::Log::Warn(message)
#define AE_ERROR(message) ::Aether::Log::Error(message)
#define AE_FATAL(message) ::Aether::Log::Fatal(message)