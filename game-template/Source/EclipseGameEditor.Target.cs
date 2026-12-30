using UnrealBuildTool;
using System.Collections.Generic;

public class EclipseGameEditorTarget : TargetRules
{
    public EclipseGameEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_7;
        ExtraModuleNames.Add("EclipseGame");
    }
}
