#include <fstream>
#include <string>
#include <iostream>

int dial(const std::string filename, const int start_number) {
    std::ifstream file(filename);
    std::string line;
    int number = start_number;
    int result = 0;

    while (std:: getline(file, line)) {
        char direction = line[0];
        int current_line_number = std::stoi(line.substr(1, line.size()));
        int new_number = direction == 'R' ? number + current_line_number : number - current_line_number;
        int result_change = 0;
        if (new_number == 0) {
            result_change = 1;
        } else if (new_number < 0) {
            result_change = - new_number / 100;
            if (number > 0) {
                result_change += 1;
            }
            new_number = new_number % 100;
            if (new_number < 0) {
                new_number += 100;
            }
        } else if (new_number >= 100) {
            result_change = new_number / 100;
            new_number = new_number % 100;
        }
        std::cout << "The dial is rotated " << line << " to point at " << new_number;
        if (result_change > 0) {
            std::cout << "; during this rotation, it points at 0 " << result_change << " times.\n";
        } else {
            std::cout << ".\n";
        }
        number = new_number;
        result += result_change;
    }

    file.close();
    return result;
}

int main(int argc, char *argv[]) {
    int result = dial("input.txt", 50);
    std::cout << "The result is " << result <<".\n";
}
