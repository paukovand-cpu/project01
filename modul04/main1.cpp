#include <iostream>
#include <fstream>
#include <cstdlib>
#include <string>
#include <sys/inotify.h>
#include <unistd.h>

using namespace std;

int main(int argc, char* argv[]) {
    string watch_dir = "/home/p/projects/watch_dir";
    string log_path = "/home/p/projects/logs/daemon.log";

    int fd = inotify_init();
    int wd = inotify_add_watch(fd, watch_dir.c_str(), IN_MODIFY | IN_CREATE | IN_DELETE);

    while (true) {
        char buf[10000];
        int len = read(fd, buf, 10000);
        int idx = 0;

        while (idx < len) {
            struct inotify_event *ev = (struct inotify_event *)&buf[idx];

            if (ev->len > 0) {
                string fname = ev->name;
                ofstream log_out(log_path, ios::app);

                if (ev->mask & IN_CREATE) {
                    log_out << "---" << endl;
                    log_out << "Файл " << fname << " добавлен" << endl;
                } else if (ev->mask & IN_MODIFY) {
                    ifstream file_in(watch_dir + "/" + fname);
                    string text;
                    if (file_in.is_open()) {
                        text.assign((istreambuf_iterator<char>(file_in)), (istreambuf_iterator<char>()));
                        file_in.close();
                    }

                    log_out << "---" << endl;
                    log_out << "Файл " << fname << " изменился, его новое содержимое:" << endl;
                    log_out << text << endl;

                    if (!text.empty()) {
                        string cmd = "echo \"" + text + "\" | cowsay >> " + log_path;
                        system(cmd.c_str());
                    }
                } else if (ev->mask & IN_DELETE) {
                    log_out << "---" << endl;
                    log_out << "Файл " << fname << " удален" << endl;
                }

                log_out.close();
            }

            idx += sizeof(struct inotify_event) + ev->len;
        }
    }

    inotify_rm_watch(fd, wd);
    close(fd);
    return 0;
}
