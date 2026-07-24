#include "Aether/Core/Time.h"

namespace Aether
{
    Time::TimePoint Time::s_StartTime;
    Time::TimePoint Time::s_LastFrameTime;

    float Time::s_DeltaTime = 0.0f;
    float Time::s_TotalTime = 0.0f;
    float Time::s_FPS = 0.0f;

    uint64_t Time::s_FrameCount = 0;

    void Time::Init()
    {
        s_StartTime = Clock::now();
        s_LastFrameTime = s_StartTime;

        s_DeltaTime = 0.0f;
        s_TotalTime = 0.0f;
        s_FPS = 0.0f;
        s_FrameCount = 0;
    }

    void Time::Update()
    {
        TimePoint currentTime = Clock::now();

        std::chrono::duration<float> delta = currentTime - s_LastFrameTime;
        s_DeltaTime = delta.count();

        std::chrono::duration<float> elapsed = currentTime - s_StartTime;
        s_TotalTime = elapsed.count();

        s_LastFrameTime = currentTime;

        ++s_FrameCount;

        if (s_DeltaTime > 0.0f)
            s_FPS = 1.0f / s_DeltaTime;
        else
            s_FPS = 0.0f;
    }

    float Time::GetDeltaTime()
    {
        return s_DeltaTime;
    }

    float Time::GetTime()
    {
        return s_TotalTime;
    }

    uint64_t Time::GetFrameCount()
    {
        return s_FrameCount;
    }

    float Time::GetFPS()
    {
        return s_FPS;
    }
}