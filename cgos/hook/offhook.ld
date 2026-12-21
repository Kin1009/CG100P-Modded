/* V1PWR: the power-off payload, linked where the OS hook runs it (the
   VRAM's memory through P1, cu-loader src/blob/hooks.S) */
OUTPUT_ARCH(sh4)
ENTRY(_hook_start)
SECTIONS
{
    . = 0x8C000000;
    .text : {
        KEEP(*(.text.head))
        *(.text.main)
        KEEP(*(.text.owner))
        *(.text .text.*)
        *(.rodata .rodata.*)
        *(.data .data.*)
        . = ALIGN(4);
    }
    .bss (NOLOAD) : {
        ___bss_start = .;
        *(.bss .bss.* COMMON)
        . = ALIGN(4);
        ___bss_end = .;
    }
    /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) *(.debug*) }
}
