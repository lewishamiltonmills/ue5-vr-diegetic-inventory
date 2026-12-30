# Reusable Diegetic VR Inventory & Shop System (`VRDiageticUI`)

[![Reusable Diegetic VR Inventory & Shop System Preview](https://lewishamiltonmills.github.io/assets/vr-inventory-preview.png)](https://lewishamiltonmills.github.io/#projects)

*Click the preview above to watch the live video demo on [lewishamiltonmills.github.io](https://lewishamiltonmills.github.io/#projects).*

Final Year Dissertation (CO6008) built in **Unreal Engine 5.7 (C++ & OpenXR)**. This project implements a modular, data-driven 3D shop and body-relative VR inventory framework designed to replace immersion-breaking 2D menu overlays with physical, world-space interactions.

## Key Systems Implemented

- **Data-Driven Item Architecture (`ItemData.h`, `ItemIdentityInterface.h`, `BaseItem`):**
  - Custom `FItemData` (`FTableRowBase`) struct defining display names, descriptions, spawned actor classes, preview meshes, and icons for `DT_ItemDataBase` lookups.
  - `IItemIdentityInterface` (`GetItemIdentity`) providing decoupled DataTable row identification across C++ and Blueprint item actors.
- **VR Pawn, Holstering & Economy (`XRPawnBase`, `InventoryManagerComponent`):**
  - Dual-hand grab/release orchestration (`HandleGrabPressed` / `HandleGrabReleased`) with Blueprint extension hooks.
  - Body-relative phone holstering (`PhonePocketBox`, `HolsterPhoneComponent`) and `UInventoryManagerComponent` managing `InventoryArray`, `OnInventoryChanged` broadcasts, and `CanPocketActor` purchase validation.
  - Player currency balance (`AddFunds` / `SpendFunds`) integrated directly into the shop checkout loop.
- **Diegetic Shop & Checkout Loop (`AShopTransactionBay`, `ACardReader`, `APhoneActor`, `UPhoneScreenWidget`):**
  - Configurable `BuyMode` and `SellMode` transaction bays (`AShopTransactionBay`) using overlap scanning, database price lookup hooks, and floating camera-facing `UTextRenderComponent` price tags.
  - Physical tap-to-pay checkout via `ACardReader` when the player taps `APhoneActor` against the reader's `TapZone` (with transaction cooldown and audio feedback).
  - Diegetic smartphone screen (`UPhoneScreenWidget`) displaying live player balance via UMG `WidgetComponent`.
- **Anti-Theft Security Perimeter (`AShopPerimeterZone`):**
  - Tracks unpurchased shop stock inside `PerimeterBounds`, renders floating prices over stocked items, and automatically forces release and returns unpurchased items to a designated return target if carried outside the store.

## Tech Stack

- **Engine:** Unreal Engine 5.7
- **Languages & UI:** C++, Blueprints, UMG
- **VR / XR Plugins:** OpenXR, OpenXREyeTracker, OpenXRHandTracking
- **Modules:** `Core`, `CoreUObject`, `Engine`, `InputCore`, `HeadMountedDisplay`, `XRBase`, `EnhancedInput`

## Project Structure

```text
VRDiageticUI/
├── Config/                  # Unreal Engine project & input configuration
├── Content/                 # Maps, Blueprints, DataTables, and VR assets
├── Source/
│   ├── VRDiageticUI/        # Core C++ gameplay, VR pawn, shop, and inventory classes
│   ├── VRDiageticUI.Target.cs
│   └── VRDiageticUIEditor.Target.cs
└── VRDiageticUI.uproject
```

## Opening the Project

1. Install **Unreal Engine 5.7** and **Visual Studio** with the *Game development with C++* workload.
2. Right-click `VRDiageticUI.uproject` and select **Generate Visual Studio project files**.
3. Build the project in Visual Studio (`Development Editor` / `Win64`) or open `VRDiageticUI.uproject` directly in Unreal Editor.
