#ifndef SAGARDOENGINE_INTEROP_H
#define SAGARDOENGINE_INTEROP_H

#ifdef _WIN32
#define EXPORT __declspec(dllexport)
#else
#define EXPORT __attribute__((visibility("default")))
#endif

extern "C" {
    EXPORT void* Engine_CreateHosted(int width, int height, const char* sceneName);
    EXPORT void Engine_Tick(void* enginePtr, float deltaTime);
    EXPORT void Engine_Resize(void* enginePtr, int width, int height);
    EXPORT int Engine_GetSharedTextureFd(void* enginePtr);
    EXPORT void Engine_Destroy(void* enginePtr);
}

#endif //SAGARDOENGINE_INTEROP_H
