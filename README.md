# CS212 – Data Structures Course Project
## Project #77: Streetlight Repair Desk

A menu-driven C++ application for managing a streetlight inventory and its repair workflow. The project manually implements the required **Stack, Queue, Singly Linked List, Binary Search Tree (BST), and Bubble Sort** without `std::stack`, `std::queue`, `std::list`, `std::map`, or a ready-made tree.

**Registered Practical Section:** CRN 7182  
**Team ID:** Team 77

### Team Members

| # | Name | University ID |
|---|------|---------------|
| 1 | Mohamed Ahmed Abdelkhalek Gohary | `200038102` |
| 2 | Yusuf Ahmed Muhammad Sayed | `200067726` |
| 3 | Bilal Mahmoud Fahmy Mahmoud | `200069114` |
| 4 | Abdelrahman Salah Ibrahim Abdelwahab | `200070046` |
| 5 | Abdul-Azim Ibrahim Abdul-Azim Ibrahim Jabr | `200073612` |
| 6 | Hamza Abdelfattah Elazab Fayad | `200083256` |

---

## 1. Actual Data-Structure Design

| Structure | Source file | Manual implementation | Project-specific role |
|-----------|-------------|-----------------------|-----------------------|
| **Stack** | `Source_Code/Stack.h` | Two arrays of capacity 100 plus `topIndex` | Stores completed repairs in **LIFO** order; supports `push`, `pop`, `peek`, `isEmpty`, `isFull`, `size`, display, synchronized removal, and Undo. |
| **Queue** | `Source_Code/Queue.h` | Circular arrays of capacity 100 with `frontIndex`, `rearIndex`, and `itemCount` | Stores broken lights awaiting technicians in **FIFO** order; supports `enqueue`, `dequeue`, `front`, `getRear`, `isEmpty`, `isFull`, `size`, display, duplicate checks, and synchronized removal. |
| **Singly Linked List** | `Source_Code/LinkedList.h` | Dynamic `ListNode` objects linked from `head` | Owns the inventory records (`id`, `street`, `status`); implements insertion, deletion, search, traversal/display, count, and Bubble Sort. |
| **BST** | `Source_Code/BST.h` | Dynamic `BSTNode` objects linked from `root` | Indexes unique Pole IDs; implements recursive insertion, search, three-case deletion, count, and Inorder/Preorder/Postorder traversals. |
| **Bubble Sort** | `Source_Code/LinkedList.h` | Adjacent-node comparisons with an early-exit `swapped` flag | Sorts inventory alphabetically by street name. Complete `Streetlight` values are swapped; the BST stores only IDs, so its index remains valid. |
| **Record model** | `Source_Code/Streetlight.h` | `Streetlight` struct | Defines the shared Pole ID, street name, and Working/Broken status. |

Adding a pole inserts its record into the Linked List and its unique ID into the BST. Updating or reporting a fault changes the same list record. Repairing moves an ID from the Queue to the Stack; Undo moves it back. Deleting a pole removes its ID/record from **all four structures**, including any queued fault and repair-history entries.

## 2. Menu Options

| Choice | Action | Choice | Action |
|--------|--------|--------|--------|
| `1` | Add New Pole | `8` | Repair Next Light: dequeue → push |
| `2` | Delete Pole from all structures | `9` | View Queue front/rear and Stack top |
| `3` | Update Street Name | `10` | Undo Last Repair: pop → re-enqueue |
| `4` | Display/traverse Inventory | `11` | Bubble Sort Inventory by Street |
| `5` | Search Pole using BST + record lookup | `12` | Display counts and empty/full states |
| `6` | BST Inorder/Preorder/Postorder | `13` | Load four sample poles safely |
| `7` | Report Broken Light: enqueue | `0` | Exit safely |

Two integrated scenarios beyond CRUD are **FIFO technician dispatch followed by LIFO repair history** and **Undo/Reopen**, which moves the latest Stack repair back to the FIFO Queue while preventing duplicates and handling full capacity.

## 3. Labs and R1–R10 Coverage

