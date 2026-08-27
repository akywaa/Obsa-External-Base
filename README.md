# Obsa External

A lightweight, multi-threaded external base for Roblox written in **C++** using **ImGui** and **DirectX 11**. 

It runs completely externally with zero DLL injection, using an overlay with capture bypass and an auto-updating offset system so it doesn't break every update.

---

##  Features

### Visuals (ESP & Radar)
- **Box ESP**: 2D bounding boxes with outline rendering.
- **Player Information**: Real-time health bars, player usernames, and distance (in meters).
- **Head Point & Skeleton**: Customizable head dot radius and colors.
- **Tracers**: Snaplines from the bottom/center of the screen.
- **2D Minimap / Radar**: Shows nearby entities, customizable range (studs), and local player camera view cone.

### Aim Assist
- **Legit Aimbot**: Tracks the target's head position via `SendInput` mouse movement.
- **Smoothness & Sensitivity**: Adjustable smoothing factors with subtle randomization noise to look natural.
- **FOV Circle**: Visual FOV indicator.
- **Target Filter**: Blacklist / ignore list for bots, dummies, and corpses (comma-separated).

### Movement & Exploits
- **WalkSpeed**: Custom movement speed modification with safe fallback to `16.0`.
- **Noclip**: Flips collision bitmasks (`PrimFlags & ~0x8`) on all local character limbs and accessories.
- **AirStuck**: Freezes character position and resets linear assembly velocity.
- **Infinite Jump**: Allows continuous jumping mid-air by updating assembly velocity.
- **Player Teleport**: Select any player from the dropdown list and instantly teleport next to them (runs over several frames to prevent instant rubberbanding).

### World & Lighting
- **FullBright**: Strips fog, removes shadows, and overrides lighting values. Includes a tick-loop to prevent the engine from overriding ambient settings.
- **Custom Ambient**: Fully customizable RGB lighting tints.
- **Aspect Ratio Modifier**: Live camera matrix stretching without changing desktop resolution.

### Auto-Updating Offsets
- Automatically queries the Roblox deployment API (`clientsettingscdn.roblox.com`) for the active `version-...` hash.
- Fetches and parses the latest offsets remotely from `offsets.imtheo.lol` on launch.
- Supports manual version overrides directly in the UI if needed.

---

## Default Keybinds

| Key | Action |
| :--- | :--- |
| `INSERT` | Toggle GUI Menu |
| `END` | Show / Hide Console Window |
| `RMB` *(Hold)* | Aim Lock |
| `MMB` *(In Menu)* | Bind any checkbox feature to a custom hotkey |

---

## Architecture & Under the Hood

To prevent the overlay from lagging during heavy memory reads, the project is split across separate threads:

[Main Thread] --> ImGui Loop + DX11 Overlay Rendering + Input Hooks ▲ │ (Reads
GameSnapshot via std::shared_mutex) ▼ [Background Worker] --> Scans DataModel,
Players, Humanoids & updates GameState [AspectRatio Thread] --> Constantly
monitors & scales Camera 3x3 rotation matrix


1. **Memory Handling**: Resolves `NtReadVirtualMemory` and `NtWriteVirtualMemory` directly from `ntdll.dll` to avoid basic usermode API hooks. Handles Roblox's MSVC SSO string layout (`length >= 16` pointer redirection).
2. **Decoupled State**: Game data (coordinates, matrices, player lists) is written to a thread-safe `GameState` snapshot, keeping the DX11 rendering loop smooth and stutter-free.
3. **Streamproof Overlay**: Created with `WS_EX_LAYERED | WS_EX_TRANSPARENT` and tagged with `SetWindowDisplayAffinity(..., WDA_EXCLUDEFROMCAPTURE)` to stay invisible on Discord streams and OBS screen recordings.

---

## Building from Source

### Prerequisites
* Visual Studio 2022 (v143 toolset)
* Desktop development with C++
* Windows SDK 10.0+

⚠️ Disclaimer & Detection Notice

This project is created for educational and reverse-engineering purposes only.

  - The external NtReadVirtualMemory approach combined with a transparent
    overlay has survived multiple banwaves over long testing periods without
    issue, but no cheat is ever 100% undetected forever.
  - Always test features on an alternate account.