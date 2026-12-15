# GTA: SA Android — Modular Gameplay & Lighting Mods (ARM64)

A modular collection of native **Android Mod Loader (AML)** plugins for **GTA: San Andreas Android (v2.10, ARM64)**. Each feature is compiled into an independent `.so` plugin with its own `.ini` configuration file under `<AndroidDataPath>/ModConfigs/`.

## Screenshots

| Dead-pedestrian rescue response | Automatic motorcycle helmet |
| --- | --- |
| ![NPC responder near a fallen pedestrian](review/review1.jpeg) | ![Player wearing a helmet on a motorcycle](review/review2.jpeg) |

## Modules

| Plugin | Archive | Description | Config (`ModConfigs/`) |
| --- | --- | --- | --- |
| `libAutoHelmet.so` | `AutoHelmet-v2.0.0.zip` | Equips a helmet on powered motorcycles and restores the original outfit on dismount | `Helmet.ini` |
| `libBeachLife.so` | `BeachLife-v2.0.0.zip` | Adds ambient NPC activities and visitors to Santa Maria and Verona beaches | `BeachLife.ini` |
| `libBloodStain.so` | `BloodStain-v2.0.0.zip` | Renders persistent bullet blood stains on the player mesh/body | `BloodStain.ini` |
| `libCrashResponse.so` | `CrashResponse-v2.0.0.zip` | Nearby pedestrians and drivers exit and react to hard vehicle impacts | `CrashResponse.ini` |
| `libDynamicLightShadow.so` | `DynamicLightShadow-v2.0.0.zip` | Dynamic vehicle/world lighting (GLES3 depth pass) + complex & real-time sun shadows | `VehicleLight.ini`, `DynamicLight.ini`, `ComplexShadow.ini`, `SunShadow.ini` |
| `libGarageCamera.so` | `GarageCamera-v2.0.0.zip` | Prevents the exterior camera override when the player is inside a garage | `CameraGarage.ini` |
| `libNpcRescue.so` | `NpcRescue-v2.0.0.zip` | Nearby NPCs inspect fallen pedestrians and call an ambulance | `NpcRescue.ini` |
| `libRainUmbrella.so` | `RainUmbrella-v2.0.0.zip` | Nearby on-foot NPCs hold umbrellas during rain (`WUZI/payung`) | `RainUmbrella.ini` |
| `libTruckAirBrake.so` | `TruckAirBrake-v2.0.0.zip` | Plays brake squeal and compressed-air release audio in supported trucks | `TruckAirBrake.ini` |

## Requirements

- **GTA: San Andreas for Android** (v2.10)
- **Android Mod Loader (AML)**
- **ARM64 (`arm64-v8a`)** Android device

## Installation

1. Download the desired module archive(s) from [GitHub Releases](https://github.com/DimNih/Realism-Action-GTASA/releases).
2. Extract `lib*.so` into your AML `mods` directory.
3. Extract `ModConfigs/` into `<AndroidDataPath>/` (for example: `/storage/emulated/0/Android/data/com.rockstargames.gtasa/files/`).
   - If omitted, default `.ini` files are generated automatically in `<AndroidDataPath>/ModConfigs/` on first launch.
4. **Module-specific assets**:
   - **TruckAirBrake**: extract `AudioTruckAirBrake/` (`air_brake_squeal.wav`, `air_brake_hiss.wav`) into `<AndroidDataPath>/`.
   - **RainUmbrella**: install a replacement umbrella model on weapon ID `326` (`gun_cane.dff`, e.g. via XkiLoader) and ensure the `WUZI/payung` animation is streamable.
   - **DynamicLightShadow** *(optional)*: extract `shaders/` into `<AndroidDataPath>/` if using SAShaderL.

## Configuration

Every `.ini` file in `<AndroidDataPath>/ModConfigs/` supports `enabled=1` / `enabled=0` and is hot-reloaded automatically every ~4 seconds while in-game. Sample templates are stored in [`configs/`](configs/).

### Lighting & Shadow Notes (`libDynamicLightShadow.so`)
- **Vehicle & World Lights** (`VehicleLight.ini`, `DynamicLight.ini`): Uses a GLES3 depth-reconstruction pass before `eglSwapBuffers` for per-pixel vehicle spotlights, per-lamp damage state, surface bounce, distance bloom, and ranked world lights (`CPointLights::AddLight` / `CCoronas::RegisterCorona`), with a collision-clipped Im3D fallback.
- **Sun & Complex Shadows** (`SunShadow.ini`, `ComplexShadow.ini`): Supports both real-time cascaded depth-map sun shadows (`sun_shadow=1`) and lightweight ground-decal shadows projected from model DFF/collision geometry.
- Diagnostics are written to `<AndroidDataPath>/VehicleLight.log`.

### Blood Stain Notes (`libBloodStain.so`)
- **Tier 1** builds decals from nearby player-mesh triangles and re-skins them per frame using live bone matrices; **Tier 2** falls back to a torso-frame ellipse if RenderWare skin exports are unavailable.
- Diagnostics are written to `<AndroidDataPath>/BloodStain.log` and Android `logcat` (`BloodStain`).

### Supported Trucks (`libTruckAirBrake.so`)
Linerunner (`403`), Trashmaster (`408`), Mule (`414`), Packer (`443`), Flatbed (`455`), Yankee (`456`), Boxville (`498`), Benson (`499`), Tanker (`514`), Roadtrain (`515`), Cement Truck (`524`), Towtruck (`525`), Tractor (`531`), Utility Van (`552`), and DFT-30 (`578`).

## Project Structure

```text
.
├── Android.mk              # NDK build targets (modcommon + 9 shared libraries)
├── Application.mk          # ARM64 / android-24 / c++_static configuration
├── build.sh / build.ps1    # Linux and Windows NDK build scripts
├── configs/                # Default per-mod .ini templates
├── assets/                 # Audio WAVs and optional GLSL shaders
├── src/
│   ├── common/             # Shared INI config loader (mod_config.h / mod_config.cpp)
│   └── mods/               # Independent module sources (mod_entry.cpp + *_system.*)
├── tests/                  # Host-side math & GLES3 unit tests (run_tests.sh)
├── mod/, include/, aml-psdk/
└── libs/arm64-v8a/         # Compiled .so output directory
```

## Building from Source

### Linux
Requires Android NDK (set `ANDROID_NDK_HOME` or install via Android SDK under `~/Android/Sdk/ndk/`):
```bash
./build.sh clean && ./build.sh
```

### Windows (PowerShell)
```powershell
.\build.ps1
```

### Host Tests
Run the standalone math and Mesa GLES3 software-rendering tests:
```bash
./tests/run_tests.sh
```