| Requirement | Where it is satisfied |
|-------------|------------------------|
| **R1 – Language and originality** | Standard C++11; all assessed structures and Bubble Sort are handwritten in `Source_Code/`. |
| **R2 – Stack (Lab 2)** | `Stack.h`: `push`, `pop`, `peek`, `isEmpty`, `isFull`, `size`, top-to-bottom display; meaningful repair-history/Undo workflow. |
| **R3 – Queue (Lab 3)** | `Queue.h`: `enqueue`, `dequeue`, `front`/peek, `getRear`, `isEmpty`, `isFull`, `size`; meaningful FIFO dispatch workflow with circular slot reuse. |
| **R4 – Linked List (Lab 5)** | `LinkedList.h`: insertion, deletion, search, traversal/display, count, and sorting of application records. Lab 4 pointer concepts are used by the dynamic nodes. |
| **R5 – BST (Lab 6)** | `BST.h`: unique-key insertion with duplicate handling, recursive search, leaf/one-child/two-child deletion, Inorder, Preorder, and Postorder. |
| **R6 – Searching/sorting** | Recursive BST search by ID and adjacent-swap Bubble Sort by street; selection and complexity are explained below and in the report. |
| **R7 – Usable application** | Repeatable formatted menu, add/delete/update/search/display, current sizes and empty states, and safe Exit. |
| **R8 – Validation** | Non-numeric input recovery, invalid choices, positive/unique/missing ID checks, empty and one-element states, duplicate Queue prevention, and 100-item Stack/Queue limits. |
| **R9 – Integrated behavior** | One Pole ID moves through List + BST + Queue + Stack; modifications and deletion keep every structure synchronized. |
| **R10 – Testing and analysis** | `Tests/` contains normal, invalid, empty, boundary, integration, capacity, and wraparound evidence; Big-O and limitations appear below and in the report. |

## 4. Project Layout

```text
Streetlight_Repair/
├── README.md
├── build.bat
├── Source_Code/
│   ├── Streetlight.h
│   ├── Stack.h
│   ├── Queue.h
│   ├── LinkedList.h
│   ├── BST.h
│   └── main.cpp
├── Report/
│   └── CS212_Project_77_Streetlight_Repair_Desk_Report.docx
├── Screenshots/
│   ├── code_01_linked_list.png
│   ├── code_02_bst.png
│   ├── code_03a_queue.png
│   ├── code_03b_stack.png
│   ├── code_04_bubble_sort.png
│   ├── exec_01_menu_and_inventory.png
│   ├── exec_02_bst_lookup_traversals.png
│   ├── exec_03_integrated_queue_stack_undo.png
│   ├── exec_04_validation_edge_cases.png
│   └── exec_05_sorting_and_sync_delete.png
└── Tests/
    ├── test_cases_documentation.md
    └── sample_demo_input.txt
```

## 5. Compile and Run

Only a standard C++ compiler is required; there are no external dependencies.

### Linux / macOS / Windows with MinGW

From the repository root:

```bash
g++ -std=c++11 -Wall -Wextra -Wpedantic Source_Code/main.cpp -o streetlight_app
./streetlight_app
```

On Windows CMD/PowerShell, run `streetlight_app.exe` after compiling with `-o streetlight_app.exe`.

### Windows one-click build

Double-click `build.bat`. It compiles `Source_Code/main.cpp` together with its local headers and runs the resulting executable. If compilation fails, install MinGW-w64 and ensure `g++` is available in `PATH`.

### Reproduce the short end-to-end demo

```bash
./streetlight_app < Tests/sample_demo_input.txt
```

The demo loads sample data, displays records and traversals, searches and updates a pole, reports a fault, repairs the oldest queued pole, undoes the repair, sorts the inventory, deletes a queued pole, and prints final structure sizes.

## 6. Complexity of the Actual Implementation

Let `n` be the number of poles, `q` the Queue size, `s` the Stack size, and `h` the BST height.

| Operation | Time |
|-----------|------|
| Stack `push`, `pop`, `peek`, `size`, empty/full checks | `O(1)` |
| Stack synchronized `remove` | `O(s)` |
| Queue `enqueue`, `dequeue`, `front`, `getRear`, `size`, empty/full checks | `O(1)` |
| Queue `contains` and synchronized `remove` | `O(q)` |
| Linked List append/search/delete/traversal | `O(n)` worst case |
| BST insert/search/delete | `O(h)`: `O(log n)` when balanced, `O(n)` in a skewed tree |
| BST traversals | `O(n)` |
| Menu search/display after a BST match | `O(h + n)`, because the BST finds the ID and the list supplies the full record |
| Bubble Sort by street | `O(n²)` comparisons; `O(1)` auxiliary space |

The Linked List and BST together use `O(n)` dynamic nodes; Stack and Queue storage is fixed at 100 entries each.

## 7. Tests, Screenshots, and Report

- [Detailed test matrix and actual results](Tests/test_cases_documentation.md)
- [Reproducible demo input](Tests/sample_demo_input.txt)
- [Full project report](Report/CS212_Project_77_Streetlight_Repair_Desk_Report.docx)
- Labeled code and execution evidence is in [`Screenshots/`](Screenshots/).

The final verification includes direct data-structure checks, scripted application workflows, full-capacity tests, circular Queue wraparound, and builds with warnings treated as errors plus AddressSanitizer/UndefinedBehaviorSanitizer.

## 8. Realistic Limitations

1. The BST is not self-balancing; sorted insertion can produce a chain and `O(n)` operations.
2. Stack and Queue each hold at most 100 entries. The Queue reuses freed slots circularly, but its total capacity remains fixed.
3. Records are kept in memory only and are not persisted after Exit.
