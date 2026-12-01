# RayCore-KRNL-v1.0 — Kernel Custom untuk Samsung Galaxy S10 (Exynos 9820)

## Ringkasan

Kernel kustom berbasis YuROM Ultra v35 Beta, dengan KernelSU Next v3.4.0-legacy
dan berbagai modifikasi performa, keamanan, serta fitur tambahan.

- **Nama**: RayCore-KRNL-v1.0
- **Base**: YuROM Ultra v35 Beta (kernel 4.14.356-openela-rc1)
- **KSUN**: v3.4.0-legacy (commit 8af3d4fe)
- **Build**: 7 November 2026
- **Status**: Working — Root, Modul, Zygisk, WireGuard, AVC hide

## Perangkat Target

- **Model**: Samsung Galaxy S10 (beyond1lte)
- **Chipset**: Exynos 9820
- **Kernel**: 4.14.356-openela-rc1
- **ROM**: YuROM Ultra v35 Beta

## Modifikasi yang Diterapkan

### 1. Kernel Identity
- CONFIG_LOCALVERSION="-RayCore-KRNL-v1.0" (dari -ArtisanKRNL-v3.1.5)
- File: arch/arm64/configs/exynos9820_defconfig:50

### 2. Optimasi Performa
- CONFIG_CC_OPTIMIZE_FOR_PERFORMANCE=y (dari -Os ke -O2)
- File: arch/arm64/configs/ksu.config

### 3. AVC Audit Hook
- Tambah pemanggilan ksu_handle_slow_avc_audit(&tsid) di slow_avc_audit()
- File: security/selinux/avc.c
- Efek: su_sid (1940) diganti priv_app_sid (1890) sebelum log AVC ditulis
- Bukti: KernelSU: avc_spoof/init: slow_avc_audit spoofing enabled!

### 4. Cherry-Pick dari v3.4.1/v3.4.2
| Commit | Deskripsi | Status |
|--------|-----------|--------|
| b32512b6 | avtab iteration macro fix | OK |
| 99e05c30 | avtab removal length + xperms | OK |
| 3582bdb4 | throne_tracker deadlock fix | OK |
| c4aa7d9a | pkg_observer defer to task_work | OK |
| c6f3978e | RCU SELinux policy access | Skip (tidak relevan .ss) |
| 4878e69d | policydb.len sync | Skip (konflik .policy) |
| 53390585 | permission check sequence | Skip (selinux_hide.c v3.4.2) |

### 5. WireGuard
- CONFIG_WIREGUARD=y — sudah ada di defconfig Samsung
- Interface wg0 bisa dibuat via: ip link add wg0 type wireguard
- Versi: 1.0.20220627

### 6. Fitur Bawaan yang Sudah Aktif
- BBR TCP: tcp_congestion_control=bbr (sudah default)
- ZRAM: 8 GB, algoritma lz4 aktif
- schedutil: governor default
- selinux_hide: hooked context ops->write

## Build Instructions

Prasyarat:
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

Boot Image (dari yang paling stabil):
| File | Deskripsi |
|------|-----------|
| boot-ksun-340.img | KSUN v3.4.0 baseline (tanpa modif) |
| boot-raycore-v1.img | Nama + optimasi |
| boot-raycore-v2-avc.img | + AVC hook |
| boot-raycore-v3-cherry.img | + avtab fixes |
| boot-raycore-v4-stability.img | + throne/pkg fixes |

Source Code:
| Direktori | Deskripsi |
|-----------|-----------|
| ~/YuROM-KSUN | Baseline v3.4.0 (JANGAN SENTUH) |
| ~/YuROM-KSUN-MOD | Working copy dengan semua modifikasi |
| ~/yurom-ksun-mod | Output build MOD |

Recovery via TWRP:
1. Reboot ke TWRP (Power + Vol Up + Home)
2. Install -> pilih boot-raycore-v4-stability.img -> Boot
3. Atau restore backup Boot dari TWRP

## Known Issues

### 1. RootBeer "SELinux Flag" False Positive
- Gejala: RootBeer menunjukkan merah di "SELinux flag"
- Penyebab: RootBeer versi lama membaca ro.build.selinux=1 dan menganggapnya "bad result"
- Dampak: Bukan indikasi root, tidak perlu diperbaiki
- Catatan: RootBeer versi terbaru sudah menghapus pemeriksaan ini

