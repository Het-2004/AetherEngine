#pragma once

#include <memory>
#include <string>

namespace Aether
{
    class Application;

    /**
     * ------------------------------------------------------------
     * Aether Engine
     * ------------------------------------------------------------
     * Main engine singleton.
     * Responsible for initializing and shutting down every engine
     * subsystem.
     * ------------------------------------------------------------
     */

    class Engine
    {
    public:

        // Returns the global engine instance.
        static Engine& Get();

        // Initializes all engine subsystems.
        bool Initialize();

        // Starts the application.
        void Run();

        // Shuts down all engine systems.
        void Shutdown();

        // Returns whether the engine is running.
        bool IsRunning() const;

        // Sets the active application.
        void SetApplication(std::unique_ptr<Application> application);

        // Gets the active application.
        Application* GetApplication();

    private:

        Engine();
        ~Engine();

        Engine(const Engine&) = delete;
        Engine& operator=(const Engine&) = delete;

    private:

        static Engine* s_Instance;

        bool m_Running = false;

        std::unique_ptr<Application> m_Application;
    };
}