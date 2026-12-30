# forge-x boot architecture (mod overlay on stock AD5M)

Boot flow of DrA1ex/ff5m (forge-x) on stock AD5M, reverse-engineered from `/opt/config/mod/.shell/`.

## Layers, storage, and `init.d` order
- **Stock:** Buildroot Linux, `firmwareExe`, `/opt/klipper`, eboard MCU; init `S01syslogd S02klogd S10udev S20urandom S30dbus S40network S50postgresql S50telnet S80dnsmasq`.
- **forge-x mod:** Buildroot chroot at `$MOD=/data/.mod/.forge-x` (`mmcblk0p7` fsck'd & mounted by `mount_data_partition`; `init_chroot` rbind-mounts `proc`/`sys`/`dev`/`run`/`tmp`, starts `chroot "$MOD" /opt/config/mod/.root/start.sh`). Paths (`common.sh`): `SCRIPTS=/opt/config/mod/.shell`, `CMDS=$SCRIPTS/commands`, `MOD_DATA=/opt/config/mod_data`, `VAR_PATH=$MOD_DATA/variables.cfg`, `CFG_SCRIPT=zconf.sh`.
- **Mod init symlinks:** `S00init`, `S55boot`, `S60dropbear`, `S98camera`, `S98zssh`, `S99root` (+ `K99root` on shutdown).

## Boot stages & `SKIP_MOD` failsafe
1. **`S00init`:** `boot/init_boot_flag.sh apply` scans USB & `/opt/config/mod/` for `Adventurer5M*.tgz`, `flashforge_init.sh`, and flags (`SKIP_MOD{,_SOFT}`, `REMOVE_MOD{,_SOFT}`, `klipper_mod_{skip,remove}`). LKG `handle_boot_options` maps `BOOT_FLAG_SKIP`→`/tmp/SKIP_MOD_SOFT` and `BOOT_FLAG_FAILURE`→`/tmp/SKIP_MOD_HARD` (both revert to stock; `S99root` clears `BOOT_FAILURE_F` on clean boot). Otherwise draws `xzcat load.img.xz > /dev/fb0`. Any `/tmp/SKIP_MOD*` makes `S55boot`/`S98camera`/`S98zssh`/`S99root` exit early (`S55boot` resets display to `STOCK`).
2. **`S55boot` (`boot.sh`):** ensures `S00init`; `wifi_init` loads `8821cu.ko` + `modprobe 8821cu`, runs `wifi_connect.sh` (5 retries), starts `wpa_cli -B -a wifi_reconnect.sh`, sets `MOD_CUSTOM_BOOT=1`; `ethernet_init` brings up `eth0` + `udhcpc`; `suppress_slicer_nag` flips `"CheckAppFrist": true → false` in `/opt/config/Adventurer5M*.json`; runs `zdisplay.sh`, writes `/tmp/net_ip`, runs `fstrim` on `/root` & `/data`.
3. **`S99root` & `.root/start.sh`:** on `display=GUPPY`, draws splash, runs `kill -9 $PPID` (kills `firmwareExe`), optional MIDI; `display=STOCK` keeps `firmwareExe`. Initializes `moonraker-sql.db` (`migrate_db.sh`/`restore_ota.sh`), enters chroot, clears `BOOT_FAILURE_F`, sets `NOT_FIRST_LAUNCH_F`. Chroot services: `S45ntpd`, `S65moonraker` (`:7125`, unless `disable_moonraker=1`), `S70httpd` (Mainsail unless `disable_web=1`; patches `release_info.json` `DrA1ex` `v2.13.2`), plus `S35tslib` + `S80guppyscreen` on `GUPPY`. Klipper stays stock `/opt/klipper`.
4. **Config & `z*` CLI:** `variables.cfg` (`display`, `disable_moonraker`, `disable_web`, `use_swap` `OFF/MMC/USB/ZRAM`, `zram_algo`, `sound`, `midi_on`, `camera`, tuning); `.shell/commands/`: `zconf`, `zmoon`, `zfs`, `zdisplay`, `zbackup`, `zcheck`, `zversion`, `zinit`, `zchanges`, `zmem`, `zhttp`, `zshaper`/`ztune_klipper`, `zsend`/`zprint`/`zclear`; `ff_run.sh` expands `%(var)s`/`%var%`.

## Stock rootfs footprint
No bootloader, kernel, or partition writes (`.shell/uninstall.sh` + `cfg_backup.py` restore modified files; verify removal before another mod; modded capture does not establish factory origin of every path):
- **Modified:** `/etc/init.d/S00init` ([factory presence unverified](stock-rootfs-provenance.md)), `/etc/init.d/S60dropbear`, `/etc/hosts` (blackholes `*.sz3dp`/voxelshare/flashforge/netease/polar to `127.0.0.1`), `/etc/motd`, `/opt/config/printer{,.base}.cfg`, `/opt/klipper/klippy/extras/*` (`gcode_shell_command.py`, `.bak` edits), `/root/{.profile,.zshrc}` (`exec zsh -l` on `SSH_TTY`).
- **Added symlinks/files:** `S00fix`, `S55boot`, `S98camera`, `S98zssh`, `S99root`, `S99moon`, `K99root`, `K99moon`, `S50sshd`, `S55date` (+ `S00init`/`S60dropbear`); `/bin/{dropbear,dropbearmulti,dropbearkey,scp}`, `/etc/dropbear`; Entware-style `/opt/{bin,etc,home,lib,libexec,root,sbin,share,tmp,usr,var}`; `/usr/bin/audio`, `audio_midi.sh`, `python3.7/site-packages/{audio.py,mido}`; `/opt/config/{mod,mod_data}/`, `/data/.mod/.forge-x/`, `/root/{printer_data,.oh-my-zsh}`.

## Takeaways for ReForge
`BOOT_FLAG_FAILURE → SKIP_MOD_HARD → stock` informs ReForge's LKG rollback; `/data/.mod/...` chroot coexists without reflashing; `/etc/hosts` blackhole and `disable_moonraker`/`disable_web` define network exposure; Wi-Fi is `8821cu.ko`; nag removal and display switch are config patches.
