#include <array>
#include <bitset>
#include <ios>
#include <iostream>

constexpr unsigned int n_max = 90, b_max = n_max + 1;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    unsigned int n, b;
    std::array<unsigned int, b_max> bb;
    std::bitset<n_max + 1> callable_numbers;
    while (std::cin >> n >> b, n != 0) {
        for (unsigned int i = 0; i < b; ++i) {
            std::cin >> bb[i];
            callable_numbers[bb[i]] = true;
            for (unsigned int j = 0; j < i; ++j) {
                callable_numbers[
                    bb[i] < bb[j] ? bb[j] - bb[i] : bb[i] - bb[j]
                ] = true;
            }
        }
        std::cout << (callable_numbers.count() == n + 1 ? "Y\n" : "N\n");
        callable_numbers.reset();
    }
    return 0;
}
