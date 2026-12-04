namespace Seaport
{
    public interface IInspectable
    {
        string PerformInspection();
        bool IsInspectionPassed { get; }
    }
}