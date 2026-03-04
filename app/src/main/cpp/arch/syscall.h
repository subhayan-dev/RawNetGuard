/*
 * RawSysNet Framework
 * Secure syscall-based networking for Android
 *
 * Author: Subhayan Mandal
 * Created: 04-03-2026
 */

#ifndef RAWNETGUARD_SYSCALL_H
#define RAWNETGUARD_SYSCALL_H
#pragma once
#include <stdint.h>


#if defined(__aarch64__)

/* ================= ARM64 ================= */

#define RAW_SYSCALL(num,a1,a2,a3,a4,a5,a6) ({ \
    register long x8  __asm__("x8") = num; \
    register long x0  __asm__("x0") = (long)(a1); \
    register long x1  __asm__("x1") = (long)(a2); \
    register long x2  __asm__("x2") = (long)(a3); \
    register long x3  __asm__("x3") = (long)(a4); \
    register long x4  __asm__("x4") = (long)(a5); \
    register long x5  __asm__("x5") = (long)(a6); \
    __asm__ volatile("svc 0" \
        : "+r"(x0) \
        : "r"(x1),"r"(x2),"r"(x3),"r"(x4),"r"(x5),"r"(x8) \
        : "memory"); \
    x0; \
})
#endif

#endif //RAWNETGUARD_SYSCALL_H
