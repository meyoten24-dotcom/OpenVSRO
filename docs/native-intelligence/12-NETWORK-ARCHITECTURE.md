# 12 — Network & Protocol Architecture Audit

**Evidence Basis:** `JMX_Library/BSNet/`, `Common/Framework/MassiveMsg.cpp`, `ServerFramework/ServerProcess.cpp`, `SMC/SMNet.cpp`, `SMC/SMProcess.cpp`, `tests/world_client.py`, `tests/service_manager.py`.

- **Wire Frame:** `[WORD wSize (bit 15 = Blowfish)][WORD wOpcode][WORD wSecurity (Count+CRC)][BYTE payload[wSize]]`.
- **Handshake:** `0x5000`/`0x9000` Diffie-Hellman + Blowfish (`BSNet/security`), followed by `0x2001` module identity (`"ServiceManager"`, `"GlobalManager"`, `"SR_Client"`, etc.).
- **Keep-Alive:** `0x2002` (SMC sends every 5,000 ms if idle).
- **Massive Messages (`0x600D`):** `CMassiveMsg` header `{BYTE 1, WORD parts, WORD opcode}` + `{BYTE 0, data}` × parts.
- **SMC ↔ ShardManager Relay (`0x7203` / `0xB203`):** Wraps ShardManager management opcodes `0x4xxx` → `0x8xxx` via `CERT_SHARD::wManagerID`.
- **Wire Regression Suite:** `tools/check_packets.py` & `tools/check_layouts.py` validate 160 wire types & 93 packed structs against `tests/expected/PacketTypes.txt` & `PacketLayouts.txt`.
