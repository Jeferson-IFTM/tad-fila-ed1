#include "SimpleArrayQueue.hpp"
#include "CircularArrayQueue.hpp"
#include "LinkedQueue.hpp"
#include <chrono>
#include <iostream>
#include <stdexcept>
#include <string_view>

void check(bool condition, const char* message) {
    if (!condition) throw std::logic_error(message);
}

template <typename Exception, typename Function>
void checkException(Function operation) {
    try {
        operation();
    } catch (const Exception&) {
        return;
    }
    throw std::logic_error("Exceção esperada não ocorreu");
}

template <typename Queue>
void checkFifo(Queue& queue) {
    checkException<std::underflow_error>([&] { queue.peek(); });
    checkException<std::underflow_error>([&] { queue.pop(); });
    queue.push(10);
    queue.push(20);
    check(queue.peek() == 10 && queue.size() == 2, "peek ou size incorreto");
    check(queue.pop() == 10, "Primeira remoção incorreta");
    check(queue.pop() == 20 && queue.isEmpty(), "Última remoção incorreta");
    queue.push(30);
    check(queue.pop() == 30, "Falha ao reutilizar fila vazia");
}

template <typename Queue>
void benchmark(const char* name, Queue& queue) {
    constexpr int count = 25000;
    const auto start = std::chrono::steady_clock::now();
    for (int i = 0; i < count; ++i) queue.push(i);
    long long sum = 0;
    while (!queue.isEmpty()) sum += queue.pop();
    check(sum == 1LL * count * (count - 1) / 2, "Soma incorreta");
    const auto elapsed = std::chrono::steady_clock::now() - start;
    std::cout << name << ": "
              << std::chrono::duration<double, std::milli>(elapsed).count() << " ms\n";
}

int main(int argc, char** argv) {
    try {
        SimpleArrayQueue<int> simple(2);
        CircularArrayQueue<int> fixed(2, false);
        CircularArrayQueue<int> growing(4);
        LinkedQueue<int> linked;
        checkFifo(simple);
        checkFifo(fixed);
        checkFifo(growing);
        checkFifo(linked);

        simple.push(1);
        simple.push(2);
        checkException<std::overflow_error>([&] { simple.push(3); });
        fixed.push(1);
        fixed.push(2);
        checkException<std::overflow_error>([&] { fixed.push(3); });
        check(fixed.pop() == 1, "Falha na fila fixa");
        fixed.push(3);
        check(fixed.back() == 3 && fixed.pop() == 2, "Falha na volta do índice");

        CircularArrayQueue<int> wrapped(4);
        for (int i = 1; i <= 4; ++i) wrapped.push(i);
        check(wrapped.pop() == 1 && wrapped.pop() == 2, "Preparação da volta falhou");
        wrapped.push(5);
        wrapped.push(6);
        wrapped.push(7);
        check(wrapped.capacity() == 8, "Capacidade não dobrou");
        for (int i = 3; i <= 7; ++i) check(wrapped.pop() == i, "Ordem após expansão incorreta");

        linked.push(8);
        linked.push(9);
        LinkedQueue<int> copied(linked);
        LinkedQueue<int> assigned;
        assigned.push(99);
        assigned = linked;
        linked.pop();
        check(copied.peek() == 8 && assigned.peek() == 8 && linked.peek() == 9,
              "As filas copiadas devem ter nós independentes");

        std::cout << "Testes das três filas passaram.\n";
        if (argc > 1 && std::string_view(argv[1]) == "--benchmark") {
            SimpleArrayQueue<int> a(25000);
            CircularArrayQueue<int> b;
            LinkedQueue<int> c;
            benchmark("Vetor simples", a);
            benchmark("Vetor circular", b);
            benchmark("Lista encadeada", c);
        }
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
