/**
 * startup_n32g45x.S - Nationstech N32G455 ARM Cortex-M4F Reset & Default Handlers
 *
 * Clean-room reconstruction matching Mainboard-20230831.bin (0x08006c5c..0x08006ca7)
 * and Eboard-20231012.bin (0x08015e7c..0x08015ec7).
 */

    .syntax unified
    .cpu cortex-m4
    .fpu fpv4-sp-d16
    .thumb

    .global Reset_Handler
    .global Default_Handler

    /* Linker script symbols are referenced by ldr =imm below via the
       literal pool (.ltorg); no stray .word block in the default .text
       section (unreferenced, would be orphan/GC'd dead data). */

    .section .text.Reset_Handler, "ax", %progbits
    .weak Reset_Handler
    .type Reset_Handler, %function
Reset_Handler:
    /* Copy .data initializers from FLASH (_sidata) to SRAM (_sdata.._edata) */
    movs    r1, #0
    b       LoopCopyDataInit

CopyDataInit:
    ldr     r3, =_sidata
    ldr     r3, [r3, r1]
    str     r3, [r0, r1]
    adds    r1, r1, #4

LoopCopyDataInit:
    ldr     r0, =_sdata
    ldr     r3, =_edata
    adds    r2, r0, r1
    cmp     r2, r3
    bcc     CopyDataInit

    /* Zero-initialize .bss (_sbss.._ebss) */
    ldr     r2, =_sbss
    b       LoopFillZerobss

FillZerobss:
    movs    r3, #0
    str     r3, [r2], #4

LoopFillZerobss:
    ldr     r3, =_ebss
    cmp     r2, r3
    bcc     FillZerobss

    /* Clock/FPU/VTOR initialization, C runtime constructors, and main() */
    bl      SystemInit
    bl      __libc_init_array
    bl      main
    bx      lr
    .size Reset_Handler, .-Reset_Handler

    .section .text.Default_Handler, "ax", %progbits
    .type Default_Handler, %function
Default_Handler:
Infinite_Loop:
    b       Infinite_Loop
    .size Default_Handler, .-Default_Handler
