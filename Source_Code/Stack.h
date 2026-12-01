#ifndef STACK_H
#define STACK_H

#include <iostream>
#include <string>

// Array-based Stack (Lab 2 style) for recent completed repairs (LIFO)
class RepairStack {
private:
    int poleIDs[100];
    std::string techNames[100];
    int topIndex;

public:
    RepairStack() {
        topIndex = -1;
    }

    bool isEmpty() const {
        return topIndex == -1;
    }

    bool isFull() const {
        return topIndex == 99;
    }

    int size() const {
        return topIndex + 1;
    }

    void push(int id, std::string tech) {
        if (isFull()) {
            std::cout << "Stack Overflow! Repair history is full.\n";
            return;
        }
        topIndex++;
        poleIDs[topIndex] = id;
        techNames[topIndex] = tech;
    }

    int pop() {
        if (isEmpty()) {
            std::cout << "Stack Underflow! Repair history is empty.\n";
            return -1;
        }
        int id = poleIDs[topIndex];
        topIndex--;
        return id;
    }

    int peek() const {
        if (isEmpty()) return -1;
        return poleIDs[topIndex];
    }

    // Remove deleted pole records while keeping LIFO order
    void remove(int id) {
        int k = 0;
        for (int i = 0; i <= topIndex; i++) {
            if (poleIDs[i] != id) {
                poleIDs[k] = poleIDs[i];
                techNames[k] = techNames[i];
                k++;
            }
        }
        topIndex = k - 1;
    }

    void display() const {
        if (isEmpty()) {
            std::cout << "Stack is empty (No recent repairs).\n";
            return;
        }
        std::cout << "--- Recent Repairs Stack (LIFO | Size: " << size() << "/100) ---\n";
        for (int i = topIndex; i >= 0; i--) {
            std::cout << "Pole #" << poleIDs[i] << " | Tech: " << techNames[i] << "\n";
        }
    }
};

#endif
