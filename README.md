# tinySA-App Multilingual

PC software for the **tinySA** spectrum analysers (tinySA basic, tinySA Ultra, tinySA Ultra+),
written in C++20 / Qt 6. This fork adds a **multi-language interface (11 languages)** and builds
for **Windows, Linux and macOS** (x64 and arm64). It is based on the C++Builder tinySA-App; the
device is recognised from its `info` reply, so the controls always match the connected model.

## Languages

The interface is available in **11 languages** plus English:

| 中文 | English | Deutsch | Français | Español | Português |
|---|---|---|---|---|---|
| 日本語 | 한국어 | Русский | Українська | Polski | Nederlands |

- Switch language in **Settings → Language** (takes effect immediately, remembered), or start with
  `tinySA-App --lang <code>`.
- Without a choice, the system locale is detected automatically (English when nothing matches).

| code | language | code | language | code | language |
|---|---|---|---|---|---|
| `en` | English | `zh` | 中文 | `ja` | 日本語 |
| `de` | Deutsch | `fr` | Français | `es` | Español |
| `pt` | Português | `ru` | Русский | `uk` | Українська |
| `ko` | 한국어 | `pl` | Polski | `nl` | Nederlands |

Every visible string is translated, including the long tooltips; implementation is in
`src/ui/i18n.*` (framework) and `src/ui/lang_*.cpp` (one dictionary per language). A missing key
falls back to English, so adding a language only means adding a dictionary.

## Features
- Live spectrum over USB with the firmware's `scanraw`, on the exact frequency grid of the unit;
  with tinySA Ultra firmware v1.4-314 or newer the tinySA's screen is switched off while
  scanning, which gives up to 50 % more sweeps per second (Settings > Device; touch the tinySA
  to get its screen back)
- Start/stop/center/span, points (51–30000), RBW, attenuation, LNA (Ultra), LOW/HIGH input (basic),
  or take over the range set on the tinySA itself
- Max/min hold, averaging over 2–64 sweeps (with a sweep counter and a restart button),
  normalisation, three trace memories (kept between runs),
  log (dBm) or linear (W) scale, spline and point display
- Graph interaction: hover readout, drag the frequency or level scale (ends or middle), mouse wheel
  zoom, PgUp/PgDn, Esc stops, right-click menu
- Markers: double click to add, drag, delta markers, marker list; max/min peak markers with
  sub-point (least-squares parabolic) frequency interpolation
- Signal generator: an Analyzer | Generator switch turns the tinySA into a generator, with a
  front panel in place of the graph:
  - Large frequency and level displays: wheel or arrow keys over a digit tune it, or type a value
    such as `433.92M`.
  - An RF on/off button (off whenever the generator is switched on; Esc switches it off).
  - CW, sweep (frequency and/or level), AM and FM (tinySA basic: AM, NFM, WFM, external), and
    burst on the tinySA Ultra with firmware v1.4-305 or newer.
  - The output path: LOW/HIGH port on the basic, accurate or cleanest on the Ultra.
  - External gain.
- Save CSV (also the tinySA's MHz format for wireless managers such as Wireless Workbench),
  record every sweep, save or copy the graph as an image
- Screen capture of the tinySA and live remote control (click on the picture to touch the screen)
- Console with command history and four programmable macro buttons, battery voltage plot
- Firmware update over USB (DFU): WinUSB / libusb-win32 / libusbK / STTub30 on Windows, libusb-1.0
  on Linux and macOS; only the pages the firmware needs are erased, so the tinySA keeps its
  stored configuration
- Light or dark application colours, adjustable graph colours

## Platforms & downloads

Every push is built by GitHub Actions for all six targets; the ready-made artifacts are on the
[Actions](https://github.com/hugen79/tinySA-App-Multilingual/actions) page:

| target | runner | notes |
|---|---|---|
| Windows x64 | `windows-2022`, MSVC | exe + Qt runtime DLLs |
| Windows arm64 | `windows-2022`, cross-compiled | exe + Qt runtime DLLs |
| Linux x64 | `ubuntu-24.04` | dynamically linked to system Qt 6 / libusb |
| Linux arm64 | `ubuntu-24.04-arm` | by `ubuntu-24.04-arm` |
| macOS x64 | `macos-15-intel` | binary / `.app` |
| macOS arm64 | `macos-15` | binary / `.app` |

## Running

Windows: unzip the artifact anywhere and start `tinySA-App.exe`; nothing needs installing.
Settings are kept in `tinySA-App.settings.ini` next to the exe (or in `%APPDATA%\tinySA-App`
when that folder is read-only). `tinySA-App.exe --sim` adds simulated tinySA units to the port
list.

Linux: `sudo apt install qt6-base-dev qt6-serialport-dev libusb-1.0-0` (or equivalent), then run
the binary. Your user must be in the `dialout` group for the serial port, and DFU uses a udev rule
for `0483:df11` — see [docs/LINUX.md](docs/LINUX.md).

macOS: Qt 6 and libusb are needed (`brew install qt libusb`) when running a locally built binary.

Use tinySA firmware v1.4-266 or newer. Older firmware can lose a command sent over USB and stop
answering until it is restarted; the app then shows "Old firmware" next to the device, with a link
to the firmware update.

## Building

Requirements: CMake 3.21+, a C++20 compiler, Qt 6 (Core, Gui, Widgets, SerialPort, PrintSupport,
Test) and — for DFU — libusb-1.0 (Linux/macOS).

### Windows (MSVC or MinGW)
```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=<Qt>/6.10.3/mingw_64
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```
`build.bat` does the same and can also stage a ready-to-run `dist\` folder + zip (`build.bat dist`).
In Visual Studio use *File > Open > Folder* on this directory (CMake project).

### Linux
```
sudo apt install build-essential cmake pkg-config qt6-base-dev qt6-serialport-dev libusb-1.0-0-dev
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

### macOS
```
brew install cmake pkg-config libusb qt
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

### Editing the screens
Every window is a Qt Designer form in `src/ui/*.ui` (main window, generator page, console,
battery, screen, settings, firmware). The graph (`SpectrumView`) and the screen view are
*promoted* widgets: you place and size them in Designer, their drawing lives in code.

## Tests
- `tst_core`: unit tests for the protocol parser, device model, sweep settings, traces, CSV,
  markers, RLE8 capture and the DFU code; run by `ctest` (and by `build.bat`).
- GUI scripts: `build/tinySA-App.exe --sim --ini test/out/t.ini --script test/smoke.txt --out test/out`
  (exit code = number of failures). `test/step*.txt` and `test/gen_*.txt` cover each feature,
  `test/hw_*.txt` need a real tinySA (`--port COMx`); `test/hw_gen_*.txt` need two.

`MAP.md` describes the code layout, the tinySA protocol details and the test conventions.

## License
GPL-3.0-or-later. Uses Qt 6 (LGPL-3) and QCustomPlot 2.1.1 (GPL). Based on tinySA-App by
Erik Kaashoek, itself derived from NanoVNA-App by OneOfEleven. RLE8 screen capture format by
DiSlord (NanoVNA-D).
