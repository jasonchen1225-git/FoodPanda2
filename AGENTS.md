# AGENTS.md

## Project

C++17 interactive terminal restaurant browser. CMake builds one static lib (`FoodPandaCore`) and one CLI executable (`main`). No third-party dependencies, no tests, lint, or CI config — verify changes by building and running the CLI.

## Build & run

```powershell
cmake -S . -B build -G Ninja
cmake --build build
.\build\main.exe    # run from repo root
```

`main` loads `data/restaurants.csv` via `getRestaurantData("data/restaurants.csv")`, resolved relative to the current working directory. Running the exe from `build/` fails with `Fatal error: Cannot open file: data/restaurants.csv`.

## Layout

- Public headers under `include/...`; implementations under `lib/Core/...` mirroring that path.
- `lib/Core` is also an include root. `GetRestaurantData.h` sits next to its `.cpp` and is included as `"GetRestaurantData.h"` (it is not under `include/`).
- `CMakeLists.txt` lists sources explicitly (no globbing). Add every new `.cpp` there or it will not be compiled/linked.

## Domain conventions

- `Restaurant::rating` is an int `0`–`50` encoding one decimal place (`49` means `4.9`). The UI renders it as `rating/10` + `"."` + `rating%10`. Validation expects rating `0`–`50`, `deliveryFee >= 0`, `id > 0`, and unique IDs; the `RestaurantData` constructor throws on bad rows.
- Filters use `-1` as the "off" sentinel; `clearFilters()` restores `-1`. Sorts: ID ascending, fee ascending, rating descending; ties break by ID.
- CSV format: the first line is a header and is skipped. `id` is before the first comma, `name` between the first and second-last comma, `fee` between the last two commas, `rating` after the last comma. Names may contain commas and may be wrapped in double quotes (quotes are stripped).
- `RestaurantList` page size must be `1`–`8` (default `5`); other values throw.

## Rendering

- Fixed inner width `kInnerWidth = 60`. Table columns and components use fixed widths in `RestaurantList.cpp`; keep header/row widths in sync when editing.
- All output is plain `std::ostream`; `DeliveryApp::render` renders the root panel. UI code lives under `lib/Core/Panel/`.

## Style

- Invalid input throws `std::invalid_argument` / `std::runtime_error`; `main` catches and shows the message. Follow this pattern rather than returning error codes.
