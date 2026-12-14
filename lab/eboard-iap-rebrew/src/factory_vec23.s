; Factory SWD dump (ad5mpro_eboard_bootloader.bin) vector slot 23 (EXTI1_IRQHandler @ 0x0800005c)
; contains 0x085C01C7 (byte 0x5e = 0x5c instead of 0x00, unused IRQ slot in the bootloader).
; Overriding the [WEAK] EXTI1_IRQHandler from startup_n32g45x.s yields a 9,356/9,356 B
; (100.00% SHA-256) 1:1 match against the captured factory binary.
; Pass --clean-vectors to build-eboard-iap.py to omit this override and use Default_Handler.

                EXPORT  EXTI1_IRQHandler
EXTI1_IRQHandler EQU    0x085C01C7
                END
