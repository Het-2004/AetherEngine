#include <GLFW/glfw3.h>

#include "Aether/Core/Time.h"

namespace Aether
{
    float Time::s_DeltaTime = 0.0f;
    float Time::s_LastFrame = 0.0f;
    float Time::s_Time = 0.0f;

    void Time::Update()
    {
        s_Time = static_cast<float>(glfwGetTime());

        s_DeltaTime = s_Time - s_LastFrame;

        s_LastFrame = s_Time;
    }

    float Time::GetDeltaTime()
    {
        return s_DeltaTime;
    }

    float Time::GetTime()
    {
        return s_Time;
    }
}