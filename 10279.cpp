#include <array>
#include <bitset>
#include <ios>
#include <iostream>

constexpr unsigned int n_max = 10;

struct Direction {
    int di, dj;
};

constexpr std::array<Direction, 8> directions { {
    { .di = -1, .dj = -1 },
    { .di = -1, .dj =  0 },
    { .di = -1, .dj =  1 },
    { .di =  0, .dj = -1 },
    { .di =  0, .dj =  1 },
    { .di =  1, .dj = -1 },
    { .di =  1, .dj =  0 },
    { .di =  1, .dj =  1 }
} };

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    unsigned int test_case_count;
    std::cin >> test_case_count;
    unsigned int n;
    std::array<std::bitset<n_max>, n_max> field, touched;
    bool mine_touched;
    unsigned int adj_mine_count;
    while (test_case_count > 0) {
        std::cin >> n >> std::ws;
        for (unsigned int i = 0; i < n; ++i) {
            for (unsigned int j = 0; j < n; ++j) {
                if (std::cin.get() == '*') {
                    field[i][j] = true;
                }
            }
            std::cin.get();
        }
        mine_touched = false;
        for (unsigned int i = 0; i < n; ++i) {
            for (unsigned int j = 0; j < n; ++j) {
                if (std::cin.get() == 'x') {
                    touched[i][j] = true;
                    if (field[i][j]) {
                        mine_touched = true;
                    }
                }
            }
            std::cin.get();
        }
        for (unsigned int i = 0; i < n; ++i) {
            for (unsigned int j = 0; j < n; ++j) {
                if (field[i][j] && mine_touched) {
                    std::cout << '*';
                    continue;
                } else if (!touched[i][j]) {
                    std::cout << '.';
                    continue;
                }
                adj_mine_count = 0;
                for (const Direction &direction : directions) {
                    if (
                        i + direction.di < n &&
                        j + direction.dj < n &&
                        field[i + direction.di][j + direction.dj]
                    ) {
                        ++adj_mine_count;
                    }
                }
                std::cout << adj_mine_count;
            }
            std::cout << '\n';
        }
        if (--test_case_count > 0) {
            std::cout << '\n';
        }
        field.fill({});
        touched.fill({});
    }
    return 0;
}
