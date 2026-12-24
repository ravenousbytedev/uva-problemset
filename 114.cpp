#include <array>
#include <ios>
#include <iostream>

constexpr unsigned int mn_max = 50;

struct DirectionDt {
    int dx, dy;
};

constexpr std::array<DirectionDt, 4> direction_dts { {
    { .dx =  1, .dy =  0 },
    { .dx =  0, .dy =  1 },
    { .dx = -1, .dy =  0 },
    { .dx =  0, .dy = -1 }
} };

struct Position {
    bool is_bumper;
    long long value, cost;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    unsigned int m, n;
    std::cin >> m >> n;
    long long cost;
    std::cin >> cost;
    unsigned int p;
    std::cin >> p;
    unsigned int x, y;
    std::array<std::array<Position, mn_max + 1>, mn_max + 1> game {};
    while (p-- > 0) {
        std::cin >> x >> y;
        game[x][y].is_bumper = true;
        std::cin >> game[x][y].value >> game[x][y].cost;
    }
    unsigned int direction;
    long long lifetime;
    unsigned int xx, yy;
    long long pts, total_pts = 0;
    while (std::cin >> x >> y >> direction >> lifetime) {
        pts = 0;
        while (--lifetime > 0) {
            xx = x + direction_dts[direction].dx;
            yy = y + direction_dts[direction].dy;
            if (xx == 1 || xx == m || yy == 1 || yy == n) {
                lifetime -= cost;
                direction = (direction + 3) % 4;
            } else if (game[xx][yy].is_bumper) {
                pts += game[xx][yy].value;
                lifetime -= game[xx][yy].cost;
                direction = (direction + 3) % 4;
            } else {
                x = xx;
                y = yy;
            }
        }
        total_pts += pts;
        std::cout << pts << '\n';
    }
    std::cout << total_pts << '\n';
    return 0;
}
