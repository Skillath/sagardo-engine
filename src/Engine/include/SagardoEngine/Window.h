#ifndef SAGARDOENGINE_WINDOW_H
#define SAGARDOENGINE_WINDOW_H

#include <string>
#include <GLFW/glfw3.h>
#include "IRenderTarget.h"

namespace SagardoEngine
{
    struct WindowOptions
    {        
        bool IsFullscreen = false;
        bool IsResizable = true;
        bool IsVSyncActivated = true;
    };
    
    class Window final : public IRenderTarget
    {
    private:
        unsigned int _width;
        unsigned int _height;
        std::string _title;

        const WindowOptions _options;

        GLFWwindow* _glfwWindow = nullptr;
    public:
        Window(
            unsigned int width,
            unsigned int height,
            std::string_view title,
            WindowOptions windowOptions = WindowOptions());

        void SetWindowTitle(const std::string_view& title);

        void Resize(unsigned int width, unsigned int height) const;
        
        ~Window() override;

        void Bind() override;
        void Unbind() override;
        void SwapBuffers() override;
        [[nodiscard]] unsigned int GetWidth() const override { return _width; }
        [[nodiscard]] unsigned int GetHeight() const override { return _height; }
        void SetTitle(std::string_view title) override;

        GLFWwindow* GetHandler() const;

    private:
        static void FramebufferSizeThunk(GLFWwindow* win, int width, int height); // non-capturing
        void OnFramebufferResized(int width, int height);                         // instance handler
    };
} // SagardoEngine

#endif //SAGARDOENGINE_WINDOW_H