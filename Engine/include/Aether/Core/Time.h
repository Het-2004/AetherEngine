#pragma once

#include <chrono>
#include <cstdint>

namespace Aether
{
    class Time
    {
    public:
        // Initialize the timer.
        static void Init();

        // Update once per frame.
        static void Update();

        // Seconds between current and previous frame.
        static float GetDeltaTime();

        // Total engine running time (seconds).
        static float GetTime();

        // Frames rendered since startup.
        static uint64_t GetFrameCount();

        // Current FPS.
        static float GetFPS();

    private:
        using Clock = std::chrono::high_resolution_clock;
        using TimePoint = Clock::time_point;

        static TimePoint s_StartTime;
        static TimePoint s_LastFrameTime;

        static float s_DeltaTime;
        static float s_TotalTime;
        static float s_FPS;

        static uint64_t s_FrameCount;
    };
}