/*
 * RawSysNet Framework
 * Secure syscall-based networking for Android
 *
 * Author: Subhayan Mandal
 * Created: 04-03-2026
 */

#ifndef RAWNETGUARD_CALLER_CHECK_H
#define RAWNETGUARD_CALLER_CHECK_H
#include <stdint.h>
#include <elf.h>

#define CHECK_CALLER() ({                                                       \
    int _ok = 0;                                                                   \
                                                                                   \
    uintptr_t _addr = (uintptr_t)__builtin_return_address(0);                     \
                                                                                   \
    uintptr_t _tls;                                                                \
    asm volatile("mrs %0, tpidr_el0" : "=r"(_tls));                                \
                                                                                   \
    if (!_tls) {                                                                   \
        __builtin_trap();                                                       \
         CRASH_HARD();                                                                       \
    }                                                                              \
                                                                                   \
    uintptr_t _p = _addr & ~0xFFFUL;                                               \
    uintptr_t _base = 0;                                                           \
                                                                                   \
    for (int _scan = 0; _scan < 4096; _scan++) {                                   \
        unsigned char* _e = (unsigned char*)_p;                                    \
        if (_e[0]==0x7F && _e[1]=='E' && _e[2]=='L' && _e[3]=='F') {               \
            _base = _p;                                                            \
            break;                                                                 \
        }                                                                          \
        _p -= 0x1000;                                                              \
    }                                                                              \
                                                                                   \
    if (!_base) {                                                               \
          CRASH_HARD(); \
        __builtin_trap();                                                          \
    }                                                                              \
                                                                                   \
    Elf64_Ehdr* _eh = (Elf64_Ehdr*)_base;                                          \
    Elf64_Phdr* _ph = (Elf64_Phdr*)(_base + _eh->e_phoff);                         \
                                                                                   \
    uintptr_t _end = _base;                                                        \
                                                                                   \
    for (int _i = 0; _i < _eh->e_phnum; _i++) {                                    \
        if (_ph[_i].p_type == PT_LOAD) {                                           \
            uintptr_t _seg = _base + _ph[_i].p_vaddr + _ph[_i].p_memsz;            \
            if (_seg > _end) _end = _seg;                                          \
        }                                                                          \
    }                                                                              \
                                                                                   \
    if (_addr >= _base && _addr < _end) {                                          \
        _ok = 1;                                                                   \
    } else {                                                                    \
          CRASH_HARD(); \
        __builtin_trap();                                                          \
    }                                                                              \
                                                                                   \
    _ok;                                                                           \
})

#endif //RAWNETGUARD_CALLER_CHECK_H
