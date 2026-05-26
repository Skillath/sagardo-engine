#include "SagardoEngine/StandaloneApplication.h"

#include <print>
#include <format>
#include <utility>

#include "SagardoEngine/Debug/OpenGlDebug.h"
#include "SagardoEngine/TimeProvider.h"
#include "SagardoEngine/Window.h"

namespace SagardoEngine
{
    StandaloneApplication::StandaloneApplication(
        ApplicationSettings settings,
        Scene& initialScene) :
            _settings(std::move(settings)),
            _initialScene(initialScene)
    {
    }

    int StandaloneApplication::Run()
    {
        if (!glfwInit())
        {
            std::print("Failed to initialize GLFW!");
            std::exit(EXIT_FAILURE);
        }

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif
        
        glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, true);
        
        auto window = Window(
            _settings.Width,
            _settings.Height,
            _settings.Name);

        /* Make the window's context current */

        if (!gladLoadGL(glfwGetProcAddress))
        {
            std::print("Failed to initializ GLAD");
            std::exit(EXIT_FAILURE);
        }

        int flags;
        glGetIntegerv(GL_CONTEXT_FLAGS, &flags);
        
        if (flags & GL_CONTEXT_FLAG_DEBUG_BIT)
        {
            glEnable(GL_DEBUG_OUTPUT);
            glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS); 
            glDebugMessageCallback(Debug::GlDebugOutput, nullptr);
            glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, nullptr, GL_TRUE);            
        }

        // Optional: at startup print device info
        std::fprintf(stderr, "GL %s | %s | %s\n",
            reinterpret_cast<const char*>(glGetString(GL_VERSION)),
            reinterpret_cast<const char*>(glGetString(GL_VENDOR)),
            reinterpret_cast<const char*>(glGetString(GL_RENDERER)));

        glEnable(GL_DEPTH_TEST);

        TimeProvider::Reset();

        double lastTime = TimeProvider::GetTime();
        int nbFrames = 0;
        
        _initialScene.Start();

        const auto handler = window.GetHandler();
        
        /* Loop until the user closes the window */
        while (!glfwWindowShouldClose(handler))
        {
            const double currentTime = TimeProvider::GetTime();
            nbFrames++;
            if (currentTime - lastTime >= 1.0)
            { // every second
                const double fps = static_cast<double>(nbFrames) / (currentTime - lastTime);
                std::string message = _settings.Name + "- FPS: " + std::to_string(static_cast<int>(fps));
                window.SetWindowTitle(message);
                
                nbFrames = 0;
                lastTime = currentTime;
            }

            TimeProvider::UpdateDeltaTime();
            const auto deltaTime = static_cast<float>(TimeProvider::GetDeltaTime());
            
            ProcessInput(handler);
            
            glClearColor(0.f, 0.f, 0.f, 1.0f);
            
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
            
            _initialScene.Update(deltaTime);
        
            glfwSwapBuffers(handler);
            glfwPollEvents();
        }
        _initialScene.Stop();
        glfwTerminate();
        return 0;
    }

    void StandaloneApplication::Tick(float deltaTime)
    {
        _initialScene.Update(deltaTime);
    }

    void StandaloneApplication::ProcessInput(GLFWwindow *window)
    {
        if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        {
            glfwSetWindowShouldClose(window, true);
        }
    }
}
