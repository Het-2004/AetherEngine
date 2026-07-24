#pragma once

#include <string>
#include <functional>

struct GLFWwindow;

namespace Aether
{
    class GraphicsContext;

    struct WindowProps
    {
        std::string Title = "Aether Engine";
        uint32_t Width = 1280;
        uint32_t Height = 720;
        bool VSync = true;

        WindowProps() = default;

        WindowProps(
            const std::string& title,
            uint32_t width = 1280,
            uint32_t height = 720)
            : Title(title),
            Width(width),
            Height(height)
        {
        }
    };

    class Window
    {
    public:

        using EventCallbackFn = std::function<void()>;

    public:

        Window(const WindowProps& props = WindowProps());
        ~Window();

        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;

        //--------------------------------------------------
        // Window
        //--------------------------------------------------

        void OnUpdate();

        uint32_t GetWidth() const;
        uint32_t GetHeight() const;

        void SetTitle(const std::string& title);

        void SetVSync(bool enabled);
        bool IsVSync() const;

        bool ShouldClose() const;
        void Close();

        //--------------------------------------------------
        // Native
        //--------------------------------------------------

        GLFWwindow* GetNativeWindow() const;

        //--------------------------------------------------
        // Graphics
        //--------------------------------------------------

        GraphicsContext* GetGraphicsContext() const;

    private:

        void Init(const WindowProps& props);
        void Shutdown();

    private:

        GLFWwindow* m_Window = nullptr;

        GraphicsContext* m_Context = nullptr;

        struct WindowData
        {
            std::string Title;

            uint32_t Width = 0;
            uint32_t Height = 0;

            bool VSync = true;
        };

        WindowData m_Data;
    };
}