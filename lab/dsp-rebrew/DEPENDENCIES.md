# Stock FreeRTOS DSP0 dependency and component inventory (T113 / R528)

Provenance for stock `sun8iw20` HiFi4 DSP firmware (`dsp0.elf` `261,240 B`, 31 sections, 12 phdrs, SHA-256 `61ed4f199ca3b15f96c245a709282e1a4798b14d0f23a5e2930577487ebd20d1`; `dsp0.part` `1,048,576 B` incl. 392-B tail, SHA-256 `3ce7c4ff5b9953986c63193acde1ca8783fe6a0a1ef12df9f8983cbdc018efb1`). Both reproduce byte-identically from pinned source + [`stock-dsp.patch`](stock-dsp.patch) + [`cohort-candidate.config`](cohort-candidate.config) using Cadence XCC 14.04 (`RI-2020.4`, `aw_axi_cfg0`).

## Component provenance

| Component | Identity | Flags / Config | Source |
|---|---|---|---|
| FreeRTOS Kernel C Core | `V10.2.0`-compatible (`FreeRTOS_xtensa_v1.7`, 7 modules: `tasks`, `queue`, `list`, `timers`, `heap_4`, `event_groups`, `stream_buffer`) | `-O3 -g3`, `CONFIG_KERNEL_FREERTOS=y`, `CONFIG_MEMMANG_HEAP_4=y` | [`oc-freertos-dsp-xt@91148809`](https://github.com/pdscomp/oc-freertos-dsp-xt/tree/91148809209fa0d5eb4591273fd08233cf9cc48f), [FreeRTOS V10.2.0](https://github.com/FreeRTOS/FreeRTOS-Kernel/tree/233285746e7280e91239d64718ef52b32ee91f68/FreeRTOS/Source) |
| Xtensa Port & CLI | XEA2 `v1.7` (`port.c`, `portasm.S`, `xtensa_vectors.S`), FreeRTOS-Plus-CLI (`mem_rw`) | `CONFIG_PORT_XCC_XTENSA=y`, `CONFIG_PORT_XEA2=y`, `CONFIG_COMPONENTS_FREERTOS_CLI=y` | `freertos/` in `oc-freertos-dsp-xt` |
| Allwinner `rtos-hal` & DSP components | `sun8iw20`/`r528` HAL (CCMU, UART, INTC, DMA, GPIO, MSGBOX, Sound, OSAL) + `oemhead`, JTAG, `memtester`, `bitops/fls`, `algo_common`, `notifier` | `CONFIG_ARCH_SUN8IW20=y`, `CONFIG_PROJECT_R528=y`, `CONFIG_DRIVERS_CHIP=y`, `CONFIG_OEMHEAD=y`, `CONFIG_AW_JTAG_DEBUG=y`, `CONFIG_MEMTESTER=y`, `CONFIG_BITOPS_FLS=y` | `rtos-hal/` & `freertos/components/aw/` + [`stock-dsp.patch`](stock-dsp.patch) |
| `newlib`/`libgloss` & Xtensa HAL (`libhal`/`libgcc`) | XCC `RI-2020.4` `aw_axi_cfg0` (`xt-xcc 14.04`, `xt-ld`, `xt-strip`, `xt-objdump`, LSP `default`) | `-mlongcalls`, `CONFIG_COMPONENTS_XTENSA_LIBGLOSS=y`, `CONFIG_LSP_NORMAL_START=y` | Docker `reforge/xtensa-xcc:14.04-ri2020.4-aw_axi_cfg0` ([release](https://github.com/maci0/reforge-dsp-inputs/releases/tag/xtensa-xcc-14.04-aw_axi_cfg0)) |
| Packer | Upstream `freertos/pack/dsp_pack.c` + 64-KiB/512-B partition writer | Host C tool | [`rebuild-dsp.py`](rebuild-dsp.py) |

## Proof scope

- **Full rebuild ([`rebuild-dsp.py`](rebuild-dsp.py)):** all 31 ELF sections (`261,240 B`) + 1-MiB `dsp0.part` ([`dsp-proof.json`](dsp-proof.json)).
- **Kernel C proof ([`rebuild-kernel.py`](rebuild-kernel.py)):** 58 retained FreeRTOS + `heap_4` funcs (`10,305 B` init + `263,152 B` BSS, external port/hooks/CRT; [`kernel-proof.json`](kernel-proof.json), [`freertos-version-proof.json`](freertos-version-proof.json)).
- **Rebrew (`src/dsp0/`):** standalone `fls` (`0x32020b10`, `FUNCTION`, `EXACT`) and `main` (`0x3200bb60`, [`main-rebrew-proof.json`](main-rebrew-proof.json)).
