#ifndef MAIN_CPP
#define MAIN_CPP

#define SCREEN_WIDTH 1280
#define SCREEN_HEIGHT 720

#include <iostream>
#include <string>

#include "SagardoEngine/ComponentUtils.h"
#include "SagardoEngine/Scene.h"
#include "SagardoEngine/StandaloneApplication.h"

using namespace SagardoEngine;

Scene* SetupScene();

int main()
{
    const ApplicationSettings settings
    {
        .Name = "Hello World",
        .Width = SCREEN_WIDTH,
        .Height = SCREEN_HEIGHT,
    };

    const auto scene = SetupScene();
    const StandaloneApplication app(settings, *scene);
    
    int result = 0;
    try
    {
        result = const_cast<StandaloneApplication&>(app).Run();
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() <<std::endl;
        delete scene;
        return -1;
    }

    delete scene;
    return result;
}

Scene* SetupScene()
{
    const auto gameContextScene = new Scene("NewScene");
    const auto camera = gameContextScene->NewGameObject("Camera");

    camera->AddComponent<PositionComponent>(
    {
        .X = 0,
        .Y = 0,
        .Z = 3.f,
    });

    camera->AddComponent<CameraComponent>({});

    const auto light = gameContextScene->NewGameObject("Light");
    light->AddComponent<PositionComponent>(
    {
        .X = 50.f,
        .Y = 50.f,
        .Z = 50.f,
    });
    
    light->AddComponent<LightComponent>(
    {
        .Red = 1.f,
        .Green = 1.f,
        .Blue = 1.f,
        .LightIntensity = 1.f,
    });

    for (auto i = -3; i < 2; i++)
    {        
        const auto modelGameObject = gameContextScene->NewGameObject(("3D Model{" + std::to_string(i) + "}").c_str());
        modelGameObject->AddComponent<FileLoaderComponent>(
        {
                .Path = "res/models/backpack/backpack.obj",
        });

        modelGameObject->AddComponent<ModelComponent>({});
        
        modelGameObject->AddComponent<PositionComponent>(
        {
            .X = i * 1.f,
            .Y = 0.f,
            .Z = 0.f,
        });

        modelGameObject->AddComponent<ScaleComponent>(
        {
            .X = 0.25f,
            .Y = 0.25f,
            .Z = 0.25f,
        });

        const auto speed = rand() % 60;
        modelGameObject->AddComponent<RotatorComponent>(
        {
            
            .RotationSpeed = glm::vec3{0.f, speed, 0.f},
        });
    }

    return gameContextScene;
}
#endif
