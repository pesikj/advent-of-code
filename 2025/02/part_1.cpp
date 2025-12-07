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
        if (current.size() % 2 == 0) {
            std::string first_half = current.substr(0, current.size() / 2);
            std::string second_half = current.substr(current.size() / 2, current.size());
            if (first_half == second_half) {
                result.push_back(std::stol(current));
            }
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
    std::cout << read_ranges("input_test.txt") << "\n";
    std::cout << read_ranges("input.txt") << "\n";
}
