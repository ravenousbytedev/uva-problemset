#include <array>
#include <ios>
#include <iostream>

constexpr unsigned int code_size_max = 5;

bool is_possible(
    const std::array<unsigned char, code_size_max> &valid_guess,
    const std::array<unsigned char, code_size_max> &code,
    unsigned int code_size,
    unsigned int cccp_count,
    unsigned int ccwp_count,
    std::array<unsigned int, 10> counter
) {
    for (unsigned int i = 0; i < code_size; ++i) {
        if (valid_guess[i] == code[i]) {
            if (cccp_count-- == 0) {
                return false;
            }
            --counter[code[i]];
        }
    }
    for (unsigned int i = 0; i < code_size; ++i) {
        if (valid_guess[i] != code[i] && counter[code[i]] > 0) {
            if (ccwp_count-- == 0) {
                return false;
            }
            --counter[code[i]];
        }
    }
    return cccp_count == 0 && ccwp_count == 0;
}

unsigned int solve(
    const std::array<unsigned char, code_size_max> &valid_guess,
    unsigned int code_size,
    unsigned int cccp_count,
    unsigned int ccwp_count,
    const std::array<unsigned int, 10> &counter
) {
    std::array<unsigned char, code_size_max> code;
    code.fill(1);
    code[0] = 0;
    unsigned int possible_code_count = 0;
    while (true) {
        ++code[0];
        for (unsigned int i = 0; i < code_size - 1; ++i) {
            if (code[i] == 10) {
                code[i] = 1;
                ++code[i + 1];
            }
        }
        if (code[code_size - 1] == 10) {
            break;
        }
        if (
            is_possible(
                valid_guess,
                code,
                code_size,
                cccp_count,
                ccwp_count,
                counter
            )
        ) {
            ++possible_code_count;
        }
    }
    return possible_code_count;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    unsigned int n;
    std::cin >> n;
    std::array<unsigned char, code_size_max> valid_guess;
    unsigned int code_size;
    char ch;
    unsigned int cccp_count, ccwp_count;
    std::array<unsigned int, 10> counter;
    while (n-- > 0) {
        std::cin >> std::ws;
        code_size = 0;
        counter.fill(0);
        while (std::cin.get(ch), ch != ' ') {
            valid_guess[code_size++] = ch - '0';
            ++counter[ch - '0'];
        }
        std::cin >> cccp_count >> ccwp_count;
        std::cout
            << solve(
                valid_guess,
                code_size,
                cccp_count,
                ccwp_count,
                counter
            )
            << '\n';
    }
    return 0;
}
