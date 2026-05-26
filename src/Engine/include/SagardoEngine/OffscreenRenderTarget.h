#ifndef SAGARDOENGINE_OFFSCREENRENDERTARGET_H
#define SAGARDOENGINE_OFFSCREENRENDERTARGET_H

#include "IRenderTarget.h"
#include <cstdint>

namespace SagardoEngine
{
    class OffscreenRenderTarget final : public IRenderTarget
    {
    private:
        unsigned int _width;
        unsigned int _height;
        uint32_t _fbo = 0;
        uint32_t _texture = 0;
        uint32_t _rbo = 0;
        
        int _dmaBufFd = -1;

    public:
        OffscreenRenderTarget(unsigned int width, unsigned int height);
        ~OffscreenRenderTarget() override;

        void Bind() override;
        void Unbind() override;
        void SwapBuffers() override;
        [[nodiscard]] unsigned int GetWidth() const override { return _width; }
        [[nodiscard]] unsigned int GetHeight() const override { return _height; }
        void SetTitle(std::string_view title) override {}

        [[nodiscard]] int GetDmaBufFd() const { return _dmaBufFd; }
        void Resize(unsigned int width, unsigned int height);

    private:
        void CreateResources();
        void DestroyResources();
        void ExportDmaBuf();
    };
}

#endif //SAGARDOENGINE_OFFSCREENRENDERTARGET_H
