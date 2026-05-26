#include "SagardoEngine/HostedApplication.h"
#include <stdexcept>

namespace SagardoEngine
{
    HostedApplication::HostedApplication(Scene& scene, std::unique_ptr<IRenderTarget> renderTarget)
        : _scene(scene), _renderTarget(std::move(renderTarget))
    {
        _scene.Start();
    }

    HostedApplication::~HostedApplication()
    {
        _scene.Stop();
    }

    int HostedApplication::Run()
    {
        throw std::runtime_error("Run() is not supported in HostedApplication. Use Tick().");
    }

    void HostedApplication::Tick(const float deltaTime)
    {
        _renderTarget->Bind();
        _scene.Update(deltaTime);
        _renderTarget->SwapBuffers();
    }
}
