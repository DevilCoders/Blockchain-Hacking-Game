using UnrealBuildTool;
public class HackersTarget : TargetRules
{
    public HackersTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V2;
        ExtraModuleNames.Add("Hackers");
    }
}
