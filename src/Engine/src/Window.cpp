#include "SagardoEngine/Window.h"

#include <print>

#include "glad/gl.h"
#include "GLFW/glfw3.h"

namespace SagardoEngine
{
    Window::Window(
        const unsigned int width,
        const unsigned int height,
        const std::string_view title,
        const WindowOptions windowOptions) :
        _width(width),
        _height(height),
        _title(title),
        _options(windowOptions)
    {
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif
        
        glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, true);  
        
        _glfwWindow = glfwCreateWindow(
            static_cast<int>(width),
            static_cast<int>(height),
            title.data(),
            nullptr,
            nullptr);

        if (_glfwWindow == nullptr)
        {
            std::print("Failed to create GLFW window");
            glfwTerminate();
            return;
        }

        glfwSwapInterval(_options.IsVSyncActivated);

        /* Make the window's context current */
        glfwMakeContextCurrent(_glfwWindow);

        glfwSetWindowUserPointer(_glfwWindow, this);
        glfwSetFramebufferSizeCallback(_glfwWindow, &Window::FramebufferSizeThunk);
    }

    void Window::SetWindowTitle(const std::string_view& title)
    {
        _title.assign(title);
        glfwSetWindowTitle(_glfwWindow, _title.c_str());
    }

    void Window::Resize(const unsigned int width, const unsigned int height) const
    {
        glfwSetWindowSize(_glfwWindow, static_cast<int>(width), static_cast<int>(height));
    }

    Window::~Window()
    {
        glfwDestroyWindow(_glfwWindow);
        _glfwWindow = nullptr;
    }

    void Window::Bind()
    {
        glfwMakeContextCurrent(_glfwWindow);
    }

    void Window::Unbind()
    {
        glfwMakeContextCurrent(nullptr);
    }

    void Window::SwapBuffers()
    {
        glfwSwapBuffers(_glfwWindow);
    }

    void Window::SetTitle(const std::string_view title)
    {
        SetWindowTitle(title);
    }

    GLFWwindow* Window::GetHandler() const
    {
        return _glfwWindow;
    }

    // --- Callbacks ---
    void Window::FramebufferSizeThunk(GLFWwindow* win, const int width, const int height)
    {
        auto* self = static_cast<Window*>(glfwGetWindowUserPointer(win));
        self->OnFramebufferResized(width, height);
    }

    void Window::OnFramebufferResized(const int width, const int height)
    {
        _width  = static_cast<unsigned int>(width);
        _height = static_cast<unsigned int>(height);
        glViewport(0, 0, width, height);
        std::fprintf(stdout, "Window framebuffer size changed to %dx%d\n", width, height);
    }
} // SagardoEngine