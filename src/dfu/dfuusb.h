#pragma once
// Finds tinySA (STM32) bootloaders in DFU mode (USB 0483:DF11) and opens them.
// Windows: WinUSB (STM32CubeProgrammer, Zadig), libusb-win32 / libusbK (Zadig) or ST's legacy
// STTub30 (DfuSe). Linux/BSD: libusb-1.0 over usbfs (see docs/LINUX.md for the udev rule).
#include "dfuse.h"
#include <memory>

struct DfuDevice {
    QString instanceId;   // Windows: USB\VID_0483&PID_DF11\<serial>; Linux: usb<bus>-<ports>
    QString service;      // bound driver on Windows, or "libusb"
    QString description;  // e.g. "STM32 BOOTLOADER"
    QString label() const { return QString("%1 (%2 driver)").arg(description, service); }
};

QList<DfuDevice> findDfuDevices();
std::unique_ptr<DfuTransport> openDfu(const DfuDevice &d, QString *error);
