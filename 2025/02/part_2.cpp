#include <fstream>
#include <iostream>
#include <string>
#include <sstream>

std::vector<long> get_invalid(const std::string& range) {
    std::vector<long> result;

    const int sep = range.find("-");
    const long lowest = std::stol(range.substr(0, sep));
    const long highest = std::stol(range.substr(sep + 1, range.size()));
    for (long i = lowest; i <= highest; i++) {
        std::string current = std::to_string(i);
        bool valid = false;
        for (int current_part_size = 1; current_part_size <= current.size() / 2; current_part_size++) {
            std::string current_part = current.substr(0, current_part_size);
            if (current.size() % current_part_size != 0) {
                continue;
            }
            bool valid_part = true;
            for (int checked_part_start = current_part_size; checked_part_start + current_part_size <= current.size(); checked_part_start += current_part_size) {
                std::string checked_part = current.substr(checked_part_start, current_part_size);
                if (current_part != checked_part) {
                    valid_part = false;
                    break;
                }
            }
            if (valid_part) {
                valid = true;
                break;
            }
        }
        if (valid) {
            std::cout << "Invalid ID: " << current << "\n";
            result.push_back(std::stol(current));
        }
    }

    return result;
}

long read_ranges(const std::string& filename) {
    long result = 0;
    std::ifstream file(filename);

    std::string current = "";
    char ch;
    while (file.get(ch)) {
        if (ch == ',') {
            std::cout << "Processing range: " << current << "\n";
            std::vector<long> invalid = get_invalid(current);
            for (long item : invalid) {
                result += item;
            }
            current = "";
        } else {
            current += ch;
        }
    }
    return result;
}


int main(int argc, char *argv[]) {
    //get_invalid("2121212118-2121212124");
    std::cout << read_ranges("input_test.txt") << "\n";
    std::cout << read_ranges("input.txt") << "\n";
}
