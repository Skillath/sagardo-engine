using Avalonia;
using Avalonia.Controls;
using Avalonia.Rendering.Composition;
using Avalonia.Platform;
using System;
using System.Diagnostics;
using SagardoEngine.Editor.Interop;
using Avalonia.Threading;

namespace SagardoEngine.Editor.Controls;

public class EngineViewport : Control
{
    private IntPtr _enginePtr;
    private CompositionCustomVisual? _visual;
    private readonly Stopwatch _stopwatch = new();
    private TimeSpan _lastTime;

    protected override void OnAttachedToVisualTree(VisualTreeAttachmentEventArgs e)
    {
        base.OnAttachedToVisualTree(e);
        var compositor = ElementComposition.GetElementVisual(this)?.Compositor;
        if (compositor == null) return;

        _enginePtr = EngineInterop.Engine_CreateHosted(800, 600, "EditorScene");
        
        // Pass compositor to handler
        _visual = compositor.CreateCustomVisual(new EngineCompositionHandler(compositor));
        ElementComposition.SetElementChildVisual(this, _visual);
        
        _stopwatch.Start();
        _lastTime = _stopwatch.Elapsed;
        
        DispatcherTimer.Run(Tick, TimeSpan.FromMilliseconds(16));
    }

    private bool Tick()
    {
        if (_visual == null || _enginePtr == IntPtr.Zero) return false;
        
        var now = _stopwatch.Elapsed;
        var dt = (float)(now - _lastTime).TotalSeconds;
        _lastTime = now;

        EngineInterop.Engine_Tick(_enginePtr, dt);
        int fd = EngineInterop.Engine_GetSharedTextureFd(_enginePtr);
        
        if (fd != -1)
        {
            _visual.SendHandlerMessage(new EngineFrameMessage(fd, 800, 600));
        }
        
        return true;
    }

    protected override void OnDetachedFromVisualTree(VisualTreeAttachmentEventArgs e)
    {
        base.OnDetachedFromVisualTree(e);
        if (_enginePtr != IntPtr.Zero) {
            EngineInterop.Engine_Destroy(_enginePtr);
            _enginePtr = IntPtr.Zero;
        }
    }
}

public record EngineFrameMessage(int Fd, int Width, int Height);
