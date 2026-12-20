#include <iostream>
#include <cstdlib>

using namespace std;

int main(int argc, char* argv[]) {
    string line;
    bool first = true;
    int max_val = 0;

    while (true) {
        getline(cin, line);
        if (line == "")
            break;

        int a = atoi(line.c_str());

        if (first || a > max_val) {
            max_val = a;
            first = false;
        }
    }

    if (!first) {
        cout << "Максимальное число: " << max_val << endl;
    }

    return 0;
}
