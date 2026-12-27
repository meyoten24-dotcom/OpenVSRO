# Flow 02 — NPC Shop Purchase & Item Persistence

```mermaid
sequenceDiagram
    participant C as sro_client.exe (CIFShop)
    participant GS as SR_GameServer (CGObjPC)
    participant NPC as CGObjNPC (CPublisher)
    participant Sh as SR_ShardManager (CShardDB)

    C->>GS: 0x7045 Select/Talk NPC
    GS->>NPC: Attach Player Relation to m_Publisher.m_setObservers
    C->>GS: 0x7034 StorageOp_BuyItem (Tab, Slot, Count)
    GS->>GS: FindInteractionNPC() -> Verify Observer Membership (else 0x1C0D)
    GS->>GS: Validate Gold, Inventory Free Slot, _RefPricePolicyOfItem
    GS->>Sh: Async Persistence Request (_Items, _Inventory, _Char Gold)
    Sh-->>GS: Commit OK (Item Serial64)
    GS-->>C: 0xB034 Inventory Update + Gold Sync
```
