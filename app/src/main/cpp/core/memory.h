/*
 * RawSysNet Framework
 * Secure syscall-based networking for Android
 *
 * Author: Subhayan Mandal
 * Created: 04-03-2026
 */

#ifndef RAWNETGUARD_MEMORY_H
#define RAWNETGUARD_MEMORY_H
#include <stddef.h>
#include "inline_hook.h"


#define CRASH_HARD() do { \
    __builtin_trap(); \
    volatile int* _p = (int*)0; \
    *_p = 0x1337; \
    while(1){} \
} while(0)

void* raw_memcpy(void* dst,const void* src,size_t n)
{
    int chkcaller = CHECK_CALLER();
    // if inline hook is detected then it will directly crash
    bool hook = DETECT_INLINE_HOOK((void*)raw_memcpy);

    unsigned char* d=(unsigned char*)dst;
    const unsigned char* s=(const unsigned char*)src;

    for(size_t i=0;i<n;i++)
        d[i]=s[i];

    return dst;
}

#endif //RAWNETGUARD_MEMORY_H
