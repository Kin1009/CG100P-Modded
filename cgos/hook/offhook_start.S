/* V1PWR: the power-off payload's header, at its first byte (0x8C000000).
   CUHOOKS.BIN's entry points at hook_start (CG100+ takes its offset from
   offhook_bin.c). The header lets CG100+ check what it writes. */
    .section .text.head, "ax"
    .global _hook_mode
    .global _hook_start
    .align 2
_hook_header:
    .ascii  "CUPO"              /* +0 */
    .long   1                   /* +4 layout */
_hook_mode:
    .long   1                   /* +8 mode: 1 the picture, 0 black, 2 none (CG100+ sets it); +0x100: ON restarts the OS (V101FIX) */
    .long   _hook_start - _hook_header   /* +12 the entry's offset */
    .long   ___bss_end - _hook_header    /* +16 the bytes it needs (bss included) */
    .long   0, 0, 0             /* +20 */
/* r4 = the context; r0 = the answer. The stack is the OS caller's. */
_hook_start:
    mov.l   .Lmain, r0
    jmp     @r0
    nop
    .align 2
.Lmain: .long _hook_main
