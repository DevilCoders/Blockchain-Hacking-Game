param([string]$EngineRoot = 'D:\UE_5.0')
$ErrorActionPreference = 'Stop'
$project = Join-Path (Split-Path -Parent $PSScriptRoot) 'HACKERS.uproject'
$runtime = Join-Path $EngineRoot 'Engine\Binaries\ThirdParty\DotNet\Windows'
$dotnet = Join-Path $runtime 'dotnet.exe'
$ubt = Join-Path $EngineRoot 'Engine\Binaries\DotNET\UnrealBuildTool\UnrealBuildTool.dll'
foreach ($file in @($project,$dotnet,$ubt)) {
    if (-not (Test-Path -LiteralPath $file -PathType Leaf)) {
        throw "Missing $file. Check EngineRoot and verify the Unreal Engine 5.0 installation."
    }
}
$previousRoot = $env:DOTNET_ROOT
try {
    $env:DOTNET_ROOT = $runtime
    & $dotnet $ubt -projectfiles "-project=$project" -game -rocket -progress
    if ($LASTEXITCODE -ne 0) { throw "UnrealBuildTool exited with code $LASTEXITCODE." }
} finally {
    $env:DOTNET_ROOT = $previousRoot
}
