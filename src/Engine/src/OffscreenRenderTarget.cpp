#include "SagardoEngine/OffscreenRenderTarget.h"
#include <glad/gl.h>
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <stdexcept>
#include <iostream>
#include <unistd.h>

namespace SagardoEngine
{
    typedef EGLBoolean (EGLAPIENTRYP PFNEGLEXPORTDMABUFIMAGEMESAPROC)(EGLDisplay dpy, EGLImageKHR image, int *fds, EGLint *strides, EGLint *offsets);

    OffscreenRenderTarget::OffscreenRenderTarget(unsigned int width, unsigned int height)
        : _width(width), _height(height)
    {
        CreateResources();
    }

    OffscreenRenderTarget::~OffscreenRenderTarget()
    {
        DestroyResources();
    }

    void OffscreenRenderTarget::Bind()
    {
        glBindFramebuffer(GL_FRAMEBUFFER, _fbo);
        glViewport(0, 0, _width, _height);
    }

    void OffscreenRenderTarget::Unbind()
    {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }

    void OffscreenRenderTarget::SwapBuffers()
    {
        glFinish(); 
    }

    void OffscreenRenderTarget::Resize(unsigned int width, unsigned int height)
    {
        if (_width == width && _height == height) return;
        _width = width;
        _height = height;
        DestroyResources();
        CreateResources();
    }

    void OffscreenRenderTarget::CreateResources()
    {
        glGenFramebuffers(1, &_fbo);
        glBindFramebuffer(GL_FRAMEBUFFER, _fbo);

        glGenTextures(1, &_texture);
        glBindTexture(GL_TEXTURE_2D, _texture);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, _width, _height, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, _texture, 0);

        glGenRenderbuffers(1, &_rbo);
        glBindRenderbuffer(GL_RENDERBUFFER, _rbo);
        glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, _width, _height);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, _rbo);

        if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        {
            throw std::runtime_error("Framebuffer is not complete");
        }

        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        
        ExportDmaBuf();
    }

    void OffscreenRenderTarget::DestroyResources()
    {
        if (_dmaBufFd != -1) {
            close(_dmaBufFd);
            _dmaBufFd = -1;
        }
        if (_fbo) glDeleteFramebuffers(1, &_fbo);
        if (_texture) glDeleteTextures(1, &_texture);
        if (_rbo) glDeleteRenderbuffers(1, &_rbo);
        _fbo = 0; _texture = 0; _rbo = 0;
    }

    void OffscreenRenderTarget::ExportDmaBuf()
    {
        EGLDisplay dpy = eglGetCurrentDisplay();
        if (dpy == EGL_NO_DISPLAY) {
            dpy = eglGetDisplay(EGL_DEFAULT_DISPLAY);
        }

        if (dpy == EGL_NO_DISPLAY) {
            std::cerr << "No EGL display found" << std::endl;
            return;
        }

        EGLContext ctx = eglGetCurrentContext();
        
        PFNEGLCREATEIMAGEKHRPROC eglCreateImageKHR = (PFNEGLCREATEIMAGEKHRPROC)eglGetProcAddress("eglCreateImageKHR");
        PFNEGLEXPORTDMABUFIMAGEMESAPROC eglExportDMABUFImageMESA = (PFNEGLEXPORTDMABUFIMAGEMESAPROC)eglGetProcAddress("eglExportDMABUFImageMESA");

        if (!eglCreateImageKHR || !eglExportDMABUFImageMESA) {
            std::cerr << "EGL extensions for DMA-BUF not found" << std::endl;
            return;
        }

        EGLint img_attrs[] = {
            EGL_GL_TEXTURE_LEVEL_KHR, 0,
            EGL_IMAGE_PRESERVED_KHR, EGL_TRUE,
            EGL_NONE
        };

        EGLImageKHR img = eglCreateImageKHR(dpy, ctx, EGL_GL_TEXTURE_2D_KHR, (EGLClientBuffer)(uintptr_t)_texture, img_attrs);
        if (img == EGL_NO_IMAGE_KHR) {
            std::cerr << "Failed to create EGLImage" << std::endl;
            return;
        }

        int fd;
        EGLint stride, offset;
        if (eglExportDMABUFImageMESA(dpy, img, &fd, &stride, &offset)) {
            _dmaBufFd = fd;
        } else {
            std::cerr << "Failed to export DMA-BUF" << std::endl;
        }

        PFNEGLDESTROYIMAGEKHRPROC eglDestroyImageKHR = (PFNEGLDESTROYIMAGEKHRPROC)eglGetProcAddress("eglDestroyImageKHR");
        if (eglDestroyImageKHR) eglDestroyImageKHR(dpy, img);
    }
}
