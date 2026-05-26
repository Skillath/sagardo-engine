using System;
using Avalonia;
using Avalonia.Media;
using Avalonia.Rendering.Composition;
using Avalonia.Platform;

namespace SagardoEngine.Editor.Controls;

public sealed class EngineCompositionHandler : CompositionCustomVisualHandler
{
    private readonly Compositor _compositor;
    private ICompositionImportedGpuImage? _currentImage;
    private int _lastWidth, _lastHeight;

    public EngineCompositionHandler(Compositor compositor)
    {
        _compositor = compositor;
    }

    public override void OnRender(ImmediateDrawingContext context)
    {
        if (_currentImage != null)
        {
            // Try 3 arguments: image, opacity, destRect
            context.DrawBitmap(_currentImage, 1.0, 
                new Rect(0, 0, EffectiveSize.X, EffectiveSize.Y));
        }
    }

    public override void OnMessage(object message)
    {
        if (message is EngineFrameMessage frame)
        {
            _lastWidth = frame.Width;
            _lastHeight = frame.Height;
            SetFrame(frame.Fd, frame.Width, frame.Height);
        }
    }

    private void SetFrame(int fd, int width, int height)
    {
        var interop = _compositor.TryGetCompositionGpuInterop().GetAwaiter().GetResult();
        if (interop == null) return;

        var handle = new PlatformHandle((IntPtr)fd, "LinuxDmaBuf");
        var props = new PlatformGraphicsExternalImageProperties {
            Width = width, 
            Height = height,
            Format = PlatformGraphicsExternalImageFormat.B8G8R8A8UNorm
        };

        _currentImage = interop.ImportImage(handle, props);
        RegisterForNextAnimationFrameUpdate();
    }

    public override void OnAnimationFrameUpdate()
    {
        Invalidate();
    }
}
