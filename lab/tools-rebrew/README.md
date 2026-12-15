# Stock First-Party Userspace ELF Tools (`lab/tools-rebrew/`)

Clean-room C/C++ decompilations of FlashForge's 4 standalone unstripped first-party ELF utilities from the stock 5.2.0 OTA, built with **Linaro GCC 4.9.4 (`4.9-2017.01`, `arm-linux-gnueabi`, ARMv7 soft-float Thumb-2)**.

| Tool | Language & Flags | TUs | Functions Matched | `.text` | `.rodata` | `.data` | Build & Verify |
|---|---|---:|---|---|---|---|---|
| [`play/`](play/) | C++ (`-O0 -pthread`) | 2 (`buzzer.cpp`, `main.cpp`) | **106 / 106 (100%)** | **7,592 / 7,592 B (0 diffs)** | **1,388 / 1,388 B (0 diffs)** | **44 / 44 B (0 diffs)** | `python3 lab/tools-rebrew/play/build.py` |
| [`serial-test/`](serial-test/) | C++ (`-O0`) | 3 (`Serial.cpp`, `Print.cpp`, `Main.cpp`) | **24 / 24 (100%)** | **5,216 / 5,216 B (0 diffs)** | **740 / 740 B (0 diffs)** | **108 / 108 B (0 diffs)** | `python3 lab/tools-rebrew/serial-test/build.py` |
| [`nationscommand/`](nationscommand/) | C++ (`-O2 -Wl,-O1`) | 6 (`main`, `Serial`, `ParseInputParam`, `ISPCommand`, `Gpio`, `N32Isp`) | **78 / 78 (100%)** | **15,432 / 15,432 B (0 diffs)** | **2,856 / 2,856 B (0 diffs)** | **8 / 8 B (0 diffs)** | `python3 lab/tools-rebrew/nationscommand/build.py` |
| [`iapcommand/`](iapcommand/) | C (`-O3 -std=gnu99`) | 6 (`main`, `hexfile`, `memmap`, `serial`, `stm32`, `gpio`) | **25 / 26 EXACT (96.2%)** *(26/26 exact VA & size)* | `3,439 / 3,584 B` *(only `stm32Write` regalloc diff)* | **972 / 972 B (0 diffs)** | **8 / 8 B (0 diffs)** | `python3 lab/tools-rebrew/iapcommand/build.py` |

**Combined:** **233 / 234 functions (99.57%)** byte-identical; 3 of 4 binaries **100.00% 0-diff** across `.text`, `.rodata`, `.data`, and `.bss`.

Run all four build & verification checks at once:

```bash
make test-tools-rebrew
```
