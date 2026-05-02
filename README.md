# Capstone Project: Hybrid Inventory Manager

A console-based inventory manager with a **C data layer** (structs + binary file I/O)
and a **C++ menu/UI layer** (classes + STL).

---

## File Structure

```
capstone/
├── include/
│   ├── inventory.h          # C struct + function declarations (extern "C")
│   └── InventoryManager.h   # C++ class declaration
├── src/
│   ├── inventory.c          # C backend: binary file CRUD with fread/fwrite/fseek
│   ├── InventoryManager.cpp # C++ class wrapping C functions; STL vector + sort
│   └── main.cpp             # C++ menu driver with input validation
├── Makefile
├── CMakeLists.txt
└── README.md
```

---

## Build & Run

### Using Make (recommended)

```bash
cd capstone
make
./inventory_manager
```

### Using CMake

```bash
cd capstone
mkdir build && cd build
cmake ..
make
./inventory_manager
```

### Clean build artifacts

```bash
make clean
```

---

## How It Works

| Layer | Language | Responsibility |
|-------|----------|----------------|
| Data  | C        | Binary file (`inventory.dat`), `fread`/`fwrite`/`fseek`, CRUD |
| UI    | C++      | `InventoryManager` class, `std::vector`, `std::sort`, menu, input validation |

- Items persist in `inventory.dat` across restarts.
- Soft-delete sets `is_deleted = 1`; deleted items never appear in view or list.
- Duplicate IDs are rejected at `add_item`.

---

## Short Test Cases

1. **Add & persist**
   - Add items with IDs 1, 2, 3. Exit. Rerun. Choose List All → all 3 appear.

2. **Update persists**
   - Add item ID 10 (`Widget`, qty 5, price 9.99). Exit. Rerun. Update ID 10 to qty 50. Exit. Rerun. View ID 10 → qty is 50.

3. **Delete hides item**
   - Add item ID 20. Delete ID 20. Choose List All → ID 20 absent. View ID 20 → "not found".

4. **Duplicate ID rejected**
   - Add item ID 5. Add item ID 5 again → `[ERR] Add failed (duplicate ID ...)`.

5. **Input validation**
   - At any ID prompt enter `-3` or `abc` → re-ask. Enter empty name → re-ask. Enter `-1` quantity → re-ask.

---

## Acceptance Checks

- [x] Add 3 items, exit, run again, List All still shows them.
- [x] Updating an item remains updated after restart.
- [x] Deleted items do not show in list or view.
- [x] Duplicate IDs are rejected.
