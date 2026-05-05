#pragma once
#include <stdint.h>

// Snapshot of x86 general-purpose registers as left on the stack by `pushad`.
// Order matches the on-stack layout PUSHAD produces (low → high address):
//   edi, esi, ebp, esp_orig, ebx, edx, ecx, eax
// Patch entry-point trampolines pass `pushad`'s frame as a REGISTERS-by-value
// argument so the receiving C function can read register values at the
// patched site.
struct REGISTERS
{
    uint32_t edi;
    uint32_t esi;
    uint32_t ebp;
    uint32_t esp;
    uint32_t ebx;
    uint32_t edx;
    uint32_t ecx;
    uint32_t eax;
};
