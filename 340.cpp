#include <array>
#include <ios>
#include <iostream>

constexpr unsigned int n_max = 1000, sgi_max = 10;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    unsigned int game = 0, n;
    std::array<unsigned int, n_max> s, g;
    std::array<unsigned int, sgi_max> counter, subcounter;
    unsigned int strong_match_count, weak_match_count;
    while (std::cin >> n, n != 0) {
        counter.fill(0);
        for (unsigned int i = 0; i < n; ++i) {
            std::cin >> s[i];
            ++counter[s[i]];
        }
        std::cout << "Game " << ++game << ":\n";
        while (true) {
            subcounter = counter;
            strong_match_count = 0;
            weak_match_count = 0;
            for (unsigned int i = 0; i < n; ++i) {
                std::cin >> g[i];
                if (s[i] == g[i]) {
                    --subcounter[g[i]];
                    ++strong_match_count;
                }
            }
            if (g[0] == 0) {
                break;
            }
            for (unsigned int i = 0; i < n; ++i) {
                if (s[i] != g[i] && subcounter[g[i]] > 0) {
                    --subcounter[g[i]];
                    ++weak_match_count;
                }
            }
            std::cout
                << "    ("
                << strong_match_count
                << ','
                << weak_match_count
                << ")\n";
        }
    }
    return 0;
}
