#include <algorithm>
#include <array>
#include <ios>
#include <iostream>
#include <numeric>
#include <vector>

constexpr unsigned int a_max = 1000000;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    unsigned int test_case_count;
    std::cin >> test_case_count;
    unsigned int a, b, c;
    std::array<unsigned int, 101> snakes_and_ladders;
    unsigned int endpoint;
    std::vector<unsigned int> ps(a_max + 1);
    unsigned int n;
    bool is_game_over;
    unsigned int rolled_number;
    while (test_case_count-- > 0) {
        std::cin >> a >> b >> c;
        std::iota(
            snakes_and_ladders.begin() + 1,
            snakes_and_ladders.end(),
            1
        );
        while (b-- > 0) {
            std::cin >> endpoint >> snakes_and_ladders[endpoint];
        }
        std::fill(ps.begin() + 1, ps.begin() + a + 1, 1);
        n = 1;
        is_game_over = false;
        while (c-- > 0) {
            std::cin >> rolled_number;
            if (!is_game_over) {
                ps[n] += rolled_number;
                if (ps[n] < 100) {
                    ps[n] = snakes_and_ladders[ps[n]];
                }
                if (ps[n] >= 100) {
                    ps[n] = 100;
                    is_game_over = true;
                }
            }
            if (++n > a) {
                n = 1;
            }
        }
        for (n = 1; n <= a; ++n) {
            std::cout << "Position of player " << n << " is " << ps[n] << ".\n";
        }
    }
    return 0;
}
