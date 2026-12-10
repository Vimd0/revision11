## Disclaimer

**This project is not affiliated with Minecraft, Mojang AB, or Microsoft.**<br>
**THIS IS NOT AN OFFICIAL MINECRAFT PRODUCT, AND IT IS NOT APPROVED OR ASSOCIATED WITH MOJANG OR MICROSOFT**

# Revision11

![Logo](resource/icon/icon1.png)

Revision11 is a Minecraft Java 1.1 port written in C++. The key goal is accessibility and cross-platform functionality.

- The repository has no Minecraft textures, fonts or sounds. You supply the files from a copy that you own. See [Getting the game assets](#getting-the-game-assets).
- You can build it for supported platforms. You can also build it from a terminal. See [Building](#building).

## Platform status

| Platform | Status | Build with |
| --- | --- | --- |
| Windows | Supported | [Visual Studio 2022](#windows-with-visual-studio-2022), [terminal](#windows-from-a-terminal), [CMake](#windows-with-cmake) |
| Android | Supported | [Android Studio](#android-with-android-studio), [terminal](#android-from-a-terminal) |
| Linux | Build files exist, not tested | [CMake](#linux) |
| macOS | Not supported yet | - |
| iOS | Not supported yet | - |
| WebAssembly (WebGL) | Not supported yet | - |

## FAQ

**Why was this made?**

"I created this to bring all my favorite parts of original Minecraft together in one spot, especially so I can enjoy it on my phone! It’s great to have everything in one place, ready to enjoy anytime without switching versions." - Vimdo

**Does this project include Minecraft?**

No. It has no Minecraft game files. You must supply the assets from your own copy. See [Getting the game assets](#getting-the-game-assets).

**Which versions does it follow?**

A world can use the Default (Java 1.1), Beta or Pocket world feature. Visual and gameplay details follow the Java Beta 1.7.3, Pocket Edition and Console (TU11) behavior.

**Is the project complete?**

It may appear to be finished, but there are several improvements or additions that can be made.

**Can we fork and port different versions to Revision11?**

Yes. You are welcome to do it. Keep your port as a separate project. Do not send it as a pull request to this repository, because the pull requests here follow the versions that Revision11 targets. Use Revision11 as the base of your port, and credit Revision11 with a link to this repository.

## Getting the game assets

Revision11 does not ship the Minecraft textures, fonts or sounds. You supply them from copies that you own.

**To obtain assets, you need to legally own a copy of the following versions.**

### Versions you need

| Edition | Versions |
| --- | --- |
| Java Edition | `1.7.5`, `1.1`, `b1.9-pre3`, `b1.8-pre2` and `b1.7.3` |
| Console Edition | TU0 and TU11 |
| Pocket Edition | `0.7.6 alpha` and `0.12.1 alpha` |

### Step 1: Make the folders

1. Open the data folder for your platform:

   | Platform | Data folder |
   | --- | --- |
   | Windows | `%APPDATA%\Revision11` |
   | Android | `Android/data/com.vimdo.revision11/files` |

   **Windows:** press `Win+R`, type `%APPDATA%\Revision11` and press Enter.

   **Android:** For modern devices, connect via a USB cable or utilize ADB. On older devices, you should find that the directory isn't restricted, so the USB and ADB part won't apply to you.

2. Create the folder `resource` in the data folder, if it is not there.
3. Create the folder `patches` inside `resource`. The game reads the patch images from this folder.

The repository also has a `patches` folder, with the file `resource/patches/patch_data.txt`. That file has the list of patches. Put your own images in the `patches` folder of your data folder, and keep the file names that this guide gives you.

### Step 2: Console Edition textures

Start with the TU0 files.

1. **TU0:** copy the contents of the `res` folder into `resource`. This folder has the textures that only the console version has. TU0 matches Java `b1.6.6`.
2. **`1.2.2`:** copy all files of the `1_2_2` folder into `resource` and replace replace/add the files. This step adds the Java `1.2.2` textures. Delete the `1_2_2` folder when it is empty.
3. **TU11:** copy the contents of the TU11 `res` folder into `resource` and replace/add the files. This step updates the textures that only TU11 has, such as the terrain and the End beam.
4. **Audio:** delete all files in the `audio` folder, but keep the folder. You need it for Step 5.

### Step 3: Java Edition textures

The Java textures come from the legacy jars of `b1.9-pre3`, `b1.8-pre2` and `b1.7.3`. The game does not read these files from `resource`. It reads them from `patches`.

1. **`b1.9-pre3`:** rename `terrain.png` to `b_terrain.png` and move it into `patches`. The game uses this file for the beta-era textures, and most of all for the End portal and the End stone.
2. **`b1.8-pre2`:** move `mob/enderman_eyes.png` into `patches`.
3. **`b1.7.3`:** move `mob/cow.png` and `mob/pig.png` into `patches`. Do not keep the `mob` folder. The files must be `patches/cow.png` and `patches/pig.png`.

### Step 4: Pocket Edition textures

1. **`0.7.6 alpha` terrain:** rename `terrain.png` to `p_terrain.png` and move it into `patches`.
2. **`0.7.6 alpha` camera:** move `assets/item/camera.png` into `resource/item`.
3. **`0.7.6 alpha` paintings:** move `assets/art/kz.png` into `resource/art` and replace the file that is there.
4. **`0.12.1 alpha` controls:**
   1. Delete `gui2.png` from `assets/gui`.
   2. Rename the other file, `gui.png`, to `gui2.png`. This file has the touch controls.
   3. Move it into `resource/gui`.

   Now `resource/gui` holds the Java `gui.png` and the new `gui2.png`. The game needs `gui2.png` for the touch controls, specifically the crouch button.

### Step 5: Sound

Keep the `audio` folder that was in Step 2.

1. **Java `1.1`:** open the `.minecraft` folder. This is the folder that holds your saves. Move all the contents within `newsound` into `resource/audio`.
2. **Java `1.7.5`:** open `virtual/legacy/sounds` and move the `music` and `records` folders into `resource/audio`.
3. **Java `1.7.5` dragon:** in `virtual/legacy/sounds/mob`, move the folder `enderdragon` into `resource/audio/mob`.

### Final folder layout

```text
resource/
  achievement/
  art/
  audio/
  font/
  gui/
  item/
  title/
  patches/
  pack.png
  particles.png
  terrain.png
```

## Running the game

The game writes its files to one data folder:

| Platform | Data folder | Saves |
| --- | --- | --- |
| Windows | `%APPDATA%\Revision11` | `%APPDATA%\Revision11\saves` |
| Android | `Android/data/com.vimdo.revision11/files` | same folder, `saves` |

The game finds the bundled `resource` folder next to the executable or in a parent folder of the executable. The player assets go in the data folder, as described in [Getting the game assets](#getting-the-game-assets).

### Notes

- The game checks for `terrain.png` and `font/default.png`. If one of them is missing on Android, the game stops with an error dialog.
- The game uses the patch images when the world or the terrain style is beta or pocket. If the patches do not show, check that the images are in `patches` and that their file sizes match the files that they patch.
- On Android, the APK also carries the bundled `resource/` folder and unpacks it into the app-private storage. Your folder supplies the files that are not in the repository.
- If you build the APK for your own device, you can put the full asset set in the repository's `resource/` folder before you build, but it is not recommended. The APK then carries the assets.

## Building

### Requirements

| Tool | Version | Used for |
| --- | --- | --- |
| Visual Studio 2022 | 17.x | Windows build (toolset v143) |
| Windows SDK | 10 or 11 | Windows build |
| CMake | 3.16 or later (3.22.1 for Android) | CMake builds |
| Android Studio | Hedgehog (2023.1.1) or later | Android build |
| Android SDK | Platform 34 | Android build |
| Android NDK | 27.0.12077973 | Android build |
| JDK | 17 | Android build (Gradle 8.1.1) |

The Windows libraries are already in `external/lib`. The project uses SDL2, GLEW, zlib and OpenAL Soft.

### Windows with Visual Studio 2022

1. Start Visual Studio 2022 and select **Open a project or solution**.
2. Open `platform\windows\Revision11.sln`.
3. Select the configuration and the platform in the toolbar:

   | Configuration | Platform | Use |
   | --- | --- | --- |
   | `Release` | `x64` | Normal play (recommended) |
   | `Debug` | `x64` | Debugging |
   | `ASan` | `x64` | Address Sanitizer checks |
   | `Release` | `Win32` | 32-bit build |

4. Select **Build > Build Solution** (or press `Ctrl+Shift+B`).
5. Find the game in `platform\windows\x64\Release\Revision11.exe` (or `platform\windows\Release\Revision11.exe` for `Win32`).

The build copies `SDL2.dll`, `OpenAL32.dll` and `soft_oal.dll` next to the executable. Keep those files next to `Revision11.exe` if you move it.

To debug, set `Revision11` as the startup project and press `F5`.

### Windows from a terminal

Open `cmd.exe` at the repository root and run:

```bat
tools\build_windows.bat
```

This builds `Release` for `x64`. To select other values, give the configuration and the platform:

```bat
tools\build_windows.bat Debug x86
tools\build_windows.bat ASan x64
```

The script finds `MSBuild.exe` of Visual Studio 2022 Community. If it does not find it, it uses `msbuild` from your `PATH`. In that case, run the command from a **Developer Command Prompt for VS 2022**.

To run MSBuild yourself:

```bat
msbuild platform\windows\Revision11.sln /m /p:Configuration=Release /p:Platform=x64
```

The output is in `platform\windows\x64\Release\`.

### Windows with CMake

The `platform/sdl` CMake build uses the same source code as the Visual Studio project.

```bat
cmake -S platform\sdl -B build\desktop -G "Visual Studio 17 2022" -A x64
cmake --build build\desktop --config Release --target Revision11 --parallel
```

The result is `build\desktop\Release\Revision11.exe`.

This build does **not** copy the DLLs. Add `external\lib\x64` to `PATH` before you start the game, or copy `SDL2.dll`, `OpenAL32.dll` and `soft_oal.dll` next to the executable:

```bat
set PATH=%CD%\external\lib\x64;%PATH%
build\desktop\Release\Revision11.exe
```

### Android with Android Studio

1. Install the SDK platform, the NDK and CMake:
   - In Android Studio, open **Tools > SDK Manager > SDK Platforms** and install **Android 14.0 (API 34)**.
   - Open the **SDK Tools** tab and install **NDK (Side by side) 27.0.12077973** and **CMake 3.22.1**.
2. Open the Android project:
   - Select **File > Open**.
   - Select the folder `platform\sdl\android`. Do not select the repository root.
3. Wait for the Gradle sync. Android Studio writes `local.properties` with the SDK path.
   - The first sync downloads SDL2 2.32.10 from GitHub. You need an internet connection.
   - For an offline build, set a local SDL2 source tree. Add this line to `platform\sdl\android\gradle.properties`:

     ```properties
     REV11_SDL2_DIR=C:/path/to/SDL2-2.32.10
     ```

4. Select the build variant `release`. The project generates **only** the release variant; the debug variant is disabled.
5. Select **Build > Build App Bundle(s) / APK(s) > Build APK(s)**.
6. Find the APK in `platform\sdl\android\app\build\outputs\apk\release\`. The APK is signed with the local debug key, so you can install it with `adb`.
7. Install and start the game from the `platform\sdl\android` folder:

   ```bash
   adb install -r app/build/outputs/apk/release/app-release.apk
   ```

Notes:

- The build copies the repository's `resource/` folder into the APK assets. The native code unpacks it on first start.
- The APK holds native code for `arm64-v8a` and `armeabi-v7a`. For an emulator, add `'x86_64'` to `abiFilters` in `platform\sdl\android\app\build.gradle`.
- The game needs OpenGL ES 1.1 and a touchscreen. The manifest declares both.
- If Gradle reports a Java version error, set **Gradle JDK** to 17 in **File > Settings > Build, Execution, Deployment > Build Tools > Gradle**.

### Android from a terminal

You need a `local.properties` file with `sdk.dir`, or the environment variable `ANDROID_HOME`. Android Studio creates this file.

```bash
cd platform/sdl/android

# Linux, macOS or Git Bash
./gradlew assembleRelease

# cmd.exe
gradlew.bat assembleRelease
```

The APK is written to `app/build/outputs/apk/release/`.

### Linux

The desktop CMake build also targets Linux. It is not tested yet.

Install the dependencies (Ubuntu/Debian):

```bash
sudo apt install build-essential cmake libsdl2-dev libgl1-mesa-dev libglew-dev zlib1g-dev libopenal-dev
```

Build:

```bash
cmake -S platform/sdl -B build/linux -DCMAKE_BUILD_TYPE=Release
cmake --build build/linux --parallel
```

The executable is `build/linux/Revision11`. Run it from the repository root so the game finds the bundled `resource` folder. OpenAL is optional; the build skips sound if the library is missing.

### macOS

Not supported yet.

### iOS

Not supported yet.

### WebAssembly

Not supported yet.

## Troubleshooting

**"Resource folder is missing" dialog**

The asset folder is not in the correct place. See [Getting the game assets](#getting-the-game-assets).

**"The required bundled resources were either removed or are missing" dialog**

The `resource` folder is not near the executable, or the APK did not unpack it. Build the project again from a complete repository.

**The game does not start on Windows**

Check that `SDL2.dll`, `OpenAL32.dll` and `soft_oal.dll` are next to `Revision11.exe`. The Visual Studio build copies them; the CMake build does not.

**The Android build cannot download SDL2**

Use a local SDL2 source tree with `REV11_SDL2_DIR`, as described in [Android with Android Studio](#android-with-android-studio).

**The Android app stops on a device**

Look at the log file `revision11.log` in the Android data folder, and at `adb logcat`.

## Contributing

You can help without writing code. Test a build, report a problem, or improve the documentation.

The repository has no automatic build checks. Build and run your change before you send it.

### Report a problem (issue)

1. Read [Troubleshooting](#troubleshooting) first. The answer may be there.
2. Search the [open issues](https://github.com/Vimd0/revision11/issues) to check that the problem is new.
3. Open a new issue. Give these details:
   - The platform and the build method (Visual Studio, CMake, Android Studio or terminal).
   - The steps that cause the problem.
   - What you expected, and what happened instead.
   - The text of the error dialog or the log file.
   - A screenshot, if it shows the problem.

The log file is `revision11.log` in the data folder. See [Running the game](#running-the-game) for the folder paths. On Android, run `adb logcat` and add the lines that show the app.

Do not attach Minecraft assets to an issue. See [Disclaimer](#disclaimer).

### Send code (pull request)

1. Fork the repository.
2. Create a branch for your change.
3. Build it and test it on each platform that your change touches. See [Building](#building).
4. Try to follow the style of the code around you.
5. Open a pull request. Say what the change does, why it helps, and which platforms you tested.

### Other ways to help

- **Test on Linux.** The Linux build files exist but nobody tested them. Report the result.
- **Improve the documentation.** Correct a wrong step or add a missing detail. Send it as a pull request, or as an issue if you cannot edit the file.
- **Correct a translation.** The language files are in `resource/lang/<language>.json`.
- **Report an untested device.** Say the model, the Android version and the result. This helps other players.
- **Suggest a feature.** Explain the behavior that you want and why. Look at the existing issues first.

### What not to send

The project cannot accept Minecraft textures, fonts, sounds or other game files. See [Disclaimer](#disclaimer) and [Getting the game assets](#getting-the-game-assets).

## Special Thanks

This project uses these libraries:

- [SDL2](https://www.libsdl.org/) for windows, input and sound output
- [GLEW](https://glew.sourceforge.net/) for OpenGL
- [zlib](https://zlib.net/) for compressed data
- [OpenAL Soft](https://openal-soft.org/) for 3D sound
- [stb](https://github.com/nothings/stb) for image loading

Thank you to everyone who preserved and documented the old Minecraft versions. This project would not exist without that work.

## License information

The project uses the Revision11 License. See [LICENSE.txt](LICENSE.txt).

## Fun fact

TU11 featured the tracks "nether1," "nether2," and "end" well before their official debut in the main game.

## Showcase

![The Overworld](img/overworld.png)
![The Nether](img/nether.png)
![The End](img/end.png)
