#include "CircularArrayQueue.hpp"
#include <iostream>
#include <string>

class MyCircularQueue {
public:
    explicit MyCircularQueue(int k) : queue(k, false) {}

    bool enQueue(int value) {
        if (isFull()) return false;
        queue.push(value);
        return true;
    }

    bool deQueue() {
        if (isEmpty()) return false;
        queue.pop();
        return true;
    }

    int Front() const { return isEmpty() ? -1 : queue.peek(); }
    int Rear() const { return isEmpty() ? -1 : queue.back(); }
    bool isEmpty() const { return queue.isEmpty(); }
    bool isFull() const { return queue.isFull(); }

private:
    CircularArrayQueue<int> queue;
};

int main() {
    int capacity;
    if (!(std::cin >> capacity) || capacity <= 0) return 1;
    MyCircularQueue queue(capacity);
    std::cout << std::boolalpha;

    std::string command;
    while (std::cin >> command) {
        if (command == "enQueue") {
            int value;
            if (!(std::cin >> value)) return 1;
            std::cout << queue.enQueue(value) << '\n';
        } else if (command == "deQueue") {
            std::cout << queue.deQueue() << '\n';
        } else if (command == "Front") {
            std::cout << queue.Front() << '\n';
        } else if (command == "Rear") {
            std::cout << queue.Rear() << '\n';
        } else if (command == "isEmpty") {
            std::cout << queue.isEmpty() << '\n';
        } else if (command == "isFull") {
            std::cout << queue.isFull() << '\n';
        } else {
            std::cerr << "Comando desconhecido: " << command << '\n';
            return 1;
        }
    }
}
