# Food Management System (C)

A menu-driven C program that simulates a simple **online food management / ordering system**. It supports two roles:

- **Restaurant Admin**: add/delete restaurants, add menu items, set “Item of the Day”.
- **Customer**: search items, view sorted menus, estimate delivery time, and place orders.

The program comes with a few **pre-loaded restaurants and menus** (hardcoded in `main`) so you can try features immediately.

## Features

### Restaurant Admin
- Add a new restaurant (name, address, area)
- Add food items to:
  - Generic menu
  - Special menu
- Add/replace **Item of the Day** for a restaurant
- Delete a restaurant

### Customer
- Get **minimum estimated delivery time** for a food item (by comparing service times across restaurants) 
- Check **availability** of a food item (prints one matching restaurant + price)
- Place an order from a chosen restaurant (shows total price + estimated delivery time + order ID)
- View a restaurant’s items sorted:
  - By **name** (merged view of generic + special)
  - By **price**
- View all restaurants’ menus in a given **area**
- View **all special items** across selected restaurants (sorted by name and by price)
- View **Item of the Day** across restaurants in an area (sorted by name and by price)
- Find **common items** across selected restaurants
- Find **unique items** across selected restaurants

## Limits (compile-time constants)

These are defined as macros near the top of the source:

- Max restaurants: `RESTAURANT_LIST` (default: 10)
- Menu items per restaurant per menu type: `MENU_LIST` (default: 10)
- Max orders stored per restaurant: `MAX_ORDER` (default: 20)
- Delivery time added to prep time: `DELIVERY_TIME_h` / `DELIVERY_TIME_m` (default: 1 hour)

Note: All data is stored **in memory only** (no file/database persistence).

## Build & Run (Windows)

###  GCC (MinGW-w64) (recommended)

1. Open PowerShell or CMD in this folder.
2. Compile:

```bash
gcc BT25CSE023_food_management.c -o food_management.exe
```

3. Run:

```bash
./food_management.exe
```

## How to Use

When you run the program, you’ll see:

- **Gateway menu**
  - `1` Restaurant Admin Profile
  - `2` Customer Profile
  - `3` Exit

Follow on-screen prompts to enter restaurant names/addresses, menu items, quantities, etc.

### Tip: Use the pre-loaded data

The program already includes sample restaurants (e.g., `Taj Hotel`, `The Lalit`, `The Pune Hyatt`) with menus. Use those names/addresses as prompted to test features quickly.

## File

- `BT25CSE023_food_management.c` — complete implementation (all logic is in this one file)

## Notes

- Sorting/searching is done in-memory using standard techniques (binary search, merge sort, and insertion sort).
- Input is interactive (uses `scanf`). Avoid entering overly long strings beyond the defined limits.
