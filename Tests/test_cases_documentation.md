# CS212 Project #77 — Test Cases and Verification

## 1. Reproducing the Demo

From the repository root:

```bash
g++ -std=c++11 -Wall -Wextra -Wpedantic Source_Code/main.cpp -o streetlight_app
./streetlight_app < Tests/test_inputs.txt
```

The supplied input uses the four initial records, displays the inventory and BST traversals, searches and updates Pole `101`, reports Poles `101` and `102`, repairs the oldest queued pole, undoes the repair, sorts the inventory, deletes queued Pole `102`, prints structure sizes, and exits.

## 2. Test Matrix

| ID | Category | Input / steps | Expected result | Actual result | Outcome |
|----|----------|---------------|-----------------|---------------|---------|
| **TC-01** | Initial records and traversals | Run `4`, `6`, and `12` with the initial data. | Four records appear in List/BST; all traversals and counts are correct. | Inorder=`101 102 105 108`, Preorder=`105 102 101 108`, Postorder=`101 102 108 105`; List/BST counts=`4`. | **PASS** |
| **TC-02** | Search and update | Search `101`; update its street to `Zamalek Road`; search missing `999`. | Existing full record is found and updated; missing key is rejected. | Pole `101` changed from `University Road` to `Zamalek Road`; `999` printed `Pole not found in BST.` | **PASS** |
| **TC-03** | Empty structures | Delete initial IDs `105`, `102`, `108`, `101`; display/traverse/repair/Undo/sort/status. | Every empty state remains safe; no invalid access or crash. | List and all three BST traversals reported empty; Queue/Stack actions were safe; all counts were zero. | **PASS** |
| **TC-04** | Single item / root-only BST | Delete three initial records; display and sort remaining `101`, then delete it. | One-record operations work and deletion resets List/BST. | Pole `101` remained searchable and sortable, then was deleted successfully. | **PASS** |
| **TC-05** | Invalid and duplicate input | Enter `abc`, choice `99`, ID `-5`, duplicate `101`, missing `999`. | Recover from stream failure and reject invalid cases clearly. | `readInt()` recovered; invalid choice, nonpositive ID, duplicate, and missing ID messages appeared. | **PASS** |
| **TC-06** | FIFO → LIFO dispatch | Report `101`, then `102`; repair with `Eng Ahmed`. | Oldest Pole `101` is repaired first, marked Working, and pushed to Stack. | Output showed `Repairing Pole #101`; Pole `102` remained waiting and Stack size became `1`. | **PASS** |
| **TC-07** | Undo / reopen | After TC-06, choose `10`, then `9`. | Latest repair leaves Stack, Pole `101` becomes Broken, and returns to Queue rear. | Queue order became `102`, `101`; Stack size became zero. | **PASS** |
| **TC-08** | Synchronized deletion | Delete queued Pole `102`; separately repair and delete Pole `101`. | List/BST/Queue entries and matching Stack history are removed. | Pole `102` left List/BST/Queue; deleting repaired `101` emptied its Stack history and Undo found nothing. | **PASS** |
| **TC-09** | Bubble Sort | Update `101` to `Zamalek Road` and choose `11`. | Adjacent-swap Bubble Sort orders full records without losing associations. | Street order was `Campus Avenue`, `Main Boulevard`, `Tahrir Square`, `Zamalek Road`; IDs/statuses stayed attached correctly. | **PASS** |
| **TC-10a** | Full Stack boundary | Report/repair `101` 100 times; queue another fault and request repair. | Repair is refused before dequeue, preserving the waiting fault. | Stack stayed `100/100`; Queue stayed `1/100` with `Still Waiting` present. | **PASS** |
| **TC-10b** | Full Queue boundary | Repair `101`; fill Queue to 100; request Undo. | Undo leaves the repair on Stack when Queue is full. | Queue stayed `100/100`; Stack stayed `1/100`; no item was lost. | **PASS** |
| **TC-11** | Duplicate Undo / EOF | Repair `101`, report it again, then Undo; separately use immediate EOF. | No duplicate Queue entry is created; EOF exits safely. | Duplicate-avoidance message appeared; Queue size stayed `1`, Stack became `0`; EOF exited normally. | **PASS** |
| **TC-12** | Circular Queue wraparound | Directly enqueue `0`–`99`; dequeue `0`; enqueue `1000`; remove `50`; drain. | Released slot is reused and removal preserves FIFO order. | `getRear()` returned `1000`; drain order was `1`–`49`, `51`–`99`, `1000`; Queue ended empty and reusable. | **PASS** |

## 3. Direct Structure Verification

- **Stack:** empty peek/pop, LIFO order, top/middle/bottom/only-item removal, technician alignment, capacity 100, overflow, and complete drain.
- **Queue:** empty front/getRear/dequeue, FIFO order, front/middle/rear/only-item removal, duplicate lookup, capacity 100, overflow, wraparound, complete drain, and reuse after reset.
- **Linked List:** empty search/delete, insertion, complete-record search/update, alphabetical Bubble Sort, head/middle/tail/missing/final deletion, and single-node sorting.
- **BST:** empty search/delete/traversals, unique insert/search/count, leaf deletion, one-child deletion, two-child root deletion, root-only deletion, and sorted Inorder after each case.

Final verification completed with **262 direct structure assertions and 58 scripted integration assertions**. The code compiled as C++11 with `-Wall -Wextra -Wpedantic -Werror`. AddressSanitizer and UndefinedBehaviorSanitizer reported no errors or leaks in the instrumented runs.

## 4. Complexity of the Actual Implementation

Let `n` be the number of poles, `q` the Queue size, `s` the Stack size, and `h` the BST height.

- **Stack:** `push`, `pop`, `peek`, `size`, `isEmpty`, and `isFull`: **O(1)**. `remove(id)` compacts both arrays: **O(s)**.
- **Circular Queue:** `enqueue`, `dequeue`, `front`, `getRear`, `size`, `isEmpty`, and `isFull`: **O(1)**. `contains` and `remove`: **O(q)**.
- **Linked List:** append, search, deletion, traversal/display, and count: **O(n)** worst case. Adjacent-swap Bubble Sort: **O(n²)** time and **O(1)** auxiliary space.
- **BST:** insert/search/delete: **O(h)**, or **O(log n)** when balanced and **O(n)** for a skewed tree. Traversals: **O(n)**.
- **Integrated full-record lookup:** BST verification followed by Linked List record lookup: **O(h + n)**.

Dynamic List/BST storage is **O(n)**. Queue and Stack arrays have fixed capacities of 100 entries each.

## 5. Known Limitations

1. The BST is unbalanced, so ordered input can degrade operations to `O(n)`.
2. Queue and Stack each hold at most 100 entries; circular indexing reuses Queue slots but does not increase capacity.
3. Records remain in memory only and are not persisted after Exit.
