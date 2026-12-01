// SPDX-License-Identifier: GPL-2.0
#include <linux/types.h>
#include <linux/uaccess.h>
#include <linux/string.h>
#include <linux/cred.h>
#include <linux/susfs.h>
#include <linux/susfs_def.h>

#include "klog.h"

#define KERNEL_SU_OPTION 0xDEADBEEF

/* Mapping bit — sesuai ksu_susfs main.c */
#define SUSFS_FEAT_SUS_PATH              (1ULL << 0)
#define SUSFS_FEAT_SUS_MOUNT             (1ULL << 1)
#define SUSFS_FEAT_AUTO_ADD_SUS_KSU      (1ULL << 2)
#define SUSFS_FEAT_AUTO_ADD_SUS_BIND     (1ULL << 3)
#define SUSFS_FEAT_SUS_KSTAT             (1ULL << 4)
#define SUSFS_FEAT_SUS_OVERLAYFS         (1ULL << 5)
#define SUSFS_FEAT_TRY_UMOUNT            (1ULL << 6)
#define SUSFS_FEAT_AUTO_ADD_TRY_UMOUNT   (1ULL << 7)
#define SUSFS_FEAT_SPOOF_UNAME           (1ULL << 8)
#define SUSFS_FEAT_ENABLE_LOG            (1ULL << 9)
#define SUSFS_FEAT_HIDE_KSU_SUSFS_SYMS   (1ULL << 10)
#define SUSFS_FEAT_SPOOF_CMDLINE         (1ULL << 11)
#define SUSFS_FEAT_OPEN_REDIRECT         (1ULL << 12)
#define SUSFS_FEAT_SUS_SU                (1ULL << 13)
#define SUSFS_FEAT_HAS_MAGIC_MOUNT       (1ULL << 14)

