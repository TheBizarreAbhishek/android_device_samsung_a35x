# Recovery Device Tree for Samsung Galaxy A35 5G (`SM-A356B` / `a35x`)

Multi-recovery device tree for the **Samsung Galaxy A35 5G** (`a35x`, Exynos 1380 / `s5e8835`) supporting Android 16 (OrangeFox, TWRP Classic, YARP, AERA) and legacy Android 12.1 (TWRP).

## Device Specifications

| Field | Value |
| --- | --- |
| **Device** | Samsung Galaxy A35 5G (`SM-A356B`) |
| **Codename** | `a35x` |
| **SoC** | Samsung Exynos 1380 (`s5e8835`) |
| **Display** | 1080×2340 (`portrait_hdpi`, 120 Hz) |
| **Recovery Partition** | Dedicated `recovery` (`100663296` bytes / 96 MiB) |
| **Partition Layout** | Non-A/B (`AB_OTA_UPDATER := false`), Dynamic Partitions (`super`), `metadata` |
| **Encryption** | FBE v2 + `wrappedkey_v0` (TEEGRIS + KeyMint V2 + Keystore2 + Weaver `hermesd`) |

## Branches

| Branch | Recovery | Base / Manifest | UI | Status |
| --- | --- | --- | --- | --- |
| [`fox_16.0`](https://github.com/TheBizarreAbhishek/android_device_samsung_a35x/tree/fox_16.0) | **OrangeFox 16** | `OrangeFox/Manifest` (`fox_16.0`) | OrangeFox | Ready for testing |
| [`twrp-16.0`](https://github.com/TheBizarreAbhishek/android_device_samsung_a35x/tree/twrp-16.0) | **TWRP 16 (Classic UI)** | `TWRP-Test/platform_manifest_twrp_aosp` (`twrp-16.0`) | Classic XML | Ready for testing |
| [`yarp-16.0`](https://github.com/TheBizarreAbhishek/android_device_samsung_a35x/tree/yarp-16.0) | **YARP 16** | `TWRP-Test/platform_manifest_twrp_aosp` (`twrp-16.0`, LVGL `gui2`) | LVGL (`gui2`) | Ready for testing |
| [`aera-16.0`](https://github.com/TheBizarreAbhishek/android_device_samsung_a35x/tree/aera-16.0) | **AERA Recovery 16** | `AERA-Recovery/android_manifest` (`aera-16.0`) | LVGL (`AERA`) | Ready for testing |
| [`android-12.1`](https://github.com/TheBizarreAbhishek/android_device_samsung_a35x/tree/android-12.1) | **TWRP 12.1** | `minimal-manifest-twrp/platform_manifest_twrp_aosp` (`twrp-12.1`) | Classic XML | Legacy fallback |

## Features

- Display, Touch, ADB, MTP, and Fastbootd
- `/data` FBE v2 + `wrappedkey_v0` decryption (Pattern / PIN / Password)
- Multi-user decryption (User 0 & Secure Folder / User 150)
- Dynamic OS version & security patch detection
- Backup, restore, flashing, and clean Format / Wipe Data
- Flashlight support (where supported by the recovery UI)

## Flashing Instructions

1. Download the release **`.tar`** artifact (`*-Unofficial-a35x.tar`) and verify against `SHA256SUMS`.
2. Reboot the phone into **Download Mode**.
3. Open **Odin**, load the `.tar` file into the **`AP`** slot, and **uncheck Auto-Reboot**.
4. Flash, then hold **Power + Volume Down** until the screen turns black and immediately switch to **Power + Volume Up** to boot straight into recovery.

## Credits

- **SavedByLight / TeamWin:** Base `a35x` TWRP device tree
- **[OrangeFox](https://gitlab.com/OrangeFox/Manifest), [TWRP-Test / YARP](https://github.com/TWRP-Test), [AERA Recovery](https://github.com/AERA-Recovery), [TeamWin](https://github.com/minimal-manifest-twrp):** Recovery sources and manifests
- **[TheBizarreAbhishek (Abhishek Babu)](https://github.com/TheBizarreAbhishek/android_device_samsung_a35x):** Android 16 multi-recovery bring-up and workflows

## License

```text
#
# Copyright (C) 2025-2026 The Android Open Source Project
# Copyright (C) 2025 SebaUbuntu's TWRP device tree generator
#
# SPDX-License-Identifier: Apache-2.0
#
```
