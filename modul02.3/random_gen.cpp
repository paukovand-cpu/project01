#include <iostream>
#include <cstdlib>
#include <ctime>
#include "CLI11.hpp"

using namespace std;

int main(int argc, char* argv[]) {
    CLI::App app{"Генератор случайных чисел"};

    int min_val = 0;
    int max_val = 100;
    int count = 1;

    app.add_option("--min", min_val, "Минимальный возможный элемент")->required();
    app.add_option("--max", max_val, "Максимальный возможный элемент")->required();
    app.add_option("-c,--count", count, "Количество элементов")->required();

    CLI11_PARSE(app, argc, argv);

    srand(time(nullptr));

    for (int i = 0; i < count; i++) {
        int num = min_val + rand() % (max_val - min_val + 1);
        cout << num << endl;
    }

    return 0;
}
