# Unreal Engine 5.0 setup (Windows)
The project targets UE 5.0 and BuildSettingsVersion.V2. UE 5.0 uses the older bundled .NET runtime; a missing hostfxr.dll is a toolchain startup failure, before C++ compilation.
1. Verify the UE 5.0 installation using Epic Games Launcher if the bundled runtime is missing.
2. Install Visual Studio 2019 with Game development with C++, MSVC v142 and Windows 10 SDK.
3. From the repository root, run `powershell -ExecutionPolicy Bypass -File scripts/GenerateProjectFiles.ps1 -EngineRoot D:/UE_5.0`. The script runs the bundled dotnet.exe with UnrealBuildTool.dll and scopes DOTNET_ROOT to the process.
4. Open HACKERS.sln and build Development Editor / Win64, or open HACKERS.uproject and rebuild modules.
5. If compilation fails, preserve the first compiler error and build log. Native UE 5.0 compilation has not been verified by the repository authoring environment.
Do not download individual DLLs from third-party websites. If the bundled runtime is absent, verify engine files first; inspect UnrealBuildTool.runtimeconfig.json before installing an archived Microsoft runtime. .NET Core 3.1 is unsupported and should not be used for public server services.
