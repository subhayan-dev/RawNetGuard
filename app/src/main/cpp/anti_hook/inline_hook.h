/*
 * RawSysNet Framework
 * Secure syscall-based networking for Android
 *
 * Author: Subhayan Mandal
 * Created: 04-03-2026
 */

#ifndef RAWNETGUARD_INLINE_HOOK_H
#define RAWNETGUARD_INLINE_HOOK_H
#include <stdint.h>

#define DETECT_INLINE_HOOK(func) ({                     \
    uint32_t* _code = (uint32_t*)(func);                \
    bool _hook = false;                                 \
                                                        \
    /* LDR + BR trampoline */                           \
    if(_code[0]==0x58000050 && _code[1]==0xD61F0200){   \
        CRASH_HARD();                                   \
        _hook = true;                                   \
    }                                                   \
                                                        \
    /* B instruction */                                 \
    if((_code[0] & 0xFC000000)==0x14000000){            \
        CRASH_HARD();                                   \
        _hook = true;                                   \
    }                                                   \
                                                        \
    /* BR register */                                   \
    if((_code[0] & 0xFFFFFC1F)==0xD61F0000){            \
        CRASH_HARD();                                   \
        _hook = true;                                   \
    }                                                   \
                                                        \
    _hook;                                              \
})

#endif //RAWNETGUARD_INLINE_HOOK_H
