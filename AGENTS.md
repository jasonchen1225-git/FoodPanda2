# AGENTS.md

## Project

C++17 terminal app. CMake builds one static lib (`FoodPandaCore`) and two CLI executables: `main` (interactive restaurant browser) and `checkout` (smart ordering / savings checkout demo). No third-party dependencies, no tests, lint, or CI config — verify changes by building and running the CLIs.

## Build & run

```powershell
cmake -S . -B build -G Ninja
cmake --build build
.\build\main.exe      # run from repo root
.\build\checkout.exe  # smart ordering demo; run from repo root
```

`main` loads `data/restaurants.csv` via `getRestaurantData("data/restaurants.csv")`, and `checkout` loads `data/menu.csv` via `getMenuData("data/menu.csv")`. Both paths resolve relative to the current working directory, so running an exe from `build/` fails with `Fatal error: Cannot open file: ...`.

`checkout` usage: `checkout [--fee N] [--veg] [--max-spicy N] [--avoid a,b] [id:qty ...]`. With no `id:qty` args it runs a built-in sample order.

## Layout

- Public headers under `include/...`; implementations under `lib/Core/...` mirroring that path.
- `lib/Core` is also an include root. `GetRestaurantData.h` / `GetMenuData.h` sit next to their `.cpp` and are included as `"GetRestaurantData.h"` / `"GetMenuData.h"` (they are not under `include/`).
- Menu/ordering domain lives under `include/Menu/` + `lib/Core/Menu/` and `include/Order/` + `lib/Core/Order/`. The `checkout` demo wires sample combos/discount rules in `tools/cli/checkout_main.cpp`.
- `CMakeLists.txt` lists sources explicitly (no globbing). Add every new `.cpp` there or it will not be compiled/linked.

## Domain conventions

- `Restaurant::rating` is an int `0`–`50` encoding one decimal place (`49` means `4.9`). The UI renders it as `rating/10` + `"."` + `rating%10`. Validation expects rating `0`–`50`, `deliveryFee >= 0`, `id > 0`, and unique IDs; the `RestaurantData` constructor throws on bad rows.
- Filters use `-1` as the "off" sentinel; `clearFilters()` restores `-1`. Sorts: ID ascending, fee ascending, rating descending; ties break by ID.
- CSV format: the first line is a header and is skipped. `id` is before the first comma, `name` between the first and second-last comma, `fee` between the last two commas, `rating` after the last comma. Names may contain commas and may be wrapped in double quotes (quotes are stripped).
- `RestaurantList` page size must be `1`–`8` (default `5`); other values throw.
- Menu CSV (`data/menu.csv`): `id,name,price,vegetarian,spicy,allergens`; `vegetarian` is `0`/`1`, `spicy` is `0`–`3`, and `allergens` is a `;`-separated list (may be empty). Quoted fields are supported.
- `Checkout` picks the single best-value discount rule (ties break by lower rule id), flags allergen/vegetarian/spicy conflicts, and only *suggests* cheaper combos and the next discount threshold (it does not rewrite the order).

## Rendering

- Fixed inner width `kInnerWidth = 60`. Table columns and components use fixed widths in `RestaurantList.cpp`; keep header/row widths in sync when editing.
- All output is plain `std::ostream`; `DeliveryApp::render` renders the root panel. UI code lives under `lib/Core/Panel/`.

## Style

- Invalid input throws `std::invalid_argument` / `std::runtime_error`; `main` catches and shows the message. Follow this pattern rather than returning error codes.
