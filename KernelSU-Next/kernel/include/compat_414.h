/* Compatibility shims for Linux 4.14 (Samsung Exynos 9820) */
#ifndef __KSU_COMPAT_414_H
#define __KSU_COMPAT_414_H

#include <linux/version.h>
#include <linux/sched.h>
#include <linux/task_work.h>

/* TWA_RESUME was added in 5.8; 4.14 task_work_add takes bool notify */
#ifndef TWA_RESUME
#define TWA_RESUME true
#endif

#endif /* __KSU_COMPAT_414_H */
