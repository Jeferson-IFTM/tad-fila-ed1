#include "CircularArrayQueue.hpp"
#include <iostream>

class Solution {
public:
    int findTheWinner(int n, int k) {
        CircularArrayQueue<int> players(n, false);
        for (int player = 1; player <= n; ++player) players.push(player);

        while (players.size() > 1) {
            const auto rotations = static_cast<std::size_t>(k - 1) % players.size();
            for (std::size_t i = 0; i < rotations; ++i) {
                players.push(players.pop());
            }
            players.pop();
        }
        return players.peek();
    }
};

int main() {
    int n, k;
    while (std::cin >> n >> k) {
        if (n <= 0 || k <= 0) return 1;
        std::cout << Solution{}.findTheWinner(n, k) << '\n';
    }
}
