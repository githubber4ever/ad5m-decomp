/*
 * eboard.ld - Nationstech N32G455 Linker Script for AD5M Extruder Board (Eboard)
 *
 * FLASH: 0x08010000 (448 KB, offset 64 KB for serial bootloader)
 * SRAM:  0x20000000 (128 KB, _estack = 0x20020000)
 * Preserves stock Eboard-20231012.bin section and TU link order.
 */

ENTRY(Reset_Handler)

_estack = ORIGIN(RAM) + LENGTH(RAM); /* 0x20020000 */

MEMORY
{
    FLASH (rx)  : ORIGIN = 0x08010000, LENGTH = 448K
    RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 128K
}

SECTIONS
{
    /* 1. Cortex-M4F Vector Table (0x08010000..0x0801018f, 400 B) */
    .isr_vector :
    {
        . = ALIGN(4);
        KEEP(*(.isr_vector))
        . = ALIGN(4);
    } > FLASH

    /* 2. Executable Code (.text) in exact stock TU link order */
    .text :
    {
        . = ALIGN(4);
        /* CRT & libgcc softfp helpers */
        *crti.o(.text .text.* .init .fini)
        *crtbegin.o(.text .text.*)
        *libgcc.a:*(.text .text.*)

        /* Klipper v0.11.0 MCU Core (alphabetical TUs) */
        *adccmds.o(.text .text.*)
        *basecmd.o(.text .text.*)
        *buttons.o(.text .text.*)
        *command.o(.text .text.*)
        *debugcmds.o(.text .text.*)
        *endstop.o(.text .text.*)
        *gpiocmds.o(.text .text.*)
        *i2ccmds.o(.text .text.*)
        *lcd_hd44780.o(.text .text.*)
        *lcd_st7920.o(.text .text.*)
        *neopixel.o(.text .text.*)
        *pulse_counter.o(.text .text.*)
        *pwmcmds.o(.text .text.*)
        *sched.o(.text .text.*)
        *sensor_adxl345.o(.text .text.*)
        *sensor_angle.o(.text .text.*)
        *sensor_mpu9250.o(.text .text.*)
        *spi_software.o(.text .text.*)
        *spicmds.o(.text .text.*)
        *stepper.o(.text .text.*)
        *thermocouple.o(.text .text.*)
        *tmcuart.o(.text .text.*)
        *trsync.o(.text .text.*)

        /* FlashForge N32G455 Eboard Port, CMSIS/IRQ, main & SysTick */
        *ff_lookup.o(.text .text.*)
        *ff_uart_dma.o(.text .text.*)
        *ff_system.o(.text .text.*)
        *ff_loadcell_tvoc.o(.text .text.*)
        *n32g45x_it.o(.text .text.*)
        *ff_gpio_adc.o(.text .text.*)
        *ff_gpio_write.o(.text .text.*)
        *ff_spi_i2c_pwm.o(.text .text.*)
        *armcm_boot.o(.text.main)
        *ff_main.o(.text .text.*)
        *armcm_boot.o(.text.irq_* .text.clear_active_irq .text.armcm_reset)
        *cmsis_irq.o(.text .text.*)
        *armcm_timer.o(.text .text.*)

        /* Reset_Handler & Default_Handler */
        *armcm_boot.o(.text.Reset_Handler .text.Default_Handler)
        *startup_n32g45x.o(.text .text.*)

        /* Nationstech N32G45x StdPeriph SDK */
        *n32g45x_gpio.o(.text .text.*)
        *n32g45x_usart.o(.text .text.*)
        *n32g45x_rcc.o(.text .text.*)
        *n32g45x_misc_exti.o(.text .text.*)
        *n32g45x_adc.o(.text .text.*)
        *n32g45x_tim.o(.text .text.*)
        *n32g45x_flash_pwr.o(.text .text.*)
        *n32g45x_dma_bkp.o(.text .text.*)

        /* newlib-nano & remaining C runtime */
        *newlib_crt.o(.text .text.*)
        *libc_nano.a:*(.text .text.*)
        *armcm_boot.o(.text._init .text._fini)
        *(.text .text.*)
        *(.glue_7)
        *(.glue_7t)
        KEEP(*(.init))
        KEEP(*(.fini))
        . = ALIGN(4);
        _etext = .;
    } > FLASH

    /* 3. C Runtime Init/Preinit Arrays */
    .preinit_array :
    {
        . = ALIGN(4);
        PROVIDE_HIDDEN(__preinit_array_start = .);
        KEEP(*(.preinit_array*))
        PROVIDE_HIDDEN(__preinit_array_end = .);
    } > FLASH

    .init_array :
    {
        . = ALIGN(4);
        PROVIDE_HIDDEN(__init_array_start = .);
        KEEP(*(SORT(.init_array.*)))
        KEEP(*(.init_array*))
        PROVIDE_HIDDEN(__init_array_end = .);
    } > FLASH

    .fini_array :
    {
        . = ALIGN(4);
        PROVIDE_HIDDEN(__fini_array_start = .);
        KEEP(*(SORT(.fini_array.*)))
        KEEP(*(.fini_array*))
        PROVIDE_HIDDEN(__fini_array_end = .);
    } > FLASH

    /* 4. Read-Only Data (.rodata: strings, encoders, identify dict, command_index) */
    .rodata :
    {
        . = ALIGN(4);
        *(.rodata)
        *(.rodata.*)
        . = ALIGN(4);
        KEEP(*(.rodata.command_identify_data))
        . = ALIGN(4);
        KEEP(*(.rodata.command_index))
        . = ALIGN(4);
    } > FLASH

    .ARM.extab : { *(.ARM.extab* .gnu.linkonce.armextab.*) } > FLASH
    .ARM :
    {
        __exidx_start = .;
        *(.ARM.exidx*)
        __exidx_end = .;
    } > FLASH

    /* 5. Initialized Data (.data: LMA in FLASH, VMA in SRAM @ 0x20000000) */
    _sidata = LOADADDR(.data);

    .data :
    {
        . = ALIGN(4);
        _sdata = .;
        *(.data)
        *(.data.*)
        . = ALIGN(4);
        _edata = .;
    } > RAM AT > FLASH

    /* 6. Zero-Initialized Data (.bss) */
    .bss (NOLOAD) :
    {
        . = ALIGN(4);
        _sbss = .;
        __bss_start__ = _sbss;
        *(.bss)
        *(.bss.*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
        __bss_end__ = _ebss;
    } > RAM

    PROVIDE(end = _ebss);
    PROVIDE(_end = _ebss);

    /DISCARD/ :
    {
        *(.comment)
        *(.note.*)
    }
}
