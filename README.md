# Orb Rogue

A real-time roguelike for Windows by Yichen-Lin, developed for Computer Programming and Application at National Central University.

Choose cards between waves, dodge enemy fire and defeat a dragon. When all three slots are full, adding an orb releases the oldest one. A Frost card can trigger a Lightning aura and give you a reason to move closer to an enemy.

![Glacier Dragon encounter in a development build](docs/Battle.png)

[IEEE project report](docs/FinalReport.pdf) · [繁體中文操作說明](README.txt) · [程式導讀](程式導讀.txt)

## Build v4.0.1 on Windows

1. Install Visual Studio with Desktop development with C++, MSVC toolset v145, C++/CLI support for that toolset, a Windows SDK and the .NET Framework 4.7.2 targeting pack. If using another toolset, retarget the project and install its matching C++/CLI components.
2. Open OrbCourseDemo.sln and select Release and x64. Build the solution and press Ctrl+F5. BuildAndRun.cmd is an alternative on a configured PC.
3. Keep the Assets directory beside bin/x64/Release/OrbCourseDemo.exe. The build copies it automatically.

## Controls

| Input | Action |
|---|---|
| Left or right click | Move to that point. Basic attacks are automatic. |
| 1, 2, 3 | Choose an option |
| E | Release one available Dark burst |
| C | Inspect cards |
| Space / R | Pause or resume / restart |
| F11 / Esc | Toggle fullscreen / return to window |

Leave the two DEMO controls off for normal play. The survival assist keeps at least one health point. The boost raises all three elements to at least level five and shortens the Dark cooldown.

## Code and verification

Inside CppCLR_WinFormsProject1, Form1 and UI handle Windows Forms, GameSession.h and Core coordinate the run, and Model contains the player, enemies and reward types. No external game engine is required.

Run `sh tests/check.sh` from this directory on Linux with g++ and C++17 support. The script compiles the native core independently of the Windows UI. See [recorded results](tests/results.txt). These checks do not build or test the Windows front end.

## Credits

See the [report](docs/FinalReport.pdf) for library references, design influences and AI assistance. The project uses Microsoft C++/CLI, System, Windows Forms, System.Drawing and the C++ standard library. The included art is part of the course project. No separate redistribution license is granted here.

## Display coordinate check

Run `python3 tests/check_view.py` to reproduce the independent six-size coordinate calculations in the report. See [sample results](tests/view_results.txt). Each line gives client dimensions, offsets, point count, maximum error on one axis and the sample marker. This is a numerical check, not a Windows UI test.
