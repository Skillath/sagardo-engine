#include "SagardoEngine/Application.h"

using namespace SagardoEngine;

int main(void)
{
    const ApplicationSettings applicationSettings
    {
        .Name = "Editor",
        .Width = 1280,
        .Height = 720,
    };

    Scene scene("New Scene");
        
    const Application application(applicationSettings, scene);

    return application.Run();
}