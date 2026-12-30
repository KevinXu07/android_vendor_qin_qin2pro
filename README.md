# Vendor blobs for Qin 2 Pro (qin2pro) — WIP

Proprietary binaries from the stock Android 9 firmware
(`s9863a1h10_Natv-user-gms_SHARKL3_9863A_9.pac`) for the DuoQin Qin 2 Pro
(Unisoc SC9863A / SharkL3), used by the unofficial LineageOS 24 port.
The branch has been built but not tested on the phone. `lineage-19.1` has the
tested files.

- `proprietary/`: the stock files. Not all of them are installed:
  `qin2pro-vendor.mk` is the list.
- `proprietary/vendor/lib/modules/`: GPU, WiFi, Bluetooth and FM modules. They
  only load on the kernel they were built for (branch `lineage-24.0`). Rebuild
  them after every kernel change that alters symbol versions; check with
  `tools/check_module_crc.py` of the device tree.
- `display/`: hwc3 service based on drm_hwcomposer. It is here, because
  `libdisplay_info` is visible to `//vendor` only.
- `patches/`: the changes made to the stock camera HAL.

The stock files need the platform patches in the `patches/` directory of the
device tree. After a build, run `tools/check_vendor_elf.py` from there: it finds
missing libraries and symbols, which the build itself does not report.

Pairs with `android_device_qin_qin2pro` and `android_kernel_qin_sprd`, branch
`lineage-24.0`.
