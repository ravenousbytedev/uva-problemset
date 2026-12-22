#include <algorithm>
#include <ios>
#include <iostream>
#include <string>
#include <unordered_set>
#include <utility>

constexpr unsigned int n_max = 50;

class Pattern {
    unsigned int n;
    std::string flat;
public:
    explicit Pattern() :
        n { 0 },
        flat {}
    {
        flat.reserve((n + 1) * (n + 1));
    }
    void init(unsigned int new_n) {
        n = new_n;
        flat.assign((n + 1) * (n + 1), '-');
    }
    char &at(unsigned int x, unsigned int y) {
        return flat[y * (n + 1) + x];
    }
    void rotate() {
        for (unsigned int x = 1; x <= n; ++x) {
            for (unsigned int y = x + 1; y <= n; ++y) {
                std::swap(at(x, y), at(y, x));
            }
        }
        for (unsigned int x = 1; x <= n / 2; ++x) {
            for (unsigned int y = 1; y <= n; ++y) {
                std::swap(at(x, y), at(n + 1 - x, y));
            }
        }
    }
    const std::string &get() {
        return flat;
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    unsigned int n, x, y;
    Pattern pattern;
    std::unordered_set<std::string> seen;
    seen.reserve(8 * n_max);
    bool over;
    while (std::cin >> n, n != 0) {
        pattern.init(n);
        over = false;
        for (unsigned int move = 1; move <= 2 * n; ++move) {
            std::cin >> x >> y >> pattern.at(x, y);
            if (std::find(seen.begin(), seen.end(), pattern.get()) != seen.end()) {
                std::cout << "Player " << move % 2 + 1 << " wins on move " << move << '\n';
                over = true;
            }
            if (over) {
                continue;
            }
            for (unsigned int direction = 0; direction < 4; ++direction) {
                seen.insert(pattern.get());
                pattern.rotate();
            }
        }
        if (!over) {
            std::cout << "Draw\n";
        }
        seen.clear();
    }
    return 0;
}
