# Gauntlet Review & Autonomous Matching Prompts

Specialized [`gauntlet`](https://github.com/maci0/gauntlet) prompts tailored to **`maci0/ad5m-decomp`**, designed to autonomously drive **`lab/firmwareexe-rebrew/`** (`firmwareExe`, 9.95 MB ARM32 Thumb-2 Qt 4.8.6 / C++11 binary) from 52.36% to **100%** while protecting all verified L0–L4 deliverables (`boot0`, U-Boot, OP-TEE, Linux 5.4.61, HiFi4 `dsp0`, Buildroot rootfs, and 100%-matched N32G455 MCUs).

Adapted from the prompt architecture in [`maci0/guild-rebrew`](https://github.com/maci0/guild-rebrew/tree/main/docs/gauntlet-prompts) and [`maci0/holidaydecomp`](https://github.com/maci0/holidaydecomp/tree/main/docs/gauntlet-prompts).

## Prompt Inventory

| Prompt | Ownership | Primary Goal |
|---|---|---|
| [`firmwareexe-firstparty-matching.md`](firmwareexe-firstparty-matching.md) | Unmatched first-party FlashForge `FUNCTION`s (`src/firmwareexe/`) | Decompile & match new C++/Qt 4.8.6 classes and methods to `RELOC`/`EXACT` |
| [`firmwareexe-near-miss-and-exact.md`](firmwareexe-near-miss-and-exact.md) | Existing `STUB`, `NEAR_MATCHING`, `SIZE_MISMATCH` functions | Close Thumb-2 register/codegen diffs and promote to `RELOC`/`EXACT` |
| [`firmwareexe-library-attribution.md`](firmwareexe-library-attribution.md) | Static/weak third-party `LIBRARY` functions (`third_party/` + Qt 4.8.6) | Attribute & match Qt/OSS/Paho/zlib/qrencode/rtmpdump/STL via `rebrew match-lib` |
| [`firmwareexe-qt-and-types.md`](firmwareexe-qt-and-types.md) | C++ class layouts, headers, vtables, `QObject` moc patterns | Replace ad-hoc dummy structs with shared, offset-verified class headers |
| [`firmwareexe-tu-consolidation.md`](firmwareexe-tu-consolidation.md) | Translation unit boundaries (`ff_batch*_*.cpp` -> class TUs) | Consolidate fragmented batch TUs into clean class-owned `.cpp` files |
| [`firmwareexe-data-and-globals.md`](firmwareexe-data-and-globals.md) | `.rodata` tables, `qt_meta_data_*`, global singletons | Verify global/vtable/string-table ownership and symbol addresses |
| [`hygiene-and-gate-review.md`](hygiene-and-gate-review.md) | Repo-wide hygiene, format=3 rules, tests, & acceptance gates | Enforce zero regressions across `firmwareExe`, MCUs, diagrams, and release tests |

## Prerequisites (Primary Checkout)

Before starting a `gauntlet` loop, run once in your primary checkout:

```bash
make setup                  # init all 9 shallow third_party/ submodules + stage Qt 4.8.6 headers
make setup-toolchains-labs  # fetch Linaro 4.9.4, arm-none-eabi 10.3.1, Linaro 5.3.1
./lab/firmwareexe-rebrew/extract-firmwareexe.py /path/to/Adventurer5MPro-5.2.0.tgz
```

In `gauntlet --jobs N` lane worktrees, `build/` is gitignored and absent until linked. Every prompt runs:

```bash
python3 tools/link-worktree-build.py
```

to symlink `build/` (reference `firmwareExe`, toolchains, and staged Qt 4.8.6 headers) from the primary checkout.

## Example `gauntlet` Commands

```bash
# Continuous autonomous push on firmwareExe (matching + library attribution + hygiene)
gauntlet --prompts-dir docs/gauntlet-prompts --tui

# Parallel 3-lane push focused on driving firmwareExe coverage up
gauntlet --prompts-dir docs/gauntlet-prompts --jobs 3 --tui \
  --only firmwareexe-firstparty-matching,firmwareexe-library-attribution,firmwareexe-near-miss-and-exact,hygiene-and-gate-review

# Single focused pass on first-party FlashForge Qt/C++ matching
gauntlet --prompts-dir docs/gauntlet-prompts --only firmwareexe-firstparty-matching --once

# Stacked PR mode (leaves main branch untouched)
gauntlet --prompts-dir docs/gauntlet-prompts --stacked-prs
```

## Non-Negotiable Invariants

- **Clean-room C/C++ only:** Never emit inline raw opcodes, `.word` blobs, or `__attribute__((naked))` stubs to fake a match. Standard Qt 4.8.6 headers in `build/upstream-libs/qt-4.8.6/include` provide the exact ARMv7 `QBasicAtomicInt` / `QMutexLocker` sequences without inline asm.
- **Rebrew format=3 annotations only:** Source files in `lab/firmwareexe-rebrew/src/firmwareexe/` may only carry `// ADDRESS:` (and `// SYMBOL:` when needed). Never write `// STATUS:`, `// SIZE:`, `// CFLAGS:`, `// ORIGIN:`, `// FUNCTION:`, `// STUB:`, or `// LIBRARY:` comments.
- **Never hand-edit `rebrew-functions.toml`:** All status promotions and metadata updates come from `rebrew test`, `rebrew match-lib --apply`, or `rebrew metadata` commands.
- **Never commit proprietary binaries or `build/`:** `firmwareExe`, `Mainboard-20230831.bin`, `Eboard-20231012.hex`, toolchains, and `build/` stay untracked.
- **No regressions:** Always run `REBREW_TOOLCHAIN_OVERLAY_DIR="$PWD/toolchains" rebrew test --all --no-promote` (or per-file `rebrew test <file>`) inside `lab/firmwareexe-rebrew/` before finishing.
