# BinaryTree150 🌳

A C++ implementation of a Binary Search Tree (BST) with extended functionality.  
Includes standard operations like insert, remove, and traversal, plus a unique 
`trimTwigs()` feature that identifies and removes "twig paths" from the tree.

---

## ✨ Features
- Insert and remove nodes (with in-order successor replacement for deletes).
- Copy constructor and deep assignment operator.
- Tree traversal:
  - In-order
  - Pre-order
  - Post-order
- Pretty-print tree structure with child markers.
- `contains()` and `size()` utility functions.
- **`trimTwigs()`**:
  - Finds twig paths (chains of nodes with no siblings, ending at a leaf).
  - Collects them in an `ArrayBasedList` of `LinkedListWithTail`.
  - Removes twig paths from the tree.

---

## 📂 Project Structure
- `BinaryTree150.h` – Header file (class definitions).
- `BinaryTree150.cpp` – Implementation file (methods).
- `ArrayBasedList.h/cpp` – Custom array-based list for twig collection.
- `LinkedListWithTail.h/cpp` – Custom linked list for twig representation.
- `main.cpp` – Example driver to test tree operations.

---

## 🚀 Example Usage
```cpp
#include "BinaryTree150.h"
#include <iostream>
using namespace std;

int main() {
    BinaryTree150 tree;
    tree.insert(50);
    tree.insert(30);
    tree.insert(70);
    tree.insert(20);
    tree.insert(40);
    tree.insert(60);

    cout << "Tree (In-Order):" << endl;
    tree.printInOrder(cout);

    cout << "\nTrimming twigs..." << endl;
    ArrayBasedList twigs = tree.trimTwigs();

    cout << "\nTree after trim:" << endl;
    tree.printAsTree(cout);

    return 0;
}
