#include "CircularArrayQueue.hpp"
#include <iostream>

class RecentCounter {
public:
    int ping(int t) {
        while (!calls.isEmpty() && calls.peek() < t - 3000) {
            calls.pop();
        }
        calls.push(t);
        return static_cast<int>(calls.size());
    }

private:
    CircularArrayQueue<int> calls;
};

int main() {
    RecentCounter counter;
    int time;
    while (std::cin >> time) std::cout << counter.ping(time) << '\n';
}
