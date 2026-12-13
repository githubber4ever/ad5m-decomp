/*
 * mainboard.ld - Nationstech N32G455 Linker Script for AD5M Mainboard
 *
 * FLASH: 0x08000000 (512K), SRAM: 0x20000000 (128 KB, _estack = 0x20020000)
 */

ENTRY(Reset_Handler)

_estack = ORIGIN(RAM) + LENGTH(RAM); /* 0x20020000 */

MEMORY
{
    FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 512K
    RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 128K
}

SECTIONS
{
    /* 1. Cortex-M4F Vector Table (400 B) */
    .isr_vector :
    {
        . = ALIGN(4);
        KEEP(*(.isr_vector))
        . = ALIGN(4);
    } > FLASH

    /* 2. Executable Code (.text) in exact stock section order */
    .text :
    {
        . = ALIGN(4);
        /* CRT, libgcc softfp helpers, and libc_nano .text (memchr/setjmp/strcmp) */
        *crtbegin.o(.text .text.*)
        *libgcc.a:*(.text .text.*)
        *libc_nano.a:*(.text)
        /* src/mcu/adccmds.c */
        *adccmds.o(.text.command_config_analog_in)
        *adccmds.o(.text.analog_in_event)
        *adccmds.o(.text.command_query_analog_in)
        *adccmds.o(.text.analog_in_task)
        *adccmds.o(.text.analog_in_shutdown)
        /* src/mcu/basecmd.c */
        *basecmd.o(.text.move_queue_setup_shutdown)
        *basecmd.o(.text.alloc_init)
        *basecmd.o(.text.alloc_chunk)
        *basecmd.o(.text.move_free)
        *basecmd.o(.text.move_alloc)
        *basecmd.o(.text.move_queue_empty)
        *basecmd.o(.text.move_queue_first)
        *basecmd.o(.text.move_queue_push)
        *basecmd.o(.text.move_queue_pop)
        *basecmd.o(.text.move_queue_clear)
        *basecmd.o(.text.move_queue_setup)
        *basecmd.o(.text.move_free_init)
        *basecmd.o(.text.oid_lookup)
        *basecmd.o(.text.oid_alloc)
        *basecmd.o(.text.oid_next)
        *basecmd.o(.text.command_allocate_oids)
        *basecmd.o(.text.command_get_config)
        *basecmd.o(.text.command_finalize_config)
        *basecmd.o(.text.command_get_clock)
        *basecmd.o(.text.command_get_uptime)
        *basecmd.o(.text.stats_update)
        *basecmd.o(.text.command_emergency_stop)
        *basecmd.o(.text.command_clear_shutdown)
        *basecmd.o(.text.command_identify)
        /* src/mcu/buttons.c */
        *buttons.o(.text.buttons_event)
        *buttons.o(.text.command_config_buttons)
        *buttons.o(.text.command_buttons_add)
        *buttons.o(.text.command_buttons_query)
        *buttons.o(.text.command_buttons_ack)
        *buttons.o(.text.buttons_task)
        /* src/mcu/command.c */
        *command.o(.text.command_decode_ptr)
        *command.o(.text.command_parsef)
        *command.o(.text.command_encode_and_frame)
        *command.o(.text.command_sendf)
        *command.o(.text.sendf_shutdown)
        *command.o(.text.command_find_block)
        *command.o(.text.command_dispatch)
        *command.o(.text.command_send_ack)
        /* src/mcu/debugcmds.c */
        *debugcmds.o(.text.command_debug_read)
        *debugcmds.o(.text.command_debug_write)
        *debugcmds.o(.text.command_debug_ping)
        *debugcmds.o(.text.command_debug_nop)
        /* src/mcu/endstop.c */
        *endstop.o(.text.command_config_endstop)
        *endstop.o(.text.endstop_oversample_event)
        *endstop.o(.text.endstop_event)
        *endstop.o(.text.command_endstop_home)
        *endstop.o(.text.command_endstop_query_state)
        /* src/mcu/gpiocmds.c */
        *gpiocmds.o(.text.command_config_digital_out)
        *gpiocmds.o(.text.digital_load_event)
        *gpiocmds.o(.text.digital_toggle_event)
        *gpiocmds.o(.text.command_set_digital_out_pwm_cycle)
        *gpiocmds.o(.text.command_queue_digital_out)
        *gpiocmds.o(.text.command_update_digital_out)
        *gpiocmds.o(.text.digital_out_shutdown)
        *gpiocmds.o(.text.command_set_digital_out)
        /* src/mcu/i2ccmds.c */
        *i2ccmds.o(.text.command_config_i2c)
        *i2ccmds.o(.text.i2cdev_oid_lookup)
        *i2ccmds.o(.text.command_i2c_write)
        *i2ccmds.o(.text.command_i2c_read)
        *i2ccmds.o(.text.command_i2c_modify_bits)
        /* src/mcu/lcd_hd44780.c */
        *lcd_hd44780.o(.text.initial_pins_setup)
        *lcd_hd44780.o(.text.hd44780_xmit_nibble)
        *lcd_hd44780.o(.text.hd44780_xmit_byte)
        *lcd_hd44780.o(.text.command_config_hd44780)
        *lcd_hd44780.o(.text.command_hd44780_send_cmds)
        *lcd_hd44780.o(.text.command_hd44780_send_data)
        *lcd_hd44780.o(.text.hd44780_shutdown)
        /* src/mcu/lcd_st7920.c */
        *lcd_st7920.o(.text.st7920_xmit_byte)
        *lcd_st7920.o(.text.command_config_st7920)
        *lcd_st7920.o(.text.st7920_xmit)
        *lcd_st7920.o(.text.command_st7920_send_cmds)
        *lcd_st7920.o(.text.command_st7920_send_data)
        *lcd_st7920.o(.text.lcd_st7920_shutdown)
        /* src/mcu/neopixel.c */
        *neopixel.o(.text.command_config_neopixel)
        *neopixel.o(.text.command_neopixel_update)
        *neopixel.o(.text.command_neopixel_send)
        /* src/mcu/pulse_counter.c */
        *pulse_counter.o(.text.command_config_counter)
        *pulse_counter.o(.text.counter_event)
        *pulse_counter.o(.text.command_query_counter)
        *pulse_counter.o(.text.counter_task)
        /* src/mcu/pwmcmds.c */
        *pwmcmds.o(.text.command_config_pwm_out)
        *pwmcmds.o(.text.pwm_event)
        *pwmcmds.o(.text.pwm_end_event)
        *pwmcmds.o(.text.command_queue_pwm_out)
        *pwmcmds.o(.text.pwm_shutdown)
        *pwmcmds.o(.text.command_set_pwm_out)
        /* src/mcu/sched.c */
        *sched.o(.text.deleted_event)
        *sched.o(.text.periodic_event)
        *sched.o(.text.sched_del_timer)
        *sched.o(.text.sched_timer_dispatch)
        *sched.o(.text.sched_timer_reset)
        *sched.o(.text.sched_wake_tasks)
        *sched.o(.text.sched_tasks_busy)
        *sched.o(.text.sched_wake_task)
        *sched.o(.text.sched_check_wake)
        *sched.o(.text.sched_is_shutdown)
        *sched.o(.text.sched_report_shutdown)
        *sched.o(.text.sched_shutdown)
        *sched.o(.text.sentinel_event)
        *sched.o(.text.sched_clear_shutdown)
        *sched.o(.text.sched_try_shutdown)
        *sched.o(.text.sched_add_timer)
        *sched.o(.text.sched_main)
        /* src/mcu/sensor_adxl345.c */
        *sensor_adxl345.o(.text.command_config_adxl345)
        *sensor_adxl345.o(.text.adxl345_event)
        *sensor_adxl345.o(.text.adxl345_query)
        *sensor_adxl345.o(.text.command_query_adxl345)
        *sensor_adxl345.o(.text.command_query_adxl345_status)
        *sensor_adxl345.o(.text.adxl345_task)
        /* src/mcu/sensor_angle.c */
        *sensor_angle.o(.text.command_config_spi_angle)
        *sensor_angle.o(.text.spi_angle_event)
        *sensor_angle.o(.text.command_query_spi_angle)
        *sensor_angle.o(.text.command_spi_angle_transfer)
        /* src/mcu/sensor_mpu9250.c */
        *sensor_mpu9250.o(.text.command_config_mpu9250)
        *sensor_mpu9250.o(.text.mpu9250_event)
        *sensor_mpu9250.o(.text.mpu9250_query)
        *sensor_mpu9250.o(.text.command_query_mpu9250)
        *sensor_mpu9250.o(.text.command_query_mpu9250_status)
        /* src/mcu/spi_software.c */
        *spi_software.o(.text.command_spi_set_sw_bus)
        *spi_software.o(.text.spi_software_prepare)
        *spi_software.o(.text.spi_software_transfer)
        /* src/mcu/spicmds.c */
        *spicmds.o(.text.command_config_spi)
        *spicmds.o(.text.command_config_spi_shutdown)
        *spicmds.o(.text.command_config_spi_without_cs)
        *spicmds.o(.text.spidev_oid_lookup)
        *spicmds.o(.text.command_spi_set_bus)
        *spicmds.o(.text.spidev_set_software_bus)
        *spicmds.o(.text.spidev_have_cs_pin)
        *spicmds.o(.text.spidev_get_cs_pin)
        *spicmds.o(.text.spidev_transfer)
        *spicmds.o(.text.command_spi_transfer)
        *spicmds.o(.text.command_spi_send)
        *spicmds.o(.text.spidev_shutdown)
        /* src/mcu/stepper.c */
        *stepper.o(.text.stepper_load_next)
        *stepper.o(.text.stepper_event_full)
        *stepper.o(.text.command_config_stepper)
        *stepper.o(.text.stepper_stop)
        *stepper.o(.text.stepper_event_edge)
        *stepper.o(.text.command_queue_step)
        *stepper.o(.text.command_set_next_step_dir)
        *stepper.o(.text.command_reset_step_clock)
        *stepper.o(.text.command_stepper_get_position)
        *stepper.o(.text.command_stepper_stop_on_trigger)
        *stepper.o(.text.stepper_shutdown)
        /* src/mcu/thermocouple.c */
        *thermocouple.o(.text.thermocouple_event)
        *thermocouple.o(.text.command_config_thermocouple)
        *thermocouple.o(.text.command_query_thermocouple)
        *thermocouple.o(.text.thermocouple_task)
        /* src/mcu/tmcuart.c */
        *tmcuart.o(.text.command_config_tmcuart)
        *tmcuart.o(.text.tmcuart_send_event)
        *tmcuart.o(.text.tmcuart_send_sync_event)
        *tmcuart.o(.text.tmcuart_send_end_event)
        *tmcuart.o(.text.tmcuart_read_event)
        *tmcuart.o(.text.tmcuart_read_sync_event)
        *tmcuart.o(.text.command_tmcuart_send)
        *tmcuart.o(.text.tmcuart_task)
        *tmcuart.o(.text.tmcuart_shutdown)
        /* src/mcu/trsync.c */
        *trsync.o(.text.trsync_report_event)
        *trsync.o(.text.command_config_trsync)
        *trsync.o(.text.trsync_do_trigger)
        *trsync.o(.text.trsync_expire_event)
        *trsync.o(.text.trsync_oid_lookup)
        *trsync.o(.text.trsync_add_signal)
        *trsync.o(.text.command_trsync_start)
        *trsync.o(.text.command_trsync_set_timeout)
        *trsync.o(.text.command_trsync_trigger)
        *trsync.o(.text.trsync_task)
        /* src/mcu/ff_lookup.c */
        *ff_lookup.o(.text.trsync_shutdown)
        *ff_lookup.o(.text.ctr_run_initfuncs)
        *ff_lookup.o(.text.ctr_run_shutdownfuncs)
        *ff_lookup.o(.text.ctr_run_taskfuncs)
        *ff_lookup.o(.text.lookup_static_string_id)
        *ff_lookup.o(.text.lookup_encoder)
        /* src/mcu/ff_uart_dma.c */
        *ff_uart_dma.o(.text.uart5_dma_init)
        *ff_uart_dma.o(.text.uart5_init)
        *ff_uart_dma.o(.text.UART5_IRQHandler)
        *ff_uart_dma.o(.text.DMA1_Channel1_IRQHandler)
        *ff_uart_dma.o(.text.DMA1_Channel8_IRQHandler)
        *ff_uart_dma.o(.text.uart5_dma_send_10)
        *ff_uart_dma.o(.text.uart4_dma_init)
        *ff_uart_dma.o(.text.uart4_init)
        *ff_uart_dma.o(.text.UART4_IRQHandler)
        *ff_uart_dma.o(.text.DMA2_Channel5_IRQHandler)
        *ff_uart_dma.o(.text.DMA2_Channel3_IRQHandler)
        *ff_uart_dma.o(.text.uart4_dma_send_10)
        *ff_uart_dma.o(.text.ff_uart_noop)
        /* src/mcu/ff_system.c */
        *ff_system.o(.text.SystemInit)
        /* src/mcu/ff_loadcell_tvoc.c */
        *ff_loadcell_tvoc.o(.text.ff_exti15_init)
        *ff_loadcell_tvoc.o(.text.EXTI15_10_IRQHandler)
        *ff_loadcell_tvoc.o(.text.ff_tim4_init)
        *ff_loadcell_tvoc.o(.text.ff_tim4_tick_counters)
        *ff_loadcell_tvoc.o(.text.TIM4_IRQHandler)
        /* src/mcu/n32g45x_it.c */
        *n32g45x_it.o(.text.NMI_Handler)
        *n32g45x_it.o(.text.HardFault_Handler)
        *n32g45x_it.o(.text.MemManage_Handler)
        *n32g45x_it.o(.text.BusFault_Handler)
        *n32g45x_it.o(.text.UsageFault_Handler)
        *n32g45x_it.o(.text.SVC_Handler)
        *n32g45x_it.o(.text.DebugMon_Handler)
        /* src/mcu/ff_loadcell_tvoc.c */
        *ff_loadcell_tvoc.o(.text.ff_swtimer_start)
        *ff_loadcell_tvoc.o(.text.ff_swtimer_check)
        *ff_loadcell_tvoc.o(.text.ff_swtimer_init)
        *ff_loadcell_tvoc.o(.text.ff_swtimer_poll)
        /* src/mcu/ff_gpio_adc.c */
        *ff_gpio_adc.o(.text.gpio_adc_setup)
        *ff_gpio_adc.o(.text.gpio_adc_sample)
        *ff_gpio_adc.o(.text.gpio_adc_read)
        *ff_gpio_adc.o(.text.gpio_adc_cancel_sample)
        *ff_gpio_adc.o(.text.enable_pclock_rcc)
        *ff_gpio_adc.o(.text.is_enabled_pclock)
        *ff_gpio_adc.o(.text.gpio_out_reset)
        *ff_gpio_adc.o(.text.gpio_out_setup)
        *ff_gpio_adc.o(.text.gpio_out_toggle_noirq)
        *ff_gpio_adc.o(.text.gpio_out_toggle)
        *ff_gpio_adc.o(.text.ff_flash_write_boot_flag)
        /* src/mcu/ff_gpio_write.c */
        *ff_gpio_write.o(.text.gpio_out_write)
        /* src/mcu/ff_gpio_adc.c */
        *ff_gpio_adc.o(.text.gpio_in_reset)
        *ff_gpio_adc.o(.text.gpio_in_setup)
        *ff_gpio_adc.o(.text.gpio_in_read)
        /* src/mcu/ff_spi_i2c_pwm.c */
        *ff_spi_i2c_pwm.o(.text.gpio_pwm_setup)
        *ff_spi_i2c_pwm.o(.text.gpio_pwm_write)
        *ff_spi_i2c_pwm.o(.text.i2c_wait)
        *ff_spi_i2c_pwm.o(.text.i2c_start)
        *ff_spi_i2c_pwm.o(.text.i2c_setup)
        *ff_spi_i2c_pwm.o(.text.i2c_write)
        *ff_spi_i2c_pwm.o(.text.i2c_read)
        *ff_spi_i2c_pwm.o(.text.spi_setup)
        *ff_spi_i2c_pwm.o(.text.spi_prepare)
        *ff_spi_i2c_pwm.o(.text.spi_transfer)
        /* src/mcu/ff_system.c */
        *ff_system.o(.text.get_rcc_info)
        *ff_system.o(.text.get_pclock_frequency)
        *ff_system.o(.text.enable_pclock)
        *ff_system.o(.text.gpio_peripheral)
        /* src/mcu/armcm_boot.c */
        *armcm_boot.o(.text.startup.main)
        /* src/mcu/ff_main.c */
        *ff_main.o(.text.USART1_IRQHandler)
        *ff_main.o(.text.serial_enable_tx_irq)
        *ff_main.o(.text.serial_init)
        /* src/mcu/ff_uart_dma.c */
        *ff_uart_dma.o(.text.serial_rx_byte)
        *ff_uart_dma.o(.text.serial_get_tx_byte)
        /* src/mcu/ff_main.c */
        *ff_main.o(.text.console_task)
        /* src/mcu/ff_uart_dma.c */
        *ff_uart_dma.o(.text.console_sendf)
        /* src/mcu/ff_system.c */
        *ff_system.o(.text.dynalloc_start)
        /* src/mcu/armcm_timer.c */
        *armcm_timer.o(.text.dynalloc_end)
        /* src/mcu/armcm_boot.c */
        *armcm_boot.o(.text.irq_disable)
        *armcm_boot.o(.text.irq_enable)
        *armcm_boot.o(.text.irq_save)
        *armcm_boot.o(.text.irq_restore)
        *armcm_boot.o(.text.irq_poll)
        /* src/mcu/armcm_timer.c */
        *armcm_timer.o(.text.irq_wait)
        /* src/mcu/armcm_boot.c */
        *armcm_boot.o(.text.clear_active_irq)
        *armcm_boot.o(.text.armcm_reset)
        /* src/mcu/armcm_timer.c */
        *armcm_timer.o(.text.timer_from_us)
        *armcm_timer.o(.text.timer_is_before)
        *armcm_timer.o(.text.timer_read_time)
        *armcm_timer.o(.text.timer_kick)
        *armcm_timer.o(.text.timer_init_noop)
        /* src/mcu/ff_system.c */
        *ff_system.o(.text.timer_init)
        /* src/mcu/armcm_timer.c */
        . = ALIGN(16);
        *armcm_timer.o(.text.SysTick_Handler)
        *armcm_timer.o(.text.timer_reset)
        *armcm_timer.o(.text.crc16_ccitt)
        /* src/mcu/armcm_boot.c */
        *armcm_boot.o(.text.Reset_Handler)
        *startup_n32g45x.o(.text.Default_Handler)
        /* src/mcu/n32g45x_gpio.c */
        *n32g45x_gpio.o(.text.GPIO_InitPeripheral)
        *n32g45x_gpio.o(.text.GPIO_ConfigPinRemap)
        *n32g45x_gpio.o(.text.GPIO_ConfigEXTILine)
        /* src/mcu/n32g45x_usart.c */
        *n32g45x_usart.o(.text.USART_Init)
        *n32g45x_usart.o(.text.USART_Enable)
        *n32g45x_usart.o(.text.USART_ConfigInt)
        *n32g45x_usart.o(.text.USART_EnableDMA)
        *n32g45x_usart.o(.text.USART_ClrFlag)
        *n32g45x_usart.o(.text.USART_GetIntStatus)
        /* src/mcu/n32g45x_rcc.c */
        *n32g45x_rcc.o(.text.RCC_ConfigAdcPllClk)
        *n32g45x_rcc.o(.text.RCC_ConfigAdcHclk)
        *n32g45x_rcc.o(.text.RCC_GetClocksFreqValue)
        *n32g45x_rcc.o(.text.RCC_EnableAHBPeriphClk)
        *n32g45x_rcc.o(.text.RCC_EnableAPB2PeriphClk)
        *n32g45x_rcc.o(.text.RCC_EnableAPB1PeriphClk)
        /* src/mcu/n32g45x_misc_exti.c */
        *n32g45x_misc_exti.o(.text.NVIC_Init)
        *n32g45x_misc_exti.o(.text.SysTick_CLKSourceConfig)
        /* src/mcu/n32g45x_adc.c */
        *n32g45x_adc.o(.text.ADC_Enable)
        *n32g45x_adc.o(.text.ADC_StartCalibration)
        *n32g45x_adc.o(.text.ADC_GetCalibrationStatus)
        *n32g45x_adc.o(.text.ADC_EnableSoftwareStartConv)
        *n32g45x_adc.o(.text.ADC_ConfigRegularChannel)
        *n32g45x_adc.o(.text.ADC_GetFlagStatusNew)
        *n32g45x_adc.o(.text.ADC_ConfigClk)
        /* src/mcu/n32g45x_misc_exti.c */
        *n32g45x_misc_exti.o(.text.EXTI_InitPeripheral)
        *n32g45x_misc_exti.o(.text.EXTI_GetITStatus)
        *n32g45x_misc_exti.o(.text.EXTI_ClrITPendBit)
        /* src/mcu/n32g45x_tim.c */
        *n32g45x_tim.o(.text.TIM_InitTimeBase)
        *n32g45x_tim.o(.text.TIM_Enable)
        *n32g45x_tim.o(.text.TIM_ConfigInt)
        *n32g45x_tim.o(.text.TIM_GetIntStatus)
        *n32g45x_tim.o(.text.TIM_ClrIntPendingBit)
        /* src/mcu/n32g45x_flash_pwr.c */
        *n32g45x_flash_pwr.o(.text.PWR_BackupAccessEnable)
        *n32g45x_flash_pwr.o(.text.FLASH_Unlock)
        *n32g45x_flash_pwr.o(.text.FLASH_Lock)
        *n32g45x_flash_pwr.o(.text.FLASH_GetSTS)
        *n32g45x_flash_pwr.o(.text.FLASH_EraseOnePage)
        *n32g45x_flash_pwr.o(.text.FLASH_ProgramWord)
        /* src/mcu/n32g45x_dma_bkp.c */
        *n32g45x_dma_bkp.o(.text.BKP_WriteBkpData)
        *n32g45x_dma_bkp.o(.text.DMA_DeInit)
        *n32g45x_dma_bkp.o(.text.DMA_Init)
        *n32g45x_dma_bkp.o(.text.DMA_EnableChannel)
        *n32g45x_dma_bkp.o(.text.DMA_ConfigInt)
        *n32g45x_dma_bkp.o(.text.DMA_SetCurrDataCounter)
        *n32g45x_dma_bkp.o(.text.DMA_GetCurrDataCounter)
        *n32g45x_dma_bkp.o(.text.DMA_GetFlagStatus)
        *n32g45x_dma_bkp.o(.text.DMA_ClearFlag)
        /* src/mcu/newlib_crt.c */
        *newlib_crt.o(.text.__libc_init_array)
        *newlib_crt.o(.text.memcpy)
        *newlib_crt.o(.text.memmove)
        *newlib_crt.o(.text.memset)
        /* src/mcu/armcm_boot.c */
        *(.eh_frame)
        *armcm_boot.o(.text._init)
        *armcm_boot.o(.text._fini)
        *(.text .text.*)
        *(.glue_7)
        *(.glue_7t)
        KEEP(*(.init))
        KEEP(*(.fini))
        . = ALIGN(4);
        _etext = .;
    } > FLASH

    /* 3. Read-Only Data (.rodata) */
    .rodata :
    {
        . = ALIGN(4);
        /* Region A: Klipper TU .rodata and merged strings */
        *sensor_adxl345.o(.rodata)
        *adccmds.o(.rodata .rodata.*)
        *basecmd.o(.rodata .rodata.*)
        *buttons.o(.rodata .rodata.*)
        *command.o(.rodata .rodata.*)
        *compile_time_request.o(.rodata.encode_ack)
        *debugcmds.o(.rodata .rodata.*)
        *endstop.o(.rodata .rodata.*)
        *gpiocmds.o(.rodata .rodata.*)
        *i2ccmds.o(.rodata .rodata.*)
        *lcd_hd44780.o(.rodata .rodata.*)
        *lcd_st7920.o(.rodata .rodata.*)
        *neopixel.o(.rodata .rodata.*)
        *pulse_counter.o(.rodata .rodata.*)
        *pwmcmds.o(.rodata .rodata.*)
        *sched.o(.rodata .rodata.*)
        *sensor_adxl345.o(.rodata.*)
        *sensor_angle.o(.rodata .rodata.*)
        *sensor_mpu9250.o(.rodata .rodata.*)
        *spi_software.o(.rodata .rodata.*)
        *spicmds.o(.rodata .rodata.*)
        *stepper.o(.rodata .rodata.*)
        *thermocouple.o(.rodata .rodata.*)
        *tmcuart.o(.rodata .rodata.*)
        *trsync.o(.rodata .rodata.*)
        *ff_lookup.o(.rodata .rodata.*)
        *ff_gpio_adc.o(.rodata.gpio_in_setup.str1.4)
        *ff_gpio_adc.o(.rodata.gpio_out_setup.str1.4)
        *armcm_timer.o(.rodata.SysTick_Handler.str1.4)
        *ff_gpio_adc.o(.rodata.gpio_adc_setup.str1.4)
        *ff_spi_i2c_pwm.o(.rodata.i2c_start.str1.4)
        *ff_spi_i2c_pwm.o(.rodata.i2c_wait.str1.4)
        *ff_spi_i2c_pwm.o(.rodata.i2c_setup.str1.4)
        *ff_spi_i2c_pwm.o(.rodata.spi_setup.str1.4)
        *ff_spi_i2c_pwm.o(.rodata.gpio_pwm_setup.str1.4)
        /* Region B: compile_time_request tables */
        . = ALIGN(4);
        *compile_time_request.o(.rodata.ctr_encoders)
        . = ALIGN(4);
        KEEP(*(.rodata.command_identify_data))
        . = ALIGN(4);
        KEEP(*(.rodata.command_identify_size))
        . = ALIGN(4);
        KEEP(*(.rodata.command_index))
        . = ALIGN(4);
        KEEP(*(.rodata.command_index_size))
        . = ALIGN(4);
        *compile_time_request.o(.rodata.ctr_pt)
        . = ALIGN(4);
        *compile_time_request.o(.rodata.initial_pins)
        KEEP(*(.rodata.initial_pins_size))
        /* Region C: board hardware tables */
        . = ALIGN(4);
        *ff_gpio_adc.o(.rodata.adc_pins)
        . = ALIGN(4);
        *ff_gpio_adc.o(.rodata.digital_regs)
        . = ALIGN(4);
        *ff_spi_i2c_pwm.o(.rodata.pwm_regs)
        . = ALIGN(4);
        *compile_time_request.o(.rodata.i2c_bus)
        . = ALIGN(4);
        *compile_time_request.o(.rodata.spi_bus)
        . = ALIGN(4);
        *n32g45x_rcc.o(.rodata.s_AdcHclkPresTable)
        *n32g45x_rcc.o(.rodata.s_AdcPllClkPresTable)
        *n32g45x_rcc.o(.rodata.s_ApbAhbPresTable)
        *(.rodata)
        *(.rodata.*)
        . = ALIGN(4);
    } > FLASH

    .ARM.extab : { *(.ARM.extab* .gnu.linkonce.armextab.*) } > FLASH
    .ARM :
    {
        __exidx_start = .;
        *(.ARM.exidx*)
        __exidx_end = .;
    } > FLASH

    /* 4. C Runtime Init/Preinit/Fini Arrays */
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

    /* 5. Initialized Data (.data: LMA in FLASH, VMA in SRAM @ 0x20000000) */
    _sidata = LOADADDR(.data);

    .data :
    {
        . = ALIGN(4);
        _sdata = .;
        *(.data.next_sequence)
        *(.data.SchedStatus)
        *(.data.deleted_timer)
        *(.data.periodic_timer)
        *(.data.sentinel_timer)
        *(.data.uart4_tx_buf)
        *(.data.uart5_tx_buf)
        *(.data.SystemCoreClock)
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
        *crtbegin.o(.bss .bss.*)
        *(.bss.ff_adc_last_value)
        *(.bss.analog_wake)
        *(.bss.dynalloc_pos)
        *(.bss.config_crc)
        *(.bss.stats_count)
        *(.bss.move_count)
        *(.bss.move_free_list)
        *(.bss.move_item_size)
        *(.bss.move_list)
        *(.bss.oid_count)
        *(.bss.oids)
        *(.bss.uptime_clock)
        *(.bss.uptime_high)
        *(.bss.stats_sum)
        *(.bss.stats_sumsq)
        *(.bss.buttons_wake)
        *(.bss.in_sendf)
        *(.bss.sync_state)
        *(.bss.counter_wake)
        *(.bss.shutdown_jmp_buf)
        *(.bss.last_stats_time)
        *(.bss.adxl345_wake)
        *(.bss.spi_angle_wake)
        *(.bss.mpu9250_wake)
        *(.bss.thermocouple_fault_state)
        *(.bss.thermocouple_wake)
        *(.bss.tmcuart_wake)
        *(.bss.ff_shutdown_code)
        *(.bss.trsync_wake)
        *(.bss.ff_loadcell_h1_ack)
        *(.bss.uart4_rx_buf)
        *(.bss.ff_tvoc_value)
        *(.bss.ff_loadcell_val1)
        *(.bss.uart5_rx_buf)
        *(.bss.ff_uart5_pending_h7)
        *(.bss.ff_loadcell_vals)
        . = ALIGN(4);
        . = . + 4;
        *(.bss.ff_button0_state)
        *(.bss.ff_button1_state)
        *(.bss.ff_swtimer_tick)
        *(.bss.ff_tim4_sec_counter)
        *(.bss.ff_tim4_subsec_ticks)
        *(.bss.ff_exti15_counter)
        *(.bss.ff_exti15_flag)
        *(.bss.ff_uart4_timer)
        *(.bss.afio_mapr)
        *(.bss.receive_buf)
        *(.bss.receive_pos)
        *(.bss.transmit_buf)
        *(.bss.transmit_max)
        *(.bss.transmit_pos)
        *(.bss.timer_repeat_until)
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
