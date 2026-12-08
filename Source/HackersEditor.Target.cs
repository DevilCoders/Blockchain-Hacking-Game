using UnrealBuildTool;
public class HackersEditorTarget : TargetRules
{
    public HackersEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        ExtraModuleNames.Add("Hackers");
    }
}