### 2. I/O Scheduler Tidak Muncul
- Gejala: kyber dan bfq tidak muncul di /sys/block/sda/queue/scheduler
- Penyebab: Storage S10 adalah legacy single-queue, bukan blk-mq
- Dampak: Tidak ada, cfq sudah optimal untuk UFS 2.1

### 3. Play Integrity Mungkin Gagal
- Gejala: MEETS_DEVICE_INTEGRITY gagal
- Penyebab: Unlocked bootloader + custom kernel
- Dampak: Beberapa aplikasi banking mungkin menolak
- Catatan: Ini keterbatasan hardware attestation, bukan masalah KSUN

## Status Verifikasi

| Item | Status | Bukti |
|------|--------|-------|
| Kernel name | OK | RayCore-KRNL-v1.0+ di /proc/version |
| Root | OK | uid=0(root) context=u:r:ksu:s0 |
| Manager | OK | "Working - legacy" |
| Modul | OK | Systemless hosts aktif |
| Zygisk | OK | (dari build sebelumnya) |
| AVC spoof | OK | slow_avc_audit spoofing enabled! |
| selinux_hide | OK | hooked context ops->write |
| WireGuard | OK | ip link add wg0 type wireguard berhasil |
| RootBeer | OK | Hanya "SELinux flag" merah (false positive) |
| throne_tracker | OK | packages.list detected (5x, tanpa deadlock) |
| pkg_observer | OK | Defer task_work bekerja |
| Kernel panic | OK | Tidak ada |

## Catatan Build

### LTO Inlining
- Patch avc.c di-inline oleh LTO — tidak muncul sebagai fungsi terpisah di System.map
- Bukti: SHA256 berbeda, movk x10, #0xc (shrink_size baru) di vmlinux
- Ini normal, bukan error

### Compile Flags
- Clang r547379 (Clang 20.0.0)
- LTO enabled
- -O2 (performance) vs -Os (size)

### Ukuran Image
- Build v3.4.0 asli: 52,981,784 bytes
- RayCore-KRNL-v1.0: 52,916,248 bytes
- Perbedaan kecil karena LTO + optimasi

## Referensi

- KernelSU Next: https://github.com/KernelSU-Next/KernelSU-Next
- YuROM Ultra Kernel: https://github.com/yuefdev/YuROM-Ultra-kernel
- WireGuard Linux Compat: https://git.zx2c4.com/wireguard-linux-compat/
- Clang r547379: https://android.googlesource.com/platform/prebuilts/clang/host/linux-x86/

## Author

- rayshocker
- Build date: 7 November 2026
- Base: YuROM Ultra v35 Beta + KernelSU Next v3.4.0-legacy

## Modifikasi Tambahan (Fase 2)

### 7. Cherry-Pick Stabilitas v3.4.2
- `3582bdb4` throne_tracker: avoid deadlocks on iterate_dir
- `c4aa7d9a` pkg_observer: defer track_throne to task_work
- File: kernel/manager/throne_tracker.c, kernel/manager/pkg_observer.c
- Bukti: packages.list detected (5x, tanpa deadlock)

### 8. module_blacklist
- Integrasi dari v3.4.2 (`edad8990`)
- File baru: kernel/feature/module_blacklist.c/.h
- Patch: Kbuild, core/init.c, symbol_resolver (pindah ke luar guard)
- Status: Terintegrasi, tapi tidak relevan untuk S10 (tidak ada modul anti-root)

### 9. shell_su_adb_only
- Integrasi dari v3.4.2 (`0e17f69b`)
- File baru: kernel/feature/shell_su_adb_only.c/.h
- Patch: Kbuild, core/init.c, allowlist.c/h, dispatch.c, uapi/feature.h
- Dependensi: is_adbd(), cached_adbd_sid di selinux.c/h
- Hardcode: static_key_enable di init (karena tidak ada ksud)
- Cache: cache_sid() dipanggil di normal boot (setelah syscall_hook_manager_init)
- Bukti:
  - feature: registered handler for shell_su_adb_only (id=6)
  - shell_su_adb_only: enabled by default
  - Cached adbd SID: 68
  - ADB shell su: root ✅
  - Orphan process su: denied ✅
