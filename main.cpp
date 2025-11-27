#include <iostream>
#include <array>
#include <string>
#include <set>
#include <fstream>
#define FILE_NAME "./results.txt"

using std::cout, std::cin, std::endl;

int hash(std::string);

int main() {

    std::ofstream out;
    std::array<int, 3000> data{};
    std::set<std::string> initial_keys;
    std::string letters = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    std::string numbers = "123456789";
    int end_l = static_cast<int>(letters.size());
    int end_n = static_cast<int>(numbers.size());

    while (initial_keys.size() < 3000) {
        std::string result;
        result += numbers[rand() % end_n];
        result += numbers[rand() % end_n];
        result += letters[rand() % end_l];
        result += letters[rand() % end_l];
        result += numbers[rand() % end_n];
        result += numbers[rand() % end_n];

        initial_keys.insert(result);
    }

    cout << "Количество ключей: " << initial_keys.size() << endl;

    out.open(FILE_NAME);
    if (out.is_open()) {
        for (std::string s : initial_keys) {
            out << hash(s) << endl;
        }

    }
    out.close();
}

int hash(std::string key) {
    return (static_cast<int>(key[0]) + static_cast<int>(key[1]) + static_cast<int>(key[2]) + static_cast<int>(key[3]) +
           static_cast<int>(key[4]) + static_cast<int>(key[5]) - 322) * 34;
}
