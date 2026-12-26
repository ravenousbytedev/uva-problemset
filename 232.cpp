#include <array>
#include <iomanip>
#include <ios>
#include <iostream>
#include <vector>

constexpr unsigned int rc_max = 10;

struct DefinitionPosition {
    unsigned int i, j;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    unsigned int r, c;
    std::array<std::array<char, rc_max>, rc_max> puzzle_solution;
    std::vector<DefinitionPosition> definition_poss;
    definition_poss.reserve(rc_max * rc_max / 2);
    unsigned int puzzle = 0;
    while (std::cin >> r, r != 0) {
        std::cin >> c >> std::ws;
        for (unsigned int i = 0; i < r; ++i) {
            for (unsigned int j = 0; j < c; ++j) {
                std::cin.get(puzzle_solution[i][j]);
                if (
                    puzzle_solution[i][j] != '*' &&
                    (
                        i == 0 ||
                        puzzle_solution[i - 1][j] == '*' ||
                        j == 0 ||
                        puzzle_solution[i][j - 1] == '*'
                    )
                ) {
                    definition_poss.push_back({ .i = i, .j = j });
                }
            }
            std::cin.get();
        }
        if (puzzle > 0) {
            std::cout << '\n';
        }
        std::cout << "puzzle #" << ++puzzle << ":\nAcross\n";
        for (unsigned int k = 0; k < definition_poss.size(); ++k) {
            if (
                definition_poss[k].j != 0 &&
                puzzle_solution[definition_poss[k].i][definition_poss[k].j - 1] != '*'
            ) {
                continue;
            }
            std::cout << ' ' << std::setw(2) << k + 1 << '.';
            for (unsigned int j = definition_poss[k].j; j < c; ++j) {
                if (puzzle_solution[definition_poss[k].i][j] == '*') {
                    break;
                }
                std::cout << puzzle_solution[definition_poss[k].i][j];
            }
            std::cout << '\n';
        }
        std::cout << "Down\n";
        for (unsigned int k = 0; k < definition_poss.size(); ++k) {
            if (
                definition_poss[k].i != 0 &&
                puzzle_solution[definition_poss[k].i - 1][definition_poss[k].j] != '*'
            ) {
                continue;
            }
            std::cout << ' ' << std::setw(2) << k + 1 << '.';
            for (unsigned int i = definition_poss[k].i; i < r; ++i) {
                if (puzzle_solution[i][definition_poss[k].j] == '*') {
                    break;
                }
                std::cout << puzzle_solution[i][definition_poss[k].j];
            }
            std::cout << '\n';
        }
        definition_poss.clear();
    }
    return 0;
}
