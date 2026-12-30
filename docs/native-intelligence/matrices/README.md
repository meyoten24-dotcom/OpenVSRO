# Dependency, Database & SMC Integration Matrices

| Matrix Document | Scope | Primary Evidence Source |
|---|---|---|
| `../11-SOURCE-DB-MAPPING.md` | C++ classes/jobs -> SQL tables & stored procedures | `../inventory/deep_extraction_v2.json`, `deep_extraction_v3.json` |
| `../22-SMC-INTEGRATION-MATRIX.md` | SMC UI pages & plugins -> opcodes -> GlobalManager/ShardManager/DB | `../inventory/smc_gm_audit.json`, `SMDashboardView.cpp` |
| `../26-DEPENDENCY-MATRIX.md` | Feature -> Client UI / Server / Shared Lib / DB / SMC cross-matrix | `../inventory/files.json`, `server_handlers.json` |
