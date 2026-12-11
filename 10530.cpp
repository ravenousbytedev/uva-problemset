#include <ios>
#include <iostream>
#include <string>
#include <vector>

struct Fail {
    unsigned int guess;
    bool is_too_high;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    unsigned int guess;
    std::string res;
    std::vector<Fail> fails;
    bool may_be_honest;
    while (std::cin >> guess, guess != 0) {
        std::cin >> res;
        if (res.front() == 'r') {
            std::cin >> res;
            may_be_honest = true;
            for (const Fail &fail : fails) {
                if (
                    fail.guess == guess ||
                    fail.guess > guess != fail.is_too_high
                ) {
                    may_be_honest = false;
                    break;
                }
            }
            if (may_be_honest) {
                std::cout << "Stan may be honest\n";
            } else {
                std::cout << "Stan is dishonest\n";
            }
            fails.clear();
            continue;
        }
        std::cin >> res;
        fails.push_back({ .guess = guess, .is_too_high = res.front() == 'h' });
    }
    return 0;
}
