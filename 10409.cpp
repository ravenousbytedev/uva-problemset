#include <ios>
#include <iostream>
#include <string>

enum Face : unsigned int {
    FACE_T = 1,
    FACE_N,
    FACE_W,
    FACE_E,
    FACE_S,
    FACE_B
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    unsigned int command_count;
    std::string command_str;
    std::string die_faces;
    char die_top;
    unsigned int roll_face;
    while (std::cin >> command_count, command_count != 0) {
        die_faces = " 123456";
        while (command_count-- > 0) {
            std::cin >> command_str;
            switch (command_str.front()) {
            case 'n':
                roll_face = FACE_N;
                break;
            case 'e':
                roll_face = FACE_E;
                break;
            case 's':
                roll_face = FACE_S;
                break;
            case 'w':
                roll_face = FACE_W;
            }
            die_top = die_faces[FACE_T];
            die_faces[FACE_T] = die_faces[7 - roll_face];
            die_faces[7 - roll_face] = die_faces[FACE_B];
            die_faces[FACE_B] = die_faces[roll_face];
            die_faces[roll_face] = die_top;
        }
        std::cout << die_faces[FACE_T] << '\n';
    }
    return 0;
}
