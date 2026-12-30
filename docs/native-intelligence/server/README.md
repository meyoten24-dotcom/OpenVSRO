# Native Server Subsystems & Handler Coverage Index

All 9 server executables plus shared `ServerFramework` mapped directly from source handler tables (`../inventory/server_handlers.json`).

| Server / Module | Registered Opcode Handlers | Primary Doc |
|---|---|---|
| `JMX_CommonServers/CertificationServer` | `2` | `../05-SERVER-ARCHITECTURE.md`, `../13-PACKET-CATALOG.md` |
| `JMX_CommonServers/GlobalManager` | `61` | `../05-SERVER-ARCHITECTURE.md`, `../13-PACKET-CATALOG.md` |
| `JMX_CommonServers/GatewayServer` | `21` | `../05-SERVER-ARCHITECTURE.md`, `../13-PACKET-CATALOG.md` |
| `JMX_CommonServers/DownloadServer` | `5` | `../05-SERVER-ARCHITECTURE.md`, `../13-PACKET-CATALOG.md` |
| `JMX_CommonServers/FarmManager` | `0` | `../05-SERVER-ARCHITECTURE.md`, `../13-PACKET-CATALOG.md` |
| `JMX_CommonServers/MachineManager` | `3` | `../05-SERVER-ARCHITECTURE.md`, `../13-PACKET-CATALOG.md` |
| `JMX_CommonServers/AgentServer` | `25` | `../05-SERVER-ARCHITECTURE.md`, `../13-PACKET-CATALOG.md` |
| `SilkroadOnline/Server/SR_ShardManager` | `22` | `../05-SERVER-ARCHITECTURE.md`, `../13-PACKET-CATALOG.md` |
| `SilkroadOnline/Server/SR_GameServer` | `95` | `../05-SERVER-ARCHITECTURE.md`, `../13-PACKET-CATALOG.md` |
| `JMX_ServerFramework/ServerFramework` | `27` | `../05-SERVER-ARCHITECTURE.md`, `../13-PACKET-CATALOG.md` |

## Cross-References
- Architecture: `../05-SERVER-ARCHITECTURE.md`
- Shared Framework: `../07-SHARED-LIBRARIES.md`
- DB Mapping: `../11-SOURCE-DB-MAPPING.md`
