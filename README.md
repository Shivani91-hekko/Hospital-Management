# Hospital Management System – C++17

A console-based hospital inventory management project built with C++ Object-Oriented Programming, class templates, function templates, manual dynamic memory allocation, and exception handling. It manages medicine and medical equipment records.

## Features

- Add, display, search, and remove medicines.
- Add, display, search, and remove medical equipment.
- Search records by their ID.
- Remove records by their displayed array index.
- Automatically double the storage capacity when an inventory array becomes full.
- Find the item with the highest quantity and the item with the lowest unit price in each inventory.
- Handle invalid menu input, invalid search IDs, empty inventories, and invalid removal indexes.
- Use a custom `StoreException` exception class.
- Use deep-copy construction and copy assignment in `Store<T>` to avoid shallow-copy ownership problems.
- Release dynamically allocated arrays in the `Store<T>` destructor.

## Requirements

- A C++17-compatible compiler, such as GCC or MinGW-w64.
- No third-party libraries are required.
- The project intentionally avoids STL containers and algorithms. It uses manually managed dynamic arrays.

## Files

```text
HospitalManagementSystem.cpp   # Complete application source code
README.md                       # Project documentation and run instructions
```

All template definitions are in the `.cpp` file. This is intentional: template definitions must be visible at the point where the compiler instantiates them. If the project is later split into header and source files, keep the `Store<T>` and function-template definitions in a header (or include a template implementation file from that header).

## Compile and run

### Windows (MinGW / VS Code terminal)

Open a terminal in the folder containing `HospitalManagementSystem.cpp`, then run:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic HospitalManagementSystem.cpp -o HospitalManagementSystem.exe
.\HospitalManagementSystem.exe
```

If `g++` is not recognized, install a C++ compiler such as MinGW-w64 and add its `bin` directory to your system `PATH`.

### Linux

```bash
g++ -std=c++17 -Wall -Wextra -pedantic HospitalManagementSystem.cpp -o hospital_management
./hospital_management
```

### macOS

```bash
clang++ -std=c++17 -Wall -Wextra -pedantic HospitalManagementSystem.cpp -o hospital_management
./hospital_management
```

## How to use

1. Start the program.
2. Choose **Medicine Inventory Management** or **Medical Equipment Management**.
3. Use the submenu to add, display, search, or remove records.
4. The display output shows each record's zero-based array index in square brackets, such as `[0]` or `[1]`. Use this index when removing a record; do not enter its ID unless the ID and index happen to be the same.
5. Use the main menu to display both inventories, find the highest quantity or lowest price, or search both inventories by ID.
6. Choose **Exit** to end the program. The `Store<T>` destructors release the allocated arrays.

### Input notes

- Medicine IDs and equipment IDs must be positive and unique within their respective inventory.
- Quantity must be zero or greater.
- Price must be a non-negative number.
- Expiry date and department are entered as text. For example, use `12/2027` for an expiry date.
- Data is held in memory only. Records are not saved after the program exits.

## Project architecture

| Component | Responsibility |
|---|---|
| `StoreException` | Custom exception type for inventory errors. |
| `Medicine` | Structure containing ID, name, quantity, unit price, and expiry date. |
| `Equipment` | Encapsulated class containing ID, name, quantity, unit price, and department. |
| `Store<T>` | Reusable template that owns a dynamic array and implements add, remove, search, display, resize, and cleanup. |
| `findHighestQuantity<T>()` | Function template that returns a pointer to the record with the greatest quantity, or `nullptr` for an empty store. |
| `findLowestPrice<T>()` | Function template that returns a pointer to the record with the lowest price, or `nullptr` for an empty store. |
| Input helpers | Read and validate integer, decimal, and text input. |
| Inventory menus | Provide medicine and equipment operations. |
| `main()` | Runs the main menu and coordinates both inventories. |

## Dynamic array behavior

Each `Store<T>` starts with a capacity of 2. When `count == capacity`, `resize()` allocates a new array with twice the capacity, copies the existing records, deletes the old array, and updates the pointer and capacity. For example:

```text
Initial capacity: 2
Add first record
Add second record
Add third record
Capacity reached!
Resizing storage from 2 to 4
Existing records transferred successfully
```

The medicine and equipment stores grow independently because they are separate instances of `Store<T>`.

## Suggested test cases

| Test | Action | Expected result |
|---|---|---|
| Add medicine | Add one valid medicine | Record is added and success message appears. |
| Add equipment | Add one valid equipment record | Record is added and success message appears. |
| Resize medicine store | Add at least 3 medicines | Capacity grows from 2 to 4. |
| Resize equipment store | Add at least 3 equipment records | Equipment capacity grows from 2 to 4. |
| Search existing ID | Search for an ID already entered | Matching record and its index are displayed. |
| Search missing ID | Search for an unused positive ID | “No record found” / “not found” is displayed. |
| Remove valid index | Remove an index shown by display | Record is removed and later records shift left. |
| Remove invalid index | Enter an index outside the current range | An error message is displayed. |
| Remove from empty store | Attempt removal when no records exist | An empty-inventory error is displayed. |
| Highest quantity | Compare records with different quantities | Record with the greatest quantity is displayed. |
| Lowest price | Compare records with different prices | Record with the lowest price is displayed. |
| Exit | Select option 8 | Program exits and store destructors release memory. |

## C++ concepts for demonstration / viva

- **Class template:** `Store<T>` allows the same storage implementation to manage both `Medicine` and `Equipment`.
- **Function templates:** the highest-quantity and lowest-price functions work with either type through the common getter functions.
- **Dynamic memory:** `new T[capacity]` allocates the array; `delete[]` releases it.
- **Encapsulation:** `Equipment` keeps its data members private and exposes public getters/setters.
- **Constructors/destructor:** initialize objects and release the store's owned array.
- **Deep copy:** the copy constructor and assignment operator allocate a separate array and copy each record.
- **Exception handling:** invalid removal indexes and invalid search IDs throw `StoreException`, which is caught by the menus.

## Current scope and limitations

This project is specifically a **hospital inventory management prototype**. It does not currently implement patient registration, doctor records, appointments, billing, login/authentication, database storage, or file persistence. Inventory records are lost when the application closes. These can be added as future enhancements if required by the project rubric.

## License

Prepared as an academic demonstration project. Add your institution's required attribution or license details before redistribution if applicable.
