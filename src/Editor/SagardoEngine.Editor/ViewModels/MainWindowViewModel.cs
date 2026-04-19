using CommunityToolkit.Mvvm.ComponentModel;
using CommunityToolkit.Mvvm.Input;

namespace SagardoEngine.Editor.ViewModels;

public sealed partial class MainWindowViewModel : ViewModelBase
{
    public string Greeting { get; } = "Welcome to Avalonia!";

    [ObservableProperty]
    private int _count;

    [RelayCommand]
    private void Foo()
    {
        Count++;
    }
}