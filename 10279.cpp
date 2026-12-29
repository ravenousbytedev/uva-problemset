#include <array>
#include <bitset>
#include <ios>
#include <iostream>

constexpr unsigned int n_max = 10;

struct DirectionDt {
    int di, dj;
};

constexpr std::array<DirectionDt, 8> direction_dts { {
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
    std::array<std::bitset<n_max>, n_max> mined, touched;
    bool mine_touched;
    unsigned int adj_mine_count;
    while (test_case_count > 0) {
        std::cin >> n >> std::ws;
        for (unsigned int i = 0; i < n; ++i) {
            for (unsigned int j = 0; j < n; ++j) {
                if (std::cin.get() == '*') {
                    mined[i][j] = true;
                }
            }
            std::cin.get();
        }
        mine_touched = false;
        for (unsigned int i = 0; i < n; ++i) {
            for (unsigned int j = 0; j < n; ++j) {
                if (std::cin.get() == 'x') {
                    touched[i][j] = true;
                    if (mined[i][j]) {
                        mine_touched = true;
                    }
                }
            }
            std::cin.get();
        }
        for (unsigned int i = 0; i < n; ++i) {
            for (unsigned int j = 0; j < n; ++j) {
                if (mined[i][j] && mine_touched) {
                    std::cout << '*';
                    continue;
                } else if (!touched[i][j]) {
                    std::cout << '.';
                    continue;
                }
                adj_mine_count = 0;
                for (const DirectionDt &direction_dt : direction_dts) {
                    if (
                        i + direction_dt.di < n &&
                        j + direction_dt.dj < n &&
                        mined[i + direction_dt.di][j + direction_dt.dj]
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
        mined.fill({});
        touched.fill({});
    }
    return 0;
}
