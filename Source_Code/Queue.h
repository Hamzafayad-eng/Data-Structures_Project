#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
#include <string>

// Circular Array-based Queue (Lab 3 style) for waiting broken lights (FIFO)
class RepairQueue {
private:
    int poleIDs[100];
    std::string issues[100];
    int frontIndex;
    int rearIndex;
    int itemCount;

public:
    RepairQueue() {
        frontIndex = -1;
        rearIndex = -1;
        itemCount = 0;
    }

    bool isEmpty() const {
        return itemCount == 0;
    }

    bool isFull() const {
        return itemCount == 100;
    }

    int size() const {
        return itemCount;
    }

    bool contains(int id) const {
        for (int i = 0; i < itemCount; i++) {
            int idx = (frontIndex + i) % 100;
            if (poleIDs[idx] == id) return true;
        }
        return false;
    }

    void enqueue(int id, std::string issue) {
        if (isFull()) {
            std::cout << "Queue Overflow! Repair queue is full.\n";
            return;
        }
        if (isEmpty()) {
            frontIndex = 0;
            rearIndex = 0;
        } else {
            rearIndex = (rearIndex + 1) % 100;
        }
        poleIDs[rearIndex] = id;
        issues[rearIndex] = issue;
        itemCount++;
    }

    int dequeue() {
        if (isEmpty()) {
            std::cout << "Queue Underflow! Repair queue is empty.\n";
            return -1;
        }
        int id = poleIDs[frontIndex];
        itemCount--;
        if (isEmpty()) {
            frontIndex = -1;
            rearIndex = -1;
        } else {
            frontIndex = (frontIndex + 1) % 100;
        }
        return id;
    }

    int front() const {
        if (isEmpty()) return -1;
        return poleIDs[frontIndex];
    }

    // Lab 3 getrear operation: inspect the newest waiting fault.
    int getRear() const {
        if (isEmpty()) return -1;
        return poleIDs[rearIndex];
    }

    // Remove a deleted pole while preserving exact FIFO order
    void remove(int id) {
        int n = itemCount;
        for (int i = 0; i < n; i++) {
            std::string currIssue = issues[frontIndex];
            int currId = dequeue();
            if (currId != id) {
                enqueue(currId, currIssue);
            }
        }
    }

    void display() const {
        if (isEmpty()) {
            std::cout << "Queue is empty (No broken lights waiting).\n";
            return;
        }
        std::cout << "--- Waiting Lights Queue (FIFO | Size: " << size() << "/100) ---\n";
        for (int i = 0; i < itemCount; i++) {
            int idx = (frontIndex + i) % 100;
            std::cout << "Pole #" << poleIDs[idx] << " | Issue: " << issues[idx] << "\n";
        }
    }
};

#endif
