#include <iostream>
#include <string>

#include "Streetlight.h"
#include "LinkedList.h"
#include "BST.h"
#include "Queue.h"
#include "Stack.h"

using namespace std;

int readInt() {
    int x;
    while (!(cin >> x)) {
        if (cin.eof()) return 0;
        cout << "Invalid input. Enter a number: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }
    return x;
}

string readString() {
    string s;
    getline(cin >> ws, s);
    if (s.empty()) return "Unknown";
    return s;
}

int main() {
    StreetlightList inventory;
    PoleBST bst;
    RepairQueue queue;
    RepairStack stack;

    int choice, id;
    string street, issue, tech;

    do {
        cout << "\n============================================\n";
        cout << "      STREETLIGHT REPAIR DESK (CS212)       \n";
        cout << "============================================\n";
        cout << "1.  Add New Pole\n";
        cout << "2.  Delete Pole\n";
        cout << "3.  Update Street Name\n";
        cout << "4.  Display Inventory (Linked List)\n";
        cout << "5.  Search Pole (BST)\n";
        cout << "6.  BST Traversals (Inorder, Preorder, Postorder)\n";
        cout << "7.  Report Broken Light (Enqueue)\n";
        cout << "8.  Repair Next Light (Dequeue -> Push to Stack)\n";
        cout << "9.  View Queue and Stack\n";
        cout << "10. Undo Last Repair (Pop -> Re-enqueue)\n";
        cout << "11. Sort Inventory by Street (Bubble Sort)\n";
        cout << "12. Display System Status\n";
        cout << "13. Load Sample Data\n";
        cout << "0.  Exit\n";
        cout << "Enter your choice: ";
        choice = readInt();

        switch (choice) {
            case 1: {
                cout << "Enter Pole ID: ";
                id = readInt();
                if (id <= 0) {
                    cout << "ID must be greater than 0.\n";
                } else if (bst.search(id)) {
                    cout << "Pole ID already exists! Duplicate rejected.\n";
                } else {
                    cout << "Enter Street Name: ";
                    street = readString();
                    inventory.insert(id, street, "Working");
                    bst.insert(id);
                    cout << "Pole #" << id << " added successfully.\n";
                }
                break;
            }

            case 2: {
                cout << "Enter Pole ID to delete: ";
                id = readInt();
                if (!bst.search(id)) {
                    cout << "Pole ID not found!\n";
                } else {
                    inventory.remove(id);
                    bst.remove(id);
                    queue.remove(id);
                    stack.remove(id);
                    cout << "Pole #" << id << " deleted from system.\n";
                }
                break;
            }

            case 3: {
                cout << "Enter Pole ID to update: ";
                id = readInt();
                if (!bst.search(id)) {
                    cout << "Pole not found!\n";
                } else {
                    Streetlight* pole = inventory.search(id);
                    if (pole != NULL) {
                        cout << "Enter New Street Name: ";
                        pole->street = readString();
                        cout << "Street updated successfully.\n";
                    }
                }
                break;
            }

            case 4: {
                inventory.display();
                break;
            }

            case 5: {
                cout << "Enter Pole ID to search: ";
                id = readInt();
                if (bst.search(id)) {
                    Streetlight* pole = inventory.search(id);
                    if (pole != NULL) {
                        cout << "Found in BST -> Pole #" << pole->id
                             << " | Street: " << pole->street
                             << " | Status: " << pole->status << "\n";
                    }
                } else {
                    cout << "Pole not found in BST.\n";
                }
                break;
            }

            case 6: {
                if (bst.isEmpty()) {
                    cout << "BST is empty.\n";
                } else {
                    cout << "Inorder (Sorted): "; bst.inorder();
                    cout << "Preorder:         "; bst.preorder();
                    cout << "Postorder:        "; bst.postorder();
                }
                break;
            }

            case 7: {
                cout << "Enter Broken Pole ID: ";
                id = readInt();
                if (!bst.search(id)) {
                    cout << "Pole not found in records!\n";
                } else if (queue.contains(id)) {
                    cout << "Pole is already in the repair queue!\n";
                } else if (queue.isFull()) {
                    cout << "Queue is full! Cannot add more broken lights.\n";
                } else {
                    Streetlight* pole = inventory.search(id);
                    if (pole != NULL) {
                        cout << "Enter Fault Issue: ";
                        issue = readString();
                        pole->status = "Broken";
                        queue.enqueue(id, issue);
                        cout << "Pole #" << id << " added to repair queue.\n";
                    }
                }
                break;
            }

            case 8: {
                if (queue.isEmpty()) {
                    cout << "No broken lights in queue.\n";
                } else if (stack.isFull()) {
                    cout << "Repair stack is full! Undo a repair before continuing.\n";
                } else {
                    int nextPole = queue.front();
                    cout << "Repairing Front Pole #" << nextPole << "\n";
                    cout << "Enter Technician Name: ";
                    tech = readString();
                    id = queue.dequeue();
                    Streetlight* pole = inventory.search(id);
                    if (pole != NULL) {
                        pole->status = "Working";
                    }
                    stack.push(id, tech);
                    cout << "Pole #" << id << " repaired and saved to stack.\n";
                }
                break;
            }

            case 9: {
                queue.display();
                if (!queue.isEmpty()) {
                    cout << "Next to Repair (Queue Front): Pole #" << queue.front() << "\n";
                    cout << "Last Waiting (Queue Rear)   : Pole #" << queue.getRear() << "\n";
                }
                cout << "\n";
                stack.display();
                if (!stack.isEmpty()) {
                    cout << "Last Repaired (Stack Top)   : Pole #" << stack.peek() << "\n";
                }
                break;
            }

            case 10: {
                if (stack.isEmpty()) {
                    cout << "No recent repairs to undo.\n";
                } else {
                    id = stack.peek();
                    Streetlight* pole = inventory.search(id);
                    if (pole == NULL) {
                        stack.pop();
                        cout << "Cannot undo: Pole #" << id << " was deleted from inventory.\n";
                    } else if (queue.contains(id)) {
                        stack.pop();
                        pole->status = "Broken";
                        cout << "Pole #" << id << " is already in the repair queue; duplicate avoided.\n";
                    } else if (queue.isFull()) {
                        cout << "Queue is full! Repair kept on stack; repair a waiting light first.\n";
                    } else {
                        stack.pop();
                        pole->status = "Broken";
                        queue.enqueue(id, "Reopened Repair");
                        cout << "Undo complete: Pole #" << id << " marked Broken and returned to queue.\n";
                    }
                }
                break;
            }

            case 11: {
                inventory.sortByStreet();
                break;
            }

            case 12: {
                cout << "--- System Status & Structure Sizes ---\n";
                cout << "Inventory (Linked List) : " << inventory.count()
                     << (inventory.isEmpty() ? " (Empty)" : " poles") << "\n";
                cout << "BST Index               : " << bst.count()
                     << (bst.isEmpty() ? " (Empty)" : " indexed IDs") << "\n";
                cout << "Waiting Queue (FIFO)    : " << queue.size() << "/100"
                     << " | Empty? " << (queue.isEmpty() ? "Yes" : "No")
                     << " | Full? " << (queue.isFull() ? "Yes" : "No") << "\n";
                cout << "Repairs Stack (LIFO)    : " << stack.size() << "/100"
                     << " | Empty? " << (stack.isEmpty() ? "Yes" : "No")
                     << " | Full? " << (stack.isFull() ? "Yes" : "No") << "\n";
                break;
            }

            case 13: {
                int neededBroken = (!bst.search(30) ? 1 : 0) + (!bst.search(70) ? 1 : 0);
                if (queue.size() + neededBroken > 100) {
                    cout << "Not enough space in queue to load sample broken poles!\n";
                    break;
                }

                int addedPoles = 0;
                int addedBroken = 0;

                if (!bst.search(50)) {
                    inventory.insert(50, "Tahrir Street", "Working");
                    bst.insert(50);
                    addedPoles++;
                }
                if (!bst.search(30)) {
                    inventory.insert(30, "Nile Avenue", "Broken");
                    bst.insert(30);
                    queue.enqueue(30, "Dead Bulb");
                    addedPoles++;
                    addedBroken++;
                }
                if (!bst.search(70)) {
                    inventory.insert(70, "Ramses Street", "Broken");
                    bst.insert(70);
                    queue.enqueue(70, "Wire Fault");
                    addedPoles++;
                    addedBroken++;
                }
                if (!bst.search(20)) {
                    inventory.insert(20, "Dokki Road", "Working");
                    bst.insert(20);
                    addedPoles++;
                }

                if (addedPoles == 0) {
                    cout << "Sample data is already loaded!\n";
                } else {
                    cout << "Sample data loaded (" << addedPoles << " poles added, "
                         << addedBroken << " broken in queue).\n";
                }
                break;
            }

            case 0: {
                cout << "Exiting. Goodbye!\n";
                break;
            }

            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 0);

    return 0;
}
