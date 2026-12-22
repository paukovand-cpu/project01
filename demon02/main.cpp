#include <iostream>
#include <fstream>
#include <string>
#include <cstdio>
#include <sys/inotify.h>
#include <unistd.h>

using namespace std;

string get_cow(const string& msg) {
    string res;
    char tmp[256];
    FILE* f = popen(("/usr/games/cowsay \"" + msg + "\"").c_str(), "r");
    if (!f) return "";
    while (fgets(tmp, sizeof(tmp), f) != nullptr) {
        res += tmp;
    }
    pclose(f);
    return res;
}

int main() {
    const char* path = "file.txt";
    int inotify_fd = inotify_init();
    int watch_fd = inotify_add_watch(inotify_fd, path, IN_MODIFY);
    char data[4096];

    while (true) {
        int n = read(inotify_fd, data, sizeof(data));
        int offset = 0;
        while (offset < n) {
            auto* ev = (struct inotify_event*)&data[offset];
            if ((ev->mask & IN_MODIFY) && ev->wd == watch_fd) {
                ifstream fin(path);
                string content((istreambuf_iterator<char>(fin)), istreambuf_iterator<char>());
                fin.close();

                if (!content.empty()) {
                    inotify_rm_watch(inotify_fd, watch_fd);
                    string art = get_cow(content);
                    ofstream fout(path);
                    fout << art;
                    fout.close();
                    watch_fd = inotify_add_watch(inotify_fd, path, IN_MODIFY);
                }
            }
            offset += sizeof(struct inotify_event) + ev->len;
        }
    }
    close(inotify_fd);
    return 0;
}

