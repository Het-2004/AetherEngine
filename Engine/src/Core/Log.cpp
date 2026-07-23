#include "Aether/Core/Log.h"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>

#ifdef _WIN32
#include <Windows.h>
#endif

namespace Aether
{
#ifdef _WIN32
    static HANDLE s_ConsoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
#endif

    void Log::SetConsoleColor(unsigned short color)
    {
#ifdef _WIN32
        SetConsoleTextAttribute(s_ConsoleHandle, color);
#endif
    }

    void Log::ResetConsoleColor()
    {
#ifdef _WIN32
        SetConsoleTextAttribute(s_ConsoleHandle, 7);
#endif
    }

    std::string Log::GetTimeString()
    {
        auto now = std::chrono::system_clock::now();
        std::time_t t = std::chrono::system_clock::to_time_t(now);

        std::tm localTime{};

#ifdef _WIN32
        localtime_s(&localTime, &t);
#else
        localTime = *std::localtime(&t);
#endif

        std::ostringstream ss;
        ss << std::put_time(&localTime, "%H:%M:%S");
        return ss.str();
    }

    void Log::Print(
        const char* level,
        unsigned short color,
        const std::string& message)
    {
        SetConsoleColor(color);

        std::cout
            << "["
            << GetTimeString()
            << "] ["
            << level
            << "] "
            << message
            << std::endl;

        ResetConsoleColor();
    }

    void Log::Trace(const std::string& message)
    {
        Print("TRACE", 8, message);
    }

    void Log::Debug(const std::string& message)
    {
        Print("DEBUG", 11, message);
    }

    void Log::Info(const std::string& message)
    {
        Print("INFO ", 10, message);
    }

    void Log::Warn(const std::string& message)
    {
        Print("WARN ", 14, message);
    }

    void Log::Error(const std::string& message)
    {
        Print("ERROR", 12, message);
    }

    void Log::Fatal(const std::string& message)
    {
        Print("FATAL", 79, message);
    }
}