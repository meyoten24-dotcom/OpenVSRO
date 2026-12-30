# Flow 04 — Open Market (Consignment) Listing, Search, Purchase & Settlement

> **Evidence Status**: Verified directly from `SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler.cpp`, `SilkroadOnline/Server/SR_GameServer/OpenMarketMgr.{h,cpp}`, and `SilkroadOnline/Server/SR_GameServer/MainProcess.cpp`.

## 1. End-to-End Execution Sequence

```mermaid
sequenceDiagram
    participant Client as Client (Consignment UI)
    participant GS as SR_GameServer (CGObjPC)
    participant OMM as COpenMarketMgr (g_pOpenMarketMgr)
    participant Shard as SR_ShardManager
    participant DB as ShardDB (_OpenMarket / _Items)

    Client->>GS: 0x750E OpenMarketSelectReq (open consignment NPC mode)
    GS->>OMM: OnSelectGoodsReq(dwObjectID, pMsg)
    OMM-->>Client: 0xB50E OpenMarketSelectAck (player's listed goods)

    Client->>GS: 0x750C OpenMarketSearchReq (category, level, sort, page)
    GS->>OMM: OnSearchReq(dwObjectID, pMsg)
    OMM->>Shard: Forward search query to shard consignment index
    Shard-->>OMM: Matching listings
    OMM-->>Client: 0xB50C OpenMarketSearchAck (WriteTo goods list / 0x701B error)

    Client->>GS: 0x750A OpenMarketPurchaseReq (listingID, price)
    GS->>OMM: OnPurchaseGoodsReq -> OpenMarket_IsInMode check
    OMM->>Shard: Atomic purchase request (deduct buyer gold, transfer item)
    Shard->>DB: Update _OpenMarket, _Items, _Inventory, seller settlement
    Shard-->>OMM: Purchase commit result
    OMM-->>Client: 0xB50A OpenMarketPurchaseAck (0x701A on conflict)
    Shard-->>GS: Relay SOLD_ITEM_NOTICE to online seller
    GS->>OMM: COpenMarketMgr::OnSoldItemNotice
    OMM-->>Client: 0x350D OpenMarketSoldNotice

    Client->>GS: 0x750B OpenMarketReceiptReq (collect gold / expired items)
    GS->>OMM: OnReceiptReq -> Shard settlement
    OMM-->>Client: 0xB50B OpenMarketReceiptAck
```

## 2. Verified Source Anchors

| Stage | Verified File & Symbol |
|---|---|
| Client Packet Registration | `SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler.cpp` — `PC_MSG_HANDLER(0x750A, OnOpenMarketPurchaseReq)`, `0x750B` (`OnOpenMarketReceiptReq`), `0x750C` (`OnOpenMarketSearchReq`), `0x750E` (`OnOpenMarketSelectReq`) |
| Consignment Manager | `SilkroadOnline/Server/SR_GameServer/OpenMarketMgr.{h,cpp}` — `OnPutonGoodsReq`, `OnPutoutGoodsReq`, `OnPurchaseGoodsReq`, `OnSearchReq`, `OnSelectGoodsReq`, `OnGoodsDetailDataReq`, `OnReceiptReq`, `OnSoldItemNotice`, `UpdateOpenMarketGoods` |
| Anti-Abuse / Mode Checks | `OpenMarket_IsInMode` (NPC mode guard) and `CSuspectUserManager::LogMsg` on out-of-state packets |
| Seller Online Notification | `SilkroadOnline/Server/SR_GameServer/MainProcess.cpp` -> `COpenMarketMgr::OnSoldItemNotice` -> `0x350D` |
