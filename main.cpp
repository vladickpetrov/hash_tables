#include <iostream>
#include <string>
#include <set>
#include <map>
#include <fstream>
#define FILE_NAME "../results.txt"
#define TRIES_AMOUNT 10

using std::cout, std::cin, std::endl;

int hash(std::string);

int main() {
    std::ofstream out;
    std::set<std::string> initial_keys;
    std::set<int> final_set;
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
        cout << "Файл открыт" << endl;
        for (std::string s: initial_keys) {
            int indx = hash(s);

            int tries = TRIES_AMOUNT;

            if (final_set.contains(indx)) {
                for (int i = 1; final_set.contains(indx) && i <= tries; ++i) {
                    int now = i * i;
                    int past = (i - 1) * (i - 1);
                    indx = indx + now - past;
                }
            }

            out << indx << endl;
            final_set.insert(indx);
        }
    }
    out.close();
}

int hash(std::string key) {
    int indx = (static_cast<int>(key[0]) + static_cast<int>(key[1]) + static_cast<int>(key[2]) + static_cast<int>(key[
                    3]) +
                static_cast<int>(key[4]) + static_cast<int>(key[5]) - 322) * 34;
    return indx;
}
