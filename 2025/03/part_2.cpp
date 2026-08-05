#include <fstream>
#include <string>
#include <iostream>

class Battery {
public:
    std::string label;
    int voltage;

    Battery(const std::string& l) : label(l) {
        calculate_voltage();
    }

private:
    void calculate_voltage() {
        voltage = 0;
        for (int i = 0; i < label.size() - 1; i++) {
            for (int j = i + 1; j < label.size(); j++) {
                std::string current_voltage;
                current_voltage += label[i];
                current_voltage += label[j];
                if (std::stoi(current_voltage) > voltage) {
                    voltage = std::stoi(current_voltage);
                }
            }
        }
    }
};


long process_file(const std::string filename) {
    std::ifstream file(filename);
    std::string line;
    std::vector<Battery> batteries;    

    while (std:: getline(file, line)) {
        batteries.push_back(Battery(line));
    }
    file.close();

    long result = 0;
    for (Battery battery : batteries) {
        result += battery.voltage;
    }

    return result;
}

int main(int argc, char *argv[]) {
    std::cout << "Total voltage is " << process_file("input_test.txt") << ".\n";
    std::cout << "Total voltage is " << process_file("input.txt") << "\n";
}
