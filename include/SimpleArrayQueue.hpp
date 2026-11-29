#pragma once
#include <cstddef>
#include <stdexcept>
#include <vector>

template <typename T>
class SimpleArrayQueue {
public:
    explicit SimpleArrayQueue(std::size_t capacity) : limit(capacity) {
        items.reserve(capacity);
    }

    void push(const T& value) {
        if (size() == limit) throw std::overflow_error("Fila cheia");
        items.push_back(value);
    }

    T pop() {
        T value = peek();
        items.erase(items.begin()); // Desloca os elementos restantes.
        return value;
    }

    const T& peek() const {
        if (isEmpty()) throw std::underflow_error("Fila vazia");
        return items.front();
    }

    bool isEmpty() const { return items.empty(); }
    std::size_t size() const { return items.size(); }

private:
    std::size_t limit;
    std::vector<T> items; // O vetor gerencia a memória e copia seus elementos.
};
