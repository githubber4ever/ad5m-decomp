# Kallsyms symbol-set diff: ours-linaro vs stock

Historical 2026-06-04 symbol classification from investigating the +128 B `Image` delta (preserved as recorded; later reconstruction showed `boot_code` is an IR global, not bootlogo, and closed runtime gaps; see [current build audit](../board-notes/stock-bringup-rebuild.md) for the remaining ELF/debug provenance boundary).

## Summary (iter 0 baseline vs iter 4 after PWM + BT-coex fixes)

Baseline (iter 0): ours `72,512` vs stock `72,471` (`+41` net; `68,163` shared, `529` ours-only, `490` stock-only; ~20.1 B/extra symbol).

| Quantity | iter 0 | iter 4 |
|---|---:|---:|
| Image total Δ | +128 B | +128 B |
| `cmp_l_count` / `first_diff_off` | 6,068,525 / `0x15c` | 5,915,891 (−2.5%) / `0xf968c` |
| Net symbol Δ (ours-only / stock-only) | +41 (529 / 490) | +15 (484 / 472) |
| `kallsyms` Δ / non-`kallsyms` Δ | +824 B / −696 B | +236 B / −108 B |

### Baseline category breakdown (iter 0)

| Category | ours-only | stock-only | Category | ours-only | stock-only |
|---|---:|---:|---|---:|---:|
| BT-coex | 30 | 0 | compiler-clone | 9 | 11 |
| DCXO | 3 | 0 | compiler-generated | 415 | 417 |
| Ethernet/MII | 7 | 2 | display | 0 | 1 |
| IR | 11 | 5 | misc-lock-id | 2 | 2 |
| PWM | 0 | 9 | modinfo | 1 | 4 |
| SPI | 1 | 1 | newer-SoC | 6 | 0 |
| bootlogo | 0 | 3 | other | 44 | 35 |

## Substantive stock-only symbols

Older BSP source files that the iLotusK9 submodule has since renamed or removed:

- **Recovered in iter 3 (PWM, 9 symbols + `pwm.31794`/`pwm_config`):** `__initcall_sunxi_pwm_init6`, `pwm.31794`, `pwm_config`, `sunxi_pwm_class`, `sunxi_pwm_dev`, `sunxi_pwm_exit`, `sunxi_pwm_fops`, `sunxi_pwm_init`, `sunxi_pwm_open`, `sunxi_pwm_release`, `sunxi_pwm_unlocked_ioctl`.
- **Remaining after iter 4 (45 substantive of 472 total):**
  - *bootlogo (3):* `boot_code`, `fb_free_bootlogo_buffer`, `need_free_boot_fb`
  - *display (1):* `disp_mgr_dmabuf_list_add`
  - *Ethernet/MII (2):* `dev_attr_mii_reg`, `mii_reg_show`
  - *IR (5):* `sunxi_ir_recv_irq`, `sunxi_ir_recv_probe`, `sunxi_ir_recv_remove`, `sunxi_ir_recv_resume`, `sunxi_ir_recv_suspend`
  - *SPI (1):* `sunxi_spi_slave_set_txdata`
  - *other (33):* `bits_name.52315`, `bus_mode.38869`, `cpara.49621`, `drv_type.38872`, `exit_sunxi_ir_map`, `fmt_name.52314`, `hist_r.50553`, `init_flag.{28018,28028,28041,28047,28057}`, `init_sunxi_ir_map`, `ir_clk_exit`, `ir_rx_data`, `ir_rx_dev_name.39133`, `ir_select_gpio_state`, `is_receiving`, `lay_cfg.49705`, `ovl_cpara.49710`, `ovl_para.49709`, `p.50554`, `para.49620`, `pluse_pre`, `pre_touch.37364`, `protocol`, `pwr_mode.38870`, `rawir`, `reg.{28007,28014,28029}`, `sunxi_set_voltage_time`, `timing.38871`.

## Substantive ours-only symbols

Later additions to the upstream BSP inherited via the iLotusK9 snapshot:

- **Removed in iter 4 (BT-coex + clones, 42 symbols):** `btrtl_coex`, `count_{a2dp,hogp,pan}_packet_timeout`, `delete_profile_from_hash`, `ev_filter_out`, `find_profile_by_handle_{dcid.constprop.7,scid.constprop.8}`, `l2_dir_str`, `list_allocate_add.part.0`, `polling_bt_info`, `print_sbc_header`, `rtk_btcoex_{close,exit,init,open,parse_cmd,parse_event,parse_l2cap_data_rx,parse_l2cap_data_tx,probe}`, `rtk_handle_{auth_request,io_capa_req,link_key_notify,pin_code_req}`, `rtk_notify_{afhmap_to_wifi,btcoex_to_wifi,btoperation_to_wifi.constprop.5,extension_version_to_wifi,info_to_wifi,profileinfo_to_fw}`, `rtk_vendor_cmd_to_fw`, `rtl_{ev_work,l2_data_process,l2_work,process_l2_sig}`, `udpsocket_{recv,recv_data,send}`, `update_{hid_active_state,profile_connection,profile_state}`.
- **Remaining after iter 4 (60 substantive of 484 total):**
  - *newer-SoC (6):* `__kstrtab_sunxi_smc_get_tcoffer_ver`, `__ksymtab_sunxi_smc_get_tcoffer_ver`, `sun20iw1p1_ths`, `sun55i_wdt_reg`, `sunxi_rtc_v201_data`, `sunxi_smc_get_tcoffer_ver`
  - *DCXO (3):* `dcxo_ictrl_attr`, `dcxo_ictrl_show`, `dcxo_ictrl_store`
  - *Ethernet/MII (7):* `dev_attr_mii_{read,write}`, `geth_phy_init`, `mii_{read,write}_{show,store}`
  - *IR (11):* `exit_sunxi_irrx_map`, `init_sunxi_irrx_map`, `sunxi_ir_protocol_open`, `sunxi_irrx_{hw_exit,hw_init,irq,probe,remove,resume,select_pinctrl_state,suspend}`
  - *SPI (1):* `sunxi_spi_xfer_setup`
  - *other (32):* `bits_name.52322`, `bld_fc_set`, `bus_mode.38884`, `cpara.49628`, `drv_type.38887`, `fmt_name.52321`, `gtp_normal_wakeup`, `hist_r.50560`, `init_flag.{28022,28032,28045,28051,28061}`, `ir_rx_dev_name.39115`, `lay_cfg.49712`, `ovl_cpara.49717`, `ovl_para.49716`, `p.50561`, `para.49627`, `pin_config_set`, `pre_touch.37374`, `pwr_mode.38885`, `reg.{28011,28018,28033}`, `sunxi_cmd11_timerout_handle`, `sunxi_parse_{read,write}_str`, `timing.38886`, `uart_lb.41579`, `usb_new_phyx_tp_read`, `xfer_setup.40498`.
