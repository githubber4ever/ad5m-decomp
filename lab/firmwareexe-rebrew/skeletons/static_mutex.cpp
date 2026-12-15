/* Auto-scaffolded TU skeleton from STT_FILE 'static_mutex.cpp'
 * Total: 4 funcs (208 B), unmatched: 4 funcs
 * LIBRARY audit 2026-12-15 (lane 13, re-verified): all 4 are
 * third-party Boost 1.58.0 (boost::scoped_static_mutex_lock,
 * dynamically-linked Boost below DT_NEEDED per DEPENDENCIES.md;
 * these weak/inline copies are statically emitted in firmwareExe).
 * No toml rows exist for 0x002a2c18..0x002a2ca0 and no Boost source
 * is in tree (toolchain libstdc++.a/libgcc.a dry-runs match 0 of
 * these VAs); recording them needs a toml-scoped `match-lib
 * --apply` against a Boost 1.58 TU (note 'boost 1.58.0'), never
 * FUNCTION. Inventory only here. */

// ADDRESS: 0x002a2c18
// SYMBOL: _ZN5boost24scoped_static_mutex_lockC2ERNS_12static_mutexEb
// DEMANGLED: boost::scoped_static_mutex_lock::scoped_static_mutex_lock(boost::static_mutex&, bool)  (48 B)

// ADDRESS: 0x002a2c48
// SYMBOL: _ZN5boost24scoped_static_mutex_lockD1Ev
// DEMANGLED: boost::scoped_static_mutex_lock::~scoped_static_mutex_lock()  (32 B)

// ADDRESS: 0x002a2c68
// SYMBOL: _ZN5boost24scoped_static_mutex_lock4lockEv
// DEMANGLED: boost::scoped_static_mutex_lock::lock()  (54 B)

// ADDRESS: 0x002a2ca0
// SYMBOL: _ZN5boost24scoped_static_mutex_lock6unlockEv
// DEMANGLED: boost::scoped_static_mutex_lock::unlock()  (74 B)
