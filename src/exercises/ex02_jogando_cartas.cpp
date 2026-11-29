#include "CircularArrayQueue.hpp"
#include <iostream>

int main() {
    int n;
    while (std::cin >> n && n > 0) {
        CircularArrayQueue<int> cards(n, false);
        for (int card = 1; card <= n; ++card) cards.push(card);

        std::cout << "Discarded cards:";
        const char* separator = " ";
        while (cards.size() > 1) {
            std::cout << separator << cards.pop();
            separator = ", ";
            cards.push(cards.pop());
        }
        std::cout << "\nRemaining card: " << cards.peek() << '\n';
    }
}
