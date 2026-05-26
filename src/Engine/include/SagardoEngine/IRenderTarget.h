#ifndef SAGARDOENGINE_IRENDERTARGET_H
#define SAGARDOENGINE_IRENDERTARGET_H

#include <string_view>

namespace SagardoEngine
{
    class IRenderTarget
    {
    public:
        virtual ~IRenderTarget() = default;
        virtual void Bind() = 0;
        virtual void Unbind() = 0;
        virtual void SwapBuffers() = 0;
        virtual unsigned int GetWidth() const = 0;
        virtual unsigned int GetHeight() const = 0;
        virtual void SetTitle(std::string_view title) = 0;
    };
}

#endif //SAGARDOENGINE_IRENDERTARGET_H
