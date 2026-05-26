#ifndef SAGARDOENGINE_HOSTEDAPPLICATION_H
#define SAGARDOENGINE_HOSTEDAPPLICATION_H

#include "IApplication.h"
#include "Scene.h"
#include "IRenderTarget.h"
#include <memory>

namespace SagardoEngine
{
    class HostedApplication : public IApplication
    {
    private:
        Scene& _scene;
        std::unique_ptr<IRenderTarget> _renderTarget;

    public:
        HostedApplication(Scene& scene, std::unique_ptr<IRenderTarget> renderTarget);
        ~HostedApplication() override;

        int Run() override;
        void Tick(float deltaTime) override;

        [[nodiscard]] IRenderTarget& GetRenderTarget() const { return *_renderTarget; }
    };
}

#endif //SAGARDOENGINE_HOSTEDAPPLICATION_H
