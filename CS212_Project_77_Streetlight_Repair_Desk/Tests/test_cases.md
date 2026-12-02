# Test Cases — Streetlight Repair Desk

All rows below were executed against the submitted C++11 source. `Tests/test_inputs.txt` reproduces the main integrated demonstration.

| ID | Category | Input / action | Expected result | Actual result | Outcome |
|---|---|---|---|---|---|
| TC-01 | Normal / traversal | Choose `4`, `6`, `12` with initial data | Four records, correct traversals and counts | Inorder `101 102 105 108`; Preorder `105 102 101 108`; Postorder `101 102 108 105`; List/BST=`4` | PASS |
| TC-02 | Search / update | Search `101`, change street to `Zamalek Road`, search `999` | Existing record updates; missing ID rejected | Update succeeded; `999` printed `Pole not found in BST.` | PASS |
| TC-03 | Invalid input | Enter `abc`, choice `99`, ID `-5`, duplicate `101` | Recover and reject invalid data | Numeric recovery, invalid-choice, nonpositive-ID and duplicate messages appeared | PASS |
| TC-04 | Empty structures | Delete all four initial IDs, then display/search/repair/Undo/status | Safe empty messages and zero counts | No crash; List/BST/Queue/Stack were empty and counts were `0` | PASS |
| TC-05 | Single item / root only | Keep one record, display/sort/delete it | Single-node operations and final deletion work | Remaining record worked, then List/BST became empty | PASS |
| TC-06 | Duplicate report | Report `101` twice | No duplicate Queue entry | Second report rejected before another issue prompt; Queue=`1` | PASS |
| TC-07 | FIFO repair / LIFO history | Report `101`, then `102`; repair with `Eng Ahmed` | Oldest report repairs first and enters Stack | `101` became Working; `102` stayed queued; Stack contained `101 / Eng Ahmed` | PASS |
| TC-08 | Undo integration | After TC-07 choose Undo, then display | Latest repair returns to Queue rear as Broken | Queue order=`102`, `101 / Reopened Repair`; Stack=`0` | PASS |
| TC-09 | Synchronized deletion | Delete a queued pole and, separately, a repaired pole | No matching ID remains in any structure | Queue/Stack history, List record and BST ID were removed | PASS |
| TC-10 | Bubble Sort | Update `101` to `Zamalek Road` and choose `11` | Alphabetical streets with full records aligned | Order=`Campus Avenue`, `Main Boulevard`, `Tahrir Square`, `Zamalek Road` | PASS |
| TC-11 | Full Stack boundary | Complete 100 repairs, queue one more report, request Repair | Reject before dequeue; preserve waiting report | Stack stayed `100/100`; Queue stayed `1/100`; no extra technician prompt | PASS |
| TC-12 | Full Queue boundary | Keep one repair on Stack, fill Queue to 100, request Undo | Keep repair on Stack; no loss or duplicate | Queue stayed `100/100`; Stack stayed `1/100`; no `Reopened Repair` | PASS |
| TC-13 | Circular Queue wrap | Fill 0–99, dequeue 0, enqueue 1000, remove 50, drain | Reuse released slot and preserve FIFO | Drain order=`1–49`, `51–99`, `1000`; Queue ended empty and reusable | PASS |

## Main Demo Final State

After `Tests/test_inputs.txt`:

```text
Total Poles in Inventory : 3
BST Indexed IDs          : 3
Waiting in Queue         : 1/100
Repairs in Stack         : 0/100
```
