#pragma once
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <vector>

template <typename T>
class CircularArrayQueue {
public:
    explicit CircularArrayQueue(std::size_t capacity = 8, bool grow = true)
        : slots(capacity), canGrow(grow) {
        if (capacity == 0) throw std::invalid_argument("Capacidade deve ser positiva");
    }

    void push(const T& value) {
        // Copie antes de crescer, pois value pode ser uma referência a peek().
        if (isFull()) {
            if (!canGrow) throw std::overflow_error("Fila cheia");
            T copy = value;
            grow();
            slots[rear].emplace(copy);
        } else {
            slots[rear].emplace(value);
        }
        rear = (rear + 1) % capacity();
        ++count;
    }

    T pop() {
        T value = peek();
        slots[front].reset();
        front = (front + 1) % capacity();
        --count;
        return value;
    }

    const T& peek() const {
        if (isEmpty()) throw std::underflow_error("Fila vazia");
        return *slots[front];
    }

    const T& back() const {
        if (isEmpty()) throw std::underflow_error("Fila vazia");
        const auto last = rear == 0 ? capacity() - 1 : rear - 1;
        return *slots[last];
    }

    bool isEmpty() const { return count == 0; }
    bool isFull() const { return count == capacity(); }
    std::size_t size() const { return count; }
    std::size_t capacity() const { return slots.size(); }

private:
    void grow() {
        const auto oldCapacity = capacity();
        if (oldCapacity > slots.max_size() / 2) {
            throw std::length_error("Capacidade máxima excedida");
        }
        std::vector<std::optional<T>> expanded(oldCapacity * 2);
        // Percorre a fila em ordem FIFO mesmo quando o vetor deu a volta.
        for (std::size_t i = 0; i < count; ++i) {
            expanded[i].emplace(*slots[(front + i) % oldCapacity]);
        }
        slots.swap(expanded);
        front = 0;
        rear = count;
    }

    std::vector<std::optional<T>> slots;
    bool canGrow;
    std::size_t front = 0;
    std::size_t rear = 0; // Próxima posição de escrita.
    std::size_t count = 0;
};
