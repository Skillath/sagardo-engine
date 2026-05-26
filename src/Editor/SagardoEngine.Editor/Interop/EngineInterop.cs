using System;
using System.Runtime.InteropServices;

namespace SagardoEngine.Editor.Interop;

public static class EngineInterop
{
    private const string LibName = "libSagardoEngine.Interop.so";

    [DllImport(LibName, CallingConvention = CallingConvention.Cdecl)]
    public static extern IntPtr Engine_CreateHosted(int width, int height, [MarshalAs(UnmanagedType.LPStr)] string sceneName);

    [DllImport(LibName, CallingConvention = CallingConvention.Cdecl)]
    public static extern void Engine_Tick(IntPtr enginePtr, float deltaTime);

    [DllImport(LibName, CallingConvention = CallingConvention.Cdecl)]
    public static extern void Engine_Resize(IntPtr enginePtr, int width, int height);

    [DllImport(LibName, CallingConvention = CallingConvention.Cdecl)]
    public static extern int Engine_GetSharedTextureFd(IntPtr enginePtr);

    [DllImport(LibName, CallingConvention = CallingConvention.Cdecl)]
    public static extern void Engine_Destroy(IntPtr enginePtr);
}
