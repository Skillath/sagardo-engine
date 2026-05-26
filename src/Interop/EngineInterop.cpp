#include "EngineInterop.h"
#include "SagardoEngine/HostedApplication.h"
#include "SagardoEngine/OffscreenRenderTarget.h"
#include "SagardoEngine/Scene.h"
#include <memory>

using namespace SagardoEngine;

struct EngineInstance {
    std::unique_ptr<Scene> scene;
    std::unique_ptr<HostedApplication> app;
};

extern "C" {

void* Engine_CreateHosted(int width, int height, const char* sceneName) {
    auto instance = new EngineInstance();
    instance->scene = std::make_unique<Scene>(sceneName);
    
    auto renderTarget = std::make_unique<OffscreenRenderTarget>(width, height);
    instance->app = std::make_unique<HostedApplication>(*instance->scene, std::move(renderTarget));
    
    return instance;
}

void Engine_Tick(void* enginePtr, float deltaTime) {
    auto instance = static_cast<EngineInstance*>(enginePtr);
    if (instance) {
        instance->app->Tick(deltaTime);
    }
}

void Engine_Resize(void* enginePtr, int width, int height) {
    auto instance = static_cast<EngineInstance*>(enginePtr);
    if (instance) {
        auto& target = static_cast<OffscreenRenderTarget&>(instance->app->GetRenderTarget());
        target.Resize(width, height);
    }
}

int Engine_GetSharedTextureFd(void* enginePtr) {
    auto instance = static_cast<EngineInstance*>(enginePtr);
    if (instance) {
        auto& target = static_cast<OffscreenRenderTarget&>(instance->app->GetRenderTarget());
        return target.GetDmaBufFd();
    }
    return -1;
}

void Engine_Destroy(void* enginePtr) {
    auto instance = static_cast<EngineInstance*>(enginePtr);
    delete instance;
}

}
