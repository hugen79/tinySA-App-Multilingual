# tinySA-App on Linux

The app builds and runs on Linux with Qt 6 (Core, Gui, Widgets, SerialPort, PrintSupport, Test)
and, for firmware updates, libusb-1.0.

## Build

Dependencies (Debian/Ubuntu):

```sh
sudo apt install build-essential cmake pkg-config \
    qt6-base-dev qt6-serialport-dev libusb-1.0-0-dev
```

Then:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/tinySA-App
```

## Serial port access

Your user must be in the `dialout` group (or equivalent) to open `/dev/ttyACM*`:

```sh
sudo usermod -aG dialout "$USER"   # log out and back in afterwards
```

## DFU firmware updates (udev rule)

The STM32 bootloader in DFU mode is `0483:df11`. By default only root may open it, so the app
would report *permission denied*. Install a udev rule that grants the `plugdev` group access and
lets the app detach the kernel driver:

```sh
echo 'SUBSYSTEM=="usb", ATTR{idVendor}=="0483", ATTR{idProduct}=="df11", MODE="0660", GROUP="plugdev", TAG+="uaccess"' \
    | sudo tee /etc/udev/rules.d/60-tinysa-dfu.rules
sudo udevadm control --reload-rules
sudo udevadm trigger
```

Make sure your user is in `plugdev` (`sudo usermod -aG plugdev "$USER"`, then log out/in).
Replug the device in DFU mode after adding the rule.

Firmware updates use libusb through usbfs (see `src/dfu/dfuusb_libusb.cpp`); the DfuSe protocol
and the erase/write/verify code are shared with the Windows transport in `src/dfu/dfuse.cpp`.

## Notes

- Qt 6.4 or newer is enough. Two newer APIs are used only when available:
  `QColor::fromString` (Qt 6.6+) and `QStyleHints::setColorScheme` (Qt 6.8+), with older
  fallbacks otherwise.
- The window icon on Linux comes from the Qt resource, not a `.rc` file; `res/` is Windows-only.
