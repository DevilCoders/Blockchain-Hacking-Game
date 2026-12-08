using UnrealBuildTool;
public class HackersEditorTarget : TargetRules
{
    public HackersEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V2;
        ExtraModuleNames.Add("Hackers");
    }
}
