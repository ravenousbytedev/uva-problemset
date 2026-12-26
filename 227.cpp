#include <array>
#include <ios>
#include <iostream>
#include <utility>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::array<std::array<char, 5>, 5> frame;
    char move;
    unsigned int empty_i, empty_j;
    bool has_final_config;
    const auto exec_move = [&](int di, int dj) -> void {
        if (empty_i + di >= 5 || empty_j + dj >= 5) {
            has_final_config = false;
            return;
        }
        std::swap(frame[empty_i][empty_j], frame[empty_i + di][empty_j + dj]);
        empty_i += di;
        empty_j += dj;
    };
    unsigned int puzzle = 0;
    while (std::cin.get(frame[0][0]), frame[0][0] != 'Z') {
        if (frame[0][0] == ' ') {
            empty_i = 0;
            empty_j = 0;
        }
        for (unsigned int i = 0; i < 5; ++i) {
            for (unsigned int j = i == 0 ? 1 : 0; j < 5; ++j) {
                std::cin.get(frame[i][j]);
                if (frame[i][j] == ' ') {
                    empty_i = i;
                    empty_j = j;
                }
            }
            std::cin.get();
        }
        has_final_config = true;
        while (std::cin.get(move), move != '0') {
            if (!has_final_config) {
                continue;
            }
            switch (move) {
            case 'A':
                exec_move(-1, 0);
                break;
            case 'B':
                exec_move(1, 0);
                break;
            case 'L':
                exec_move(0, -1);
                break;
            case 'R':
                exec_move(0, 1);
            }
        }
        std::cin.get();
        if (puzzle > 0) {
            std::cout << '\n';
        }
        std::cout << "Puzzle #" << ++puzzle << ":\n";
        if (!has_final_config) {
            std::cout << "This puzzle has no final configuration.\n";
            continue;
        }
        for (unsigned int i = 0; i < 5; ++i) {
            std::cout << frame[i][0];
            for (unsigned int j = 1; j < 5; ++j) {
                std::cout << ' ' << frame[i][j];
            }
            std::cout << '\n';
        }
    }
    return 0;
}
