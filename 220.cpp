#include <algorithm>
#include <array>
#include <iomanip>
#include <ios>
#include <iostream>

struct DirectionDt {
    int di, dj;
};

constexpr std::array<DirectionDt, 8> direction_dts { {
    { .di =  1, .dj = -1 },
    { .di =  1, .dj =  0 },
    { .di =  1, .dj =  1 },
    { .di =  0, .dj = -1 },
    { .di =  0, .dj =  1 },
    { .di = -1, .dj = -1 },
    { .di = -1, .dj =  0 },
    { .di = -1, .dj =  1 }
} };

std::array<unsigned int, 8> get_bracketed_disk_counts(
    unsigned int x,
    unsigned int y,
    const std::array<std::array<char, 9>, 9> &board,
    char player
) {
    std::array<unsigned int, 8> bracketed_disk_counts {};
    if (board[x][y] != '-') {
        return bracketed_disk_counts;
    }
    unsigned int i, j;
    for (unsigned int k = 0; k < 8; ++k) {
        bracketed_disk_counts[k] = 0;
        i = x;
        j = y;
        while (true) {
            i += direction_dts[k].di;
            j += direction_dts[k].dj;
            if (i == 0 || i == 9 || j == 0 || j == 9 || board[i][j] == '-') {
                bracketed_disk_counts[k] = 0;
                break;
            } else if (board[i][j] == player) {
                break;
            } else {
                ++bracketed_disk_counts[k];
            }
        }
    }
    return bracketed_disk_counts;
}

void move(
    unsigned int i,
    unsigned int j,
    std::array<std::array<char, 9>, 9> &board,
    char &player
) {
    std::array<unsigned int, 8> bracketed_disk_counts =
        get_bracketed_disk_counts(i, j, board, player);
    if (
        std::count(
            bracketed_disk_counts.begin(),
            bracketed_disk_counts.end(),
            0
        ) == 8
    ) {
        move(i, j, board, (player = player == 'B' ? 'W' : 'B'));
        return;
    }
    unsigned int x, y;
    for (unsigned int k = 0; k < 8; ++k) {
        if (bracketed_disk_counts[k] == 0) {
            continue;
        }
        x = i;
        y = j;
        for (unsigned int l = 0; l <= bracketed_disk_counts[k]; ++l) {
            board[x][y] = player;
            x += direction_dts[k].di;
            y += direction_dts[k].dj;
        }
    }
    player = player == 'B' ? 'W' : 'B';
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    unsigned int game_count;
    std::cin >> game_count >> std::ws;
    std::array<std::array<char, 9>, 9> board;
    unsigned int i, j;
    char player, command;
    bool has_legal_move;
    std::array<unsigned int, 8> bracketed_disk_counts;
    unsigned int xx, yy;
    while (game_count-- > 0) {
        for (i = 1; i <= 8; ++i) {
            for (j = 1; j <= 8; ++j) {
                std::cin.get(board[i][j]);
            }
            std::cin.get();
        }
        std::cin.get(player);
        while (std::cin.get(), std::cin.get(command), command != 'Q') {
            if (command == 'L') {
                has_legal_move = false;
                for (i = 1; i <= 8; ++i) {
                    for (j = 1; j <= 8; ++j) {
                        bracketed_disk_counts =
                            get_bracketed_disk_counts(i, j, board, player);
                        if (
                            std::count(
                                bracketed_disk_counts.begin(),
                                bracketed_disk_counts.end(),
                                0
                            ) < 8
                        ) {
                            if (has_legal_move) {
                                std::cout << ' ';
                            }
                            has_legal_move = true;
                            std::cout << '(' << i << ',' << j << ')';
                        }
                    }
                }
                if (!has_legal_move) {
                    std::cout << "No legal move.";
                }
            } else {
                i = std::cin.get() - '0';
                j = std::cin.get() - '0';
                move(i, j, board, player);
                xx = 0;
                yy = 0;
                for (i = 1; i <= 8; ++i) {
                    for (j = 1; j <= 8; ++j) {
                        if (board[i][j] == 'B') {
                            ++xx;
                        } else if (board[i][j] == 'W') {
                            ++yy;
                        }
                    }
                }
                std::cout
                    << "Black - "
                    << std::setw(2)
                    << xx
                    << " White - "
                    << std::setw(2)
                    << yy;
            }
            std::cout << '\n';
        }
        std::cin.get();
        for (i = 1; i <= 8; ++i) {
            for (j = 1; j <= 8; ++j) {
                std::cout << board[i][j];
            }
            std::cout << '\n';
        }
        if (game_count > 0) {
            std::cout << '\n';
        }
    }
    return 0;
}
