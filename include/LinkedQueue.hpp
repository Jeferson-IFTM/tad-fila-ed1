#pragma once
#include <cstddef>
#include <stdexcept>
#include <utility>

template <typename T>
class LinkedQueue {
    struct Node {
        T value;
        Node* next;
    };

public:
    LinkedQueue() = default;

    LinkedQueue(const LinkedQueue& other) {
        // A fila temporária libera os nós já copiados se uma cópia falhar.
        LinkedQueue copy;
        for (auto* node = other.head; node; node = node->next) {
            copy.push(node->value);
        }
        swap(copy);
    }

    LinkedQueue& operator=(const LinkedQueue& other) {
        if (this != &other) {
            LinkedQueue copy(other);
            swap(copy);
        }
        return *this;
    }

    ~LinkedQueue() {
        while (head) removeHead();
    }

    void push(const T& value) {
        auto* node = new Node{value, nullptr};
        if (tail) {
            tail->next = node;
        } else {
            head = node; // Primeiro nó da fila.
        }
        tail = node;
        ++count;
    }

    T pop() {
        T value = peek();
        removeHead();
        return value;
    }

    const T& peek() const {
        if (isEmpty()) throw std::underflow_error("Fila vazia");
        return head->value;
    }

    bool isEmpty() const { return head == nullptr; }
    std::size_t size() const { return count; }

private:
    void removeHead() {
        auto* oldHead = head;
        head = head->next;
        if (head == nullptr) tail = nullptr;
        delete oldHead;
        --count;
    }

    void swap(LinkedQueue& other) noexcept {
        std::swap(head, other.head);
        std::swap(tail, other.tail);
        std::swap(count, other.count);
    }

    Node* head = nullptr;
    Node* tail = nullptr;
    std::size_t count = 0;
};