int ksu_handle_susfs_prctl(int option, unsigned long arg2, unsigned long arg3,
                           unsigned long arg4, unsigned long arg5)
{
    void __user *result = (void __user *)arg5;
    int error = 0;

    if (option != KERNEL_SU_OPTION)
        return -ENOSYS;

    if (current_uid().val != 0)
        return -EPERM;

#ifdef CONFIG_KSU_SUSFS
    if (arg2 == CMD_SUSFS_SHOW_VERSION) {
        const char version[] = "v1.5.5";
        if (copy_to_user((void __user *)arg3, version, sizeof(version)))
            return -EFAULT;
        if (copy_to_user(result, &error, sizeof(error)))
            return -EFAULT;
        pr_info("susfs_prctl: SHOW_VERSION handled\n");
        return 0;
    }

    if (arg2 == CMD_SUSFS_SHOW_ENABLED_FEATURES) {
        u64 features = 0;
#ifdef CONFIG_KSU_SUSFS_SUS_PATH
        features |= SUSFS_FEAT_SUS_PATH;
#endif
#ifdef CONFIG_KSU_SUSFS_SUS_MOUNT
        features |= SUSFS_FEAT_SUS_MOUNT;
#endif
#ifdef CONFIG_KSU_SUSFS_AUTO_ADD_SUS_KSU_DEFAULT_MOUNT
        features |= SUSFS_FEAT_AUTO_ADD_SUS_KSU;
#endif
#ifdef CONFIG_KSU_SUSFS_AUTO_ADD_SUS_BIND_MOUNT
        features |= SUSFS_FEAT_AUTO_ADD_SUS_BIND;
#endif
#ifdef CONFIG_KSU_SUSFS_SUS_KSTAT
        features |= SUSFS_FEAT_SUS_KSTAT;
#endif
#ifdef CONFIG_KSU_SUSFS_TRY_UMOUNT
        features |= SUSFS_FEAT_TRY_UMOUNT;
#endif
#ifdef CONFIG_KSU_SUSFS_AUTO_ADD_TRY_UMOUNT_FOR_BIND_MOUNT
        features |= SUSFS_FEAT_AUTO_ADD_TRY_UMOUNT;
#endif
#ifdef CONFIG_KSU_SUSFS_SPOOF_UNAME
        features |= SUSFS_FEAT_SPOOF_UNAME;
#endif
#ifdef CONFIG_KSU_SUSFS_ENABLE_LOG
        features |= SUSFS_FEAT_ENABLE_LOG;
#endif
#ifdef CONFIG_KSU_SUSFS_HIDE_KSU_SUSFS_SYMBOLS
        features |= SUSFS_FEAT_HIDE_KSU_SUSFS_SYMS;
#endif
#ifdef CONFIG_KSU_SUSFS_SPOOF_CMDLINE_OR_BOOTCONFIG
        features |= SUSFS_FEAT_SPOOF_CMDLINE;
#endif
#ifdef CONFIG_KSU_SUSFS_OPEN_REDIRECT
        features |= SUSFS_FEAT_OPEN_REDIRECT;
#endif
#ifdef CONFIG_KSU_SUSFS_SUS_SU
        features |= SUSFS_FEAT_SUS_SU;
#endif
#ifdef CONFIG_KSU_SUSFS_HAS_MAGIC_MOUNT
        features |= SUSFS_FEAT_HAS_MAGIC_MOUNT;
#endif
        if (copy_to_user((void __user *)arg3, &features, sizeof(features)))
            return -EFAULT;
        if (copy_to_user(result, &error, sizeof(error)))
            return -EFAULT;
        pr_info("susfs_prctl: SHOW_ENABLED_FEATURES handled\n");
        return 0;
    }

#ifdef CONFIG_KSU_SUSFS_SUS_PATH
    if (arg2 == CMD_SUSFS_ADD_SUS_PATH) {
        if (!access_ok(VERIFY_READ, (void __user *)arg3, sizeof(struct st_susfs_sus_path))) {
            pr_err("susfs_prctl: ADD_SUS_PATH arg3 not accessible\n");
            return -EFAULT;
        }
        error = susfs_add_sus_path((struct st_susfs_sus_path __user *)arg3);
        if (copy_to_user(result, &error, sizeof(error)))
            return -EFAULT;
        pr_info("susfs_prctl: ADD_SUS_PATH ret=%d\n", error);
        return 0;
    }
#endif

#ifdef CONFIG_KSU_SUSFS_SPOOF_UNAME
    if (arg2 == CMD_SUSFS_SET_UNAME) {
        if (!access_ok(VERIFY_READ, (void __user *)arg3, sizeof(struct st_susfs_uname))) {
            pr_err("susfs_prctl: SET_UNAME arg3 not accessible\n");
            return -EFAULT;
        }
        error = susfs_set_uname((struct st_susfs_uname __user *)arg3);
        if (copy_to_user(result, &error, sizeof(error)))
            return -EFAULT;
        pr_info("susfs_prctl: SET_UNAME ret=%d\n", error);
        return 0;
    }
#endif

#ifdef CONFIG_KSU_SUSFS_SUS_KSTAT
    if (arg2 == CMD_SUSFS_ADD_SUS_KSTAT) {
        if (!access_ok(VERIFY_READ, (void __user *)arg3, sizeof(struct st_susfs_sus_kstat))) {
            pr_err("susfs_prctl: ADD_SUS_KSTAT arg3 not accessible\n");
            return -EFAULT;
        }
        error = susfs_add_sus_kstat((struct st_susfs_sus_kstat __user *)arg3);
        if (copy_to_user(result, &error, sizeof(error)))
            return -EFAULT;
        pr_info("susfs_prctl: ADD_SUS_KSTAT ret=%d\n", error);
        return 0;
    }
#endif

#ifdef CONFIG_KSU_SUSFS_OPEN_REDIRECT
    if (arg2 == CMD_SUSFS_ADD_OPEN_REDIRECT) {
        if (!access_ok(VERIFY_READ, (void __user *)arg3, sizeof(struct st_susfs_open_redirect))) {
            pr_err("susfs_prctl: ADD_OPEN_REDIRECT arg3 not accessible\n");
            return -EFAULT;
        }
        error = susfs_add_open_redirect((struct st_susfs_open_redirect __user *)arg3);
        if (copy_to_user(result, &error, sizeof(error)))
            return -EFAULT;
        pr_info("susfs_prctl: ADD_OPEN_REDIRECT ret=%d\n", error);
        return 0;
    }
#endif
#ifdef CONFIG_KSU_SUSFS_SUS_MOUNT
    if (arg2 == CMD_SUSFS_ADD_SUS_MOUNT) {
        if (!access_ok(VERIFY_READ, (void __user *)arg3, sizeof(struct st_susfs_sus_mount))) {
            pr_err("susfs_prctl: ADD_SUS_MOUNT arg3 not accessible\n");
            return -EFAULT;
        }
        error = susfs_add_sus_mount((struct st_susfs_sus_mount __user *)arg3);
        if (copy_to_user(result, &error, sizeof(error)))
            return -EFAULT;
        pr_info("susfs_prctl: ADD_SUS_MOUNT ret=%d\n", error);
        return 0;
    }
#endif

#ifdef CONFIG_KSU_SUSFS_SUS_KSTAT
    if (arg2 == CMD_SUSFS_UPDATE_SUS_KSTAT) {
        if (!access_ok(VERIFY_READ, (void __user *)arg3, sizeof(struct st_susfs_sus_kstat))) {
            pr_err("susfs_prctl: UPDATE_SUS_KSTAT arg3 not accessible\n");
            return -EFAULT;
        }
        error = susfs_update_sus_kstat((struct st_susfs_sus_kstat __user *)arg3);
        if (copy_to_user(result, &error, sizeof(error)))
            return -EFAULT;
        pr_info("susfs_prctl: UPDATE_SUS_KSTAT ret=%d\n", error);
        return 0;
    }
#endif

#ifdef CONFIG_KSU_SUSFS_TRY_UMOUNT
    if (arg2 == CMD_SUSFS_ADD_TRY_UMOUNT) {
        if (!access_ok(VERIFY_READ, (void __user *)arg3, sizeof(struct st_susfs_try_umount))) {
            pr_err("susfs_prctl: ADD_TRY_UMOUNT arg3 not accessible\n");
            return -EFAULT;
        }
        error = susfs_add_try_umount((struct st_susfs_try_umount __user *)arg3);
        if (copy_to_user(result, &error, sizeof(error)))
            return -EFAULT;
        pr_info("susfs_prctl: ADD_TRY_UMOUNT ret=%d\n", error);
        return 0;
    }
#endif

#ifdef CONFIG_KSU_SUSFS_TRY_UMOUNT
    if (arg2 == CMD_SUSFS_RUN_UMOUNT_FOR_CURRENT_MNT_NS) {
        extern void susfs_run_try_umount_for_current_mnt_ns(void);
        susfs_run_try_umount_for_current_mnt_ns();
        error = 0;
        if (copy_to_user(result, &error, sizeof(error)))
            return -EFAULT;
        pr_info("susfs_prctl: RUN_UMOUNT_FOR_CURRENT_MNT_NS done\n");
        return 0;
    }
#endif

#ifdef CONFIG_KSU_SUSFS_SPOOF_CMDLINE_OR_BOOTCONFIG
    if (arg2 == CMD_SUSFS_SET_CMDLINE_OR_BOOTCONFIG) {
        if (!access_ok(VERIFY_READ, (void __user *)arg3, SUSFS_FAKE_CMDLINE_OR_BOOTCONFIG_SIZE)) {
            pr_err("susfs_prctl: SET_CMDLINE_OR_BOOTCONFIG arg3 not accessible\n");
            return -EFAULT;
        }
        error = susfs_set_cmdline_or_bootconfig((char __user *)arg3);
        if (copy_to_user(result, &error, sizeof(error)))
            return -EFAULT;
        pr_info("susfs_prctl: SET_CMDLINE_OR_BOOTCONFIG ret=%d\n", error);
        return 0;
    }
#endif


#endif /* CONFIG_KSU_SUSFS */

    return -ENOSYS;
}
