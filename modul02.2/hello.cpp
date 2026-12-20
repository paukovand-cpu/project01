#include <iostream>
#include <ctime>
#include "CLI11.hpp"

using namespace std;

int main(int argc, char* argv[]) {
    CLI::App app{"Мое приложение"};

    string name = "странник";
    int birth_year = 2000;

    app.add_option("-n,--name", name, "Имя пользователя");
    app.add_option("-y,--year", birth_year, "Год рождения");

    CLI11_PARSE(app, argc, argv);

    time_t now = time(nullptr);
    tm* local = localtime(&now);
    int age = (local->tm_year + 1900) - birth_year;

    cout << "Привет, " << name << endl;
    cout << "ты родился в " << birth_year << " году" << endl;
    cout << "тебе " << age << " лет" << endl;

    return 0;
}
