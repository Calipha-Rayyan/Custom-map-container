# Custom Map Container (C++)

A custom implementation of the C++ `std::map` container using a Binary Search Tree (BST). This project demonstrates template programming, dynamic memory management, iterators, and fundamental data structure concepts without relying on the Standard Library `std::map`.

---

## Features

- Generic Template-Based Map (`Map<K, V>`)
- Binary Search Tree (BST) Implementation
- Key-Value Pair Storage
- Insert Elements
- Delete Elements
- Search by Key
- `operator[]` Support
- `at()` Function
- `contains()` Function
- `count()` Function
- Copy Constructor
- Assignment Operator
- Forward Iterator
- Reverse Iterator
- In-Order Traversal
- Reverse In-Order Traversal
- Dynamic Memory Management

---

## Technologies Used

- C++
- Templates
- Binary Search Tree (BST)
- Object-Oriented Programming
- Iterators
- Dynamic Memory Allocation
- Visual Studio

---

## Project Structure

```
.
├── Custom Map Container.cpp
└── README.md
```

---

## Implemented Functions

| Function | Description |
|----------|-------------|
| insert() | Insert or update a key-value pair |
| erase() | Remove an element |
| at() | Access value by key |
| operator[] | Insert or access an element |
| contains() | Check if a key exists |
| count() | Return 1 if key exists, otherwise 0 |
| size() | Number of stored elements |
| empty() | Check whether the map is empty |
| clear() | Remove all elements |

---

## Iterator Support

- Forward Iterator (In-Order Traversal)
- Reverse Iterator (Reverse In-Order Traversal)

Example

```cpp
for (auto it = myMap.begin(); it != myMap.end(); ++it)
{
    std::cout << it.get_current()->key << " : "
              << it.get_current()->value << std::endl;
}
```

---

## Requirements

- Windows
- Visual Studio 2022 (or newer)
- C++17 or later

---

## Future Improvements

- Self-Balancing AVL Tree
- Red-Black Tree Implementation
- STL-Compatible Iterators
- Exception Handling
- Const Iterators
- Range-Based For Loop Support
- Move Constructor
- Move Assignment Operator
- Unit Tests
- Performance Benchmarking

---

## Learning Outcomes

This project demonstrates practical implementation of:

- Binary Search Trees
- Generic Programming
- Template Classes
- Iterator Design
- Dynamic Memory Management
- Object-Oriented Programming
- Copy Semantics

---

## Author

**Muhammad Rayyan Bhatti**

BS Computer Science

Quaid-i-Azam University, Islamabad

GitHub: https://github.com/Calipha-Rayyan

---

## License

This project is developed for educational purposes.
