# HACKERS // GHOST PROTOCOL
**DevilCoders | Unreal Engine 5 | pre-alpha 0.2**

A cyberpunk hacking adventure with fictional, offline network puzzles. This first vertical slice builds its underground headquarters at runtime from Unreal Engine meshes and lights; no marketplace asset pack is required.

## Run the Unreal prototype (Windows)
1. Install Unreal Engine 5.0 and Visual Studio 2019 (v142 C++ tools) with Game Development with C++ and Windows 10 SDK.
2. Clone this branch; open `HACKERS.uproject` and rebuild missing modules if prompted.
3. Press Play in the editor. The game uses the engine Entry map and constructs the hideout on startup. If your engine installation does not include that map, create an empty Basic map, save it in Content/Maps and set it as Editor Startup Map and Game Default Map.
4. WASD to move, mouse to look, E near a terminal to start/leave a puzzle, 1/2/3 to route nodes, R to reset the active attempt. Follow the HUD to three terminals. Complete all three to earn 300 fictional credits and 150 XP.

The C++ source has not yet been compiled in an Unreal installation. Windows is the initial target; Gamepad mappings and prototype Android touch controls are now present; mobile rendering, touch interaction, SDK setup and packaging still require device tests. For a Windows build, use Platforms > Windows > Package Project after verifying the map cooks.

## Play the browser concept
Open `preview/index.html` in a modern browser for an independent interactive mock-up of the mission UI. It is not the Unreal game or a connected backend.

## Project boundaries
- All puzzles simulate fictional systems; no sockets, shell commands, real targets or network scanning.
- Unreal offline campaign progress is saved locally after each completed mission; XP and credits derive from completed missions. These balances are not the server ledger and have no monetary value. No real money, blockchain transactions, wallet secrets or payouts.
- Future multiplayer must validate gameplay and award balances on trusted servers. Store builds must follow each storefront's current rules.
- See [architecture](docs/ARCHITECTURE.md) for milestones and launch gates.
- This repository is public; no commercial credentials, licensed assets or private signing material belong here.

## Ghost Network local server (new)
Run `node server/server.cjs` with Node.js 22.13+, then visit http://127.0.0.1:8787. This browser client uses a persistent, server-validated fictional economy and cosmetic inventory. See [server setup and limitations](server/README.md). The Unreal build is not yet connected to this service.

## Unreal offline save and controls
Offline progress is stored in GhostOfflineCampaign_v1. To start fresh, remove that save from the game's local Saved/SaveGames folder while it is closed. Gamepad: left/right sticks move/look, bottom face button links, left/top/right face buttons select nodes 1/2/3, left shoulder clears. Android landscape uses the default virtual joysticks and tap targets; device validation is pending. Run the `Hackers.Gameplay.Routes` automation test in Unreal Editor before packaging.

## UE 5.0 Windows setup
Use `powershell -ExecutionPolicy Bypass -File scripts/GenerateProjectFiles.ps1 -EngineRoot D:/UE_5.0` from the repository root to generate project files using the engine's bundled .NET runtime. See [setup notes](docs/UE50-WINDOWS.md). UE 5.0 is the development baseline; modern Android store compliance is a separate release blocker.
