# RayCore-KRNL-v1.0 — Custom Kernel for Samsung Galaxy S10 (Exynos 9820)

## Summary

A custom kernel based on YuROM Ultra v35 Beta, with KernelSU Next v3.4.0-legacy
and various performance, security, and feature modifications.

- **Name**: RayCore-KRNL-v1.0
- **Base**: YuROM Ultra v35 Beta (kernel 4.14.356-openela-rc1)
- **KSUN**: v3.4.0-legacy (commit 8af3d4fe)
- **Build**: 7 November 2026
- **Status**: Working — Root, Modules, Zygisk, WireGuard, AVC hide

## Target Device

- **Model**: Samsung Galaxy S10 (beyond1lte)
- **Chipset**: Exynos 9820
- **Kernel**: 4.14.356-openela-rc1
- **ROM**: YuROM Ultra v35 Beta

## Applied Modifications

### 1. Kernel Identity
- CONFIG_LOCALVERSION="-RayCore-KRNL-v1.0" (from -ArtisanKRNL-v3.1.5)
- File: arch/arm64/configs/exynos9820_defconfig:50

### 2. Performance Optimization
- CONFIG_CC_OPTIMIZE_FOR_PERFORMANCE=y (from -Os to -O2)
- File: arch/arm64/configs/ksu.config

### 3. AVC Audit Hook
- Add a call to ksu_handle_slow_avc_audit(&tsid) in slow_avc_audit()
- File: security/selinux/avc.c
- Effect: su_sid (1940) is replaced with priv_app_sid (1890) before the AVC log is written
- Evidence: KernelSU: avc_spoof/init: slow_avc_audit spoofing enabled!

### 4. Cherry-Picks from v3.4.1/v3.4.2
| Commit | Description | Status |
|--------|-------------|--------|
| b32512b6 | avtab iteration macro fix | OK |
| 99e05c30 | avtab removal length + xperms | OK |
| 3582bdb4 | throne_tracker deadlock fix | OK |
| c4aa7d9a | pkg_observer defer to task_work | OK |
| c6f3978e | RCU SELinux policy access | Skip (not relevant, .ss) |
| 4878e69d | policydb.len sync | Skip (conflict, .policy) |
| 53390585 | permission check sequence | Skip (selinux_hide.c v3.4.2) |

## Build Instructions

Prerequisites:
  export CLANG=$HOME/android/toolchains/clang-google/clang-r547379
  export PATH="$CLANG/bin:$PATH"

Merge config:
  cd ~/YuROM-KSUN-MOD
  make O=../yurom-ksun-mod ARCH=arm64 LLVM=1 LLVM_IAS=1 \
    CROSS_COMPILE=aarch64-linux-gnu- CROSS_COMPILE_ARM32=arm-linux-gnueabi- \
    exynos9820_defconfig beyond1lte.config ksu.config

Build:
  make O=../yurom-ksun-mod ARCH=arm64 LLVM=1 LLVM_IAS=1 \
    CROSS_COMPILE=aarch64-linux-gnu- CROSS_COMPILE_ARM32=arm-linux-gnueabi- \
    -j8 Image dtbs

Repack:
  python3 yurom/repack_boot.py \
    --template /home/rayshocker/boot-clean-template.img \
    --kernel ../yurom-ksun-mod/arch/arm64/boot/Image \
    --output /home/rayshocker/boot-raycore-v4-stability.img

## Backup & Recovery

Boot Image (from most stable):
| File | Description |
|------|-------------|
| boot-ksun-340.img | KSUN v3.4.0 baseline (no mods) |
| boot-raycore-v1.img | Name + optimization |
| boot-raycore-v2-avc.img | + AVC hook |
| boot-raycore-v3-cherry.img | + avtab fixes |
| boot-raycore-v4-stability.img | + throne/pkg fixes |

Source Code:
| Directory | Description |
|-----------|-------------|
| ~/YuROM-KSUN | Baseline v3.4.0 (DO NOT TOUCH) |
| ~/YuROM-KSUN-MOD | Working copy with all modifications |
| ~/yurom-ksun-mod | MOD build output |

## Known Issues

No known issues have been identified yet.

## Verification Status

| Item | Status | Evidence |
|------|--------|----------|
| Kernel name | OK | RayCore-KRNL-v1.0+ in /proc/version |
| Root | OK | uid=0(root) context=u:r:ksu:s0 |
| Manager | OK | "Working - legacy" |
| Modules | OK | Systemless hosts active |
| Zygisk | OK | (from previous build) |
| AVC spoof | OK | slow_avc_audit spoofing enabled! |
| selinux_hide | OK | hooked context ops->write |
| WireGuard | OK | ip link add wg0 type wireguard succeeded |
| RootBeer | OK | Only "SELinux flag" red (false positive) |
| throne_tracker | OK | packages.list detected (5x, no deadlock) |
| pkg_observer | OK | Defer task_work works |
| Kernel panic | OK | None |

## Build Notes

### Compile Flags
- Clang r547379 (Clang 20.0.0)
- LTO enabled
- -O2 (performance) vs -Os (size)

### Image Size
- Original v3.4.0 build: 52,981,784 bytes
- RayCore-KRNL-v1.0: 52,916,248 bytes
- Small difference due to LTO + optimization

## References

- KernelSU Next: https://github.com/KernelSU-Next/KernelSU-Next
- YuROM Ultra Kernel: https://github.com/yuefdev/YuROM-Ultra-kernel
- WireGuard Linux Compat: https://git.zx2c4.com/wireguard-linux-compat/
- Clang r547379: https://android.googlesource.com/platform/prebuilts/clang/host/linux-x86/

## Author

- rayshocker
- Build date: 7 November 2026
- Base: YuROM Ultra v35 Beta + KernelSU Next v3.4.0-legacy
