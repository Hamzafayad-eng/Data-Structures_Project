# CS212 Project #77 — Test Cases and Verification

## 1. Reproducing the Short Demo

From the repository root:

```bash
g++ -std=c++11 -Wall -Wextra -Wpedantic Source_Code/main.cpp -o streetlight_app
./streetlight_app < Tests/sample_demo_input.txt
```

The supplied input performs this workflow: load sample data → display inventory → print three BST traversals → search Pole `20` → update its street → report it broken → inspect Queue/Stack → repair the oldest waiting Pole `30` → inspect again → undo → sort by street → delete queued Pole `30` → display system status → Exit.

## 2. Final Test Matrix

| ID | Category | Input / steps | Expected result | Actual result | Outcome |
|----|----------|---------------|-----------------|---------------|---------|
| **TC-01** | Normal CRUD | Choose `13`, then `4`, `6`, and `12`; choose `13` again. | Four records appear in List/BST; Poles `30`, `70` wait in Queue; repeat loading adds no duplicates. | List/BST count was `4`, Queue size was `2`; Inorder was `20 30 50 70`; second load printed `Sample data is already loaded!`. | **PASS** |
| **TC-02** | BST search and traversals | Search `20`, update its street to `Zamalek Road`, then choose `6`. | Existing ID is found and its full record is displayed; all traversals remain correct after update. | Preorder was `50 30 20 70`, Postorder was `20 30 70 50`, and the updated record was displayed correctly. Missing ID `999` was rejected. | **PASS** |
| **TC-03** | Empty structures | At startup choose `4`, `6`, `9`, `8`, `10`, `11`, and `12`. | Every empty state is handled without an invalid access or crash. | Empty List/BST/Queue/Stack messages appeared; repair, Undo, and sort remained safe; all sizes were zero. | **PASS** |
| **TC-04** | Single item / root-only BST | Add Pole `50`; search, traverse, update, and sort it; then delete it. | One-record operations work and deletion resets every structure to empty. | Pole `50` was added, updated, sorted, found, and deleted; final List/BST counts were zero. | **PASS** |
| **TC-05** | Invalid and duplicate input | Enter `abc`, menu choice `99`, ID `-5`, duplicate ID `50`, and missing ID `999`. | Numeric input recovers; invalid choice, nonpositive ID, duplicate, and missing key are rejected clearly. | `readInt()` discarded `abc` and continued; all invalid cases produced their specified messages without termination. | **PASS** |
| **TC-06** | FIFO → LIFO dispatch | Load sample data; report Pole `20`; choose Repair Next with technician `Eng Ahmed`. | Oldest queued Pole `30`, not newly reported `20`, is repaired; status becomes Working and ID enters Stack. | Output showed `Repairing Front Pole #30`; Queue front became `70`, and Stack top became `30`. | **PASS** |
| **TC-07** | Undo / reopen | After TC-06, choose `10`, then `9`. | Latest repair leaves Stack, Pole `30` becomes Broken, and ID returns to Queue rear. | Queue order became `70`, `20`, `30`; Stack was empty; front/rear display showed `70`/`30`. | **PASS** |
| **TC-08** | Synchronized deletion | Delete a queued pole; separately repair a pole and then delete it. | List, BST, pending Queue entries, and matching Stack history are all removed. | List/BST/Queue/Stack counts and displays contained no deleted ID; Undo after deleting repaired history reported no repairs. | **PASS** |
| **TC-09** | Bubble Sort | After updating Pole `20` to `Zamalek Road`, choose `11`; search all IDs. | Adjacent-swap Bubble Sort orders full records by street without losing ID/status associations. | Order was `Nile Avenue`, `Ramses Street`, `Tahrir Street`, `Zamalek Road`; every record remained searchable and unchanged apart from ordering. | **PASS** |
| **TC-10a** | Full Stack boundary | Report and repair one pole 100 times; queue one more fault and request repair. | Stack reaches exactly 100; a further repair is refused **before dequeueing**, preserving the waiting fault. | Stack was `100/100` and Full=Yes; Queue remained `1/100` with Pole `1` at front. Overflow push also left direct Stack state unchanged. | **PASS** |
| **TC-10b** | Full Queue boundary | Repair Pole `1`; fill Queue with Poles `2`–`101`; request Undo. | Queue reaches exactly 100; Undo leaves the repair on Stack instead of losing it. | Queue was `100/100` and Full=Yes; Stack remained `1/100` with Pole `1` at top. Overflow enqueue left direct Queue state unchanged. | **PASS** |
| **TC-11** | Undo duplicate / EOF | Repair a pole, report the same ID again, then Undo; separately run with immediate EOF. | No duplicate Queue entry is created; EOF exits safely. | Duplicate-avoidance message appeared, Queue size stayed `1`, Stack size became `0`; empty stdin printed the exit message and terminated. | **PASS** |
| **TC-12** | Circular Queue wraparound | Directly enqueue IDs `0`–`99`; dequeue `0`; enqueue `1000`; remove `50`; drain. | Freed array slot is reused and synchronized removal preserves exact FIFO order. | Front/rear after wrap were `1`/`1000`; drain order was `1`–`49`, `51`–`99`, then `1000`; final Queue was empty and reusable. | **PASS** |

