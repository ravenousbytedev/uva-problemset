#include <array>
#include <bitset>
#include <ios>
#include <iostream>

constexpr unsigned int nm_max = 100;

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
    unsigned int field_no = 0, n, m;
    std::array<std::bitset<nm_max>, nm_max> field;
    unsigned int adj_mine_count;
    while (std::cin >> n >> m, n != 0) {
        std::cin >> std::ws;
        for (unsigned int i = 0; i < n; ++i) {
            for (unsigned int j = 0; j < m; ++j) {
                if (std::cin.get() == '*') {
                    field[i][j] = true;
                }
            }
            std::cin.get();
        }
        if (field_no > 0) {
            std::cout << '\n';
        }
        std::cout << "Field #" << ++field_no << ":\n";
        for (unsigned int i = 0; i < n; ++i) {
            for (unsigned int j = 0; j < m; ++j) {
                if (field[i][j]) {
                    std::cout << '*';
                    continue;
                }
                adj_mine_count = 0;
                for (const Direction &direction : directions) {
                    if (
                        i + direction.di < n &&
                        j + direction.dj < m &&
                        field[i + direction.di][j + direction.dj]
                    ) {
                        ++adj_mine_count;
                    }
                }
                std::cout << adj_mine_count;
            }
            std::cout << '\n';
        }
        field.fill({});
    }
    return 0;
}
