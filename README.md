# FoodPanda

A C++17 interactive terminal application for browsing a restaurant list. It renders a fixed-width panel UI, loads restaurants from a CSV file, and supports paging, filtering, sorting, and in-place updates.

## Requirements

- CMake 3.16+
- A C++17 compiler
- Ninja (recommended generator)

No third-party dependencies.

## Build

```powershell
cmake -S . -B build -G Ninja
cmake --build build
```

## Run

Run from the repository root so the CSV is found at its relative path:

```powershell
.\build\main.exe
```

`main` loads `data/restaurants.csv` relative to the current working directory. Running the executable from `build/` fails with `Fatal error: Cannot open file: data/restaurants.csv`.

## Commands

| Command | Description |
| --- | --- |
| `n` / `p` | Next / previous page |
| `fee N` | Keep restaurants with delivery fee `<= N` |
| `rating N` | Keep restaurants with rating `>= N` (integer `0`–`50`, e.g. `45` = 4.5) |
| `sort id` | Sort by ID ascending |
| `sort fee` | Sort by delivery fee ascending |
| `sort rating` | Sort by rating descending |
| `update ID FEE RATING` | Update a restaurant's delivery fee and rating |
| `clear` | Clear all filters and reset to the first page |
| `q` | Quit |

## Data format

`data/restaurants.csv` uses a header row followed by data rows:

```
id,name,deliveryFee,rating
101,Din Tai Fung,30,49
102,"Noodle, Rice & Tea",20,44
```

- `id` is before the first comma.
- `name` is between the first and second-last comma; it may contain commas and be wrapped in double quotes (quotes are stripped).
- `deliveryFee` is between the last two commas.
- `rating` is after the last comma and is an integer `0`–`50` encoding one decimal place (`49` = 4.9).

Invalid rows (bad rating/fee/id or duplicate IDs) throw and abort startup.

## Project layout

```
include/        Public headers
lib/Core/       Implementations mirroring include/, plus GetRestaurantData.h
tools/cli/      CLI entry point (main.cpp)
data/           restaurants.csv
```

`CMakeLists.txt` builds a static library `FoodPandaCore` and the `main` executable. Sources are listed explicitly, so add every new `.cpp` there.
