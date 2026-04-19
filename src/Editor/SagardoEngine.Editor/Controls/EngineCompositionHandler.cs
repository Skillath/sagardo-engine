using System;
using Avalonia;
using Avalonia.Media;
using Avalonia.Rendering.Composition;
using Avalonia.Platform;

namespace SagardoEngine.Editor.Controls;

public sealed class EngineCompositionHandler : CompositionCustomVisualHandler
{
    private ICompositionImportedGpuImage? _currentImage;

    public override void OnRender(ImmediateDrawingContext context)
    {
        if (_currentImage != null)
        {
            // Blit the engine's texture into the UI
            context.DrawBitmap(_currentImage, 1.0, 
                new Rect(0, 0, _currentImage.Size.Width, _currentImage.Size.Height), 
                new Rect(0, 0, Width, Height));
        }
    }

    public void SetFrame(int fd, int width, int height)
    {
        var interop = GetCompositor().TryGetCompositionGpuInterop();
        if (interop == null) return;

        // "LinuxDmaBuf" is the critical identifier for Linux GPU sharing
        var handle = new PlatformHandle((IntPtr)fd, "LinuxDmaBuf");
        var props = new PlatformGraphicsExternalImageProperties {
            Width = width, 
            Height = height,
            Format = PlatformGraphicsExternalImageFormat.B8G8R8A8UNorm
        };

        _currentImage = interop.ImportImage(handle, props);
        RegisterForNextAnimationFrameUpdate();
    }
}