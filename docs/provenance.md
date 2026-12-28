# Provenance

## 2026-12-28

The project maintainer requested continued stock matching for `firmwareExe`. `TreeRemoveKey` now assembles its short branch against a local copy of the Paho helper and matches all 4 bytes. The httplib append assertion clone matches all 32 bytes after relocation masking. Its four audited operands agree with stock.

`MachineInfo::~MachineInfo` and `VideoNetwork::get` matched 384 and 310 bytes after relocation masking. The operand audit found no differences. The destructor's section-relative store was checked separately against the object and stock symbol tables. Both stores address `MachineInfo::instMachineInfo`.
