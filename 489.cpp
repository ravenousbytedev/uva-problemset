#include <bitset>
#include <ios>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int round;
    char letter;
    std::bitset<26> remaining_letters, guessed_letters;
    unsigned int strokes;
    while (std::cin >> round, round != -1) {
        std::cin >> std::ws;
        while (std::cin.get(letter), letter != '\n') {
            remaining_letters[letter - 'a'] = true;
        }
        strokes = 0;
        while (std::cin.get(letter), letter != '\n') {
            if (!remaining_letters.any() || strokes >= 7) {
                continue;
            } else if (remaining_letters[letter - 'a']) {
                remaining_letters[letter - 'a'] = false;
            } else if (!guessed_letters[letter - 'a']) {
                guessed_letters[letter - 'a'] = true;
                ++strokes;
            }
        }
        std::cout << "Round " << round << '\n';
        if (!remaining_letters.any()) {
            std::cout << "You win.\n";
        } else if (strokes >= 7) {
            std::cout << "You lose.\n";
        } else {
            std::cout << "You chickened out.\n";
        }
        remaining_letters.reset();
        guessed_letters.reset();
    }
    return 0;
}
