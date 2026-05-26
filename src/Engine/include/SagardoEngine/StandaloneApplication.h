#ifndef SAGARDOENGINE_STANDALONEAPPLICATION_H
#define SAGARDOENGINE_STANDALONEAPPLICATION_H

#include "glad/gl.h"
#include <GLFW/glfw3.h>
#include "Scene.h"
#include <string>
#include "IApplication.h"

namespace SagardoEngine
{
    struct ApplicationSettings
    {
        const std::string Name;
        const unsigned int Width;
        const unsigned int Height;
    };
    
    class StandaloneApplication : public IApplication
    {
    private:
        const ApplicationSettings _settings;
        Scene& _initialScene;

    public:
        explicit StandaloneApplication(
            ApplicationSettings  settings,
            Scene& initialScene);

        [[nodiscard]]
        int Run() override;

        void Tick(float deltaTime) override;

    private:
        static void ProcessInput(GLFWwindow *window);
    };
}

#endif //SAGARDOENGINE_STANDALONEAPPLICATION_H
