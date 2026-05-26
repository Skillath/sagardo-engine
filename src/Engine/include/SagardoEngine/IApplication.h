#ifndef SAGARDOENGINE_IAPPLICATION_H
#define SAGARDOENGINE_IAPPLICATION_H

namespace SagardoEngine
{
    class IApplication
    {
    public:
        virtual ~IApplication() = default;
        virtual int Run() = 0;
        virtual void Tick(float deltaTime) = 0;
    };
}

#endif //SAGARDOENGINE_IAPPLICATION_H