## 3. Additional Direct Structure Verification

The final classes were exercised independently as well as through the menu:

- **Stack:** empty peek/pop, LIFO order, top/middle/bottom/only-item removal, technician alignment, capacity 100, overflow, and complete drain.
- **Queue:** empty front/getRear/dequeue, FIFO order, front/middle/rear/only-item removal, duplicate lookup, capacity 100, overflow, wraparound, complete drain, and reuse after reset.
- **Linked List:** empty search/delete/display, insertion, complete-record search/update, alphabetical sorting, head/middle/tail/missing/final deletion, and single-node sorting.
- **BST:** empty search/delete/traversals, unique insert/search/count, leaf deletion, one-child deletion, two-child root deletion, root-only deletion, and sorted Inorder after every case.

Automated verification completed with **262 direct assertions and 66 scripted integration assertions**. The application and test harness compiled under C++11 with `-Wall -Wextra -Wpedantic -Werror`; AddressSanitizer and UndefinedBehaviorSanitizer reported no errors or leaks in the instrumented runs.

## 4. Complexity Analysis of the Actual Code

Let `n` be the inventory size, `q` the Queue size, `s` the Stack size, and `h` the BST height.

- **Stack:** `push`, `pop`, `peek`, `size`, `isEmpty`, and `isFull` use direct array indexing: **O(1)**. `remove(id)` compacts the parallel arrays: **O(s)**.
- **Circular Queue:** `enqueue`, `dequeue`, `front`, `getRear`, `size`, `isEmpty`, and `isFull`: **O(1)**. `contains` scans active entries and `remove` rotates at most the original entries: **O(q)**.
- **Linked List:** append, search, deletion, and traversal/display: **O(n)** worst case. Bubble Sort compares adjacent nodes and swaps complete records: **O(n²)** time and **O(1)** auxiliary space.
- **BST:** insertion, search, and deletion: **O(h)**, which is **O(log n)** when balanced and **O(n)** for a skewed tree. Each traversal visits all nodes: **O(n)**. Duplicate insertion does not create another node.
- **Integrated record lookup:** menu search uses the BST and then retrieves the full record from the Linked List: **O(h + n)**. The BST intentionally stores only IDs, so Bubble Sort cannot invalidate record pointers.

Dynamic List/BST storage is **O(n)**. Queue and Stack arrays have fixed **O(1)** capacity relative to the variable inventory size.

## 5. Known Limitations

1. The BST is unbalanced, so ordered IDs can degrade operations to `O(n)`.
2. Queue and Stack capacities are fixed at 100 entries each, although the circular Queue reuses released slots.
3. Data is volatile and lasts only for the current process; no file/database persistence is included.
