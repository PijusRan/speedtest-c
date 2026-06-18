#include "stdlib.h"
#include "string.h"
#include <stdio.h>

char* DEFAULT_JSON_FILE = "speedtest_server_list.json";
int DEFAULT_SERVER_COUNT = -1; // all servers by default

int readN(int argc, char* argv[]) {
    if (argc > 2) {
        for (int i = 1; i < argc; i++) {
            if (strcmp(argv[i], "-n") == 0) {
                return atoi(argv[i + 1]);
            }
        }
    }
    return DEFAULT_SERVER_COUNT;
}

char* readFileName(int argc, char* argv[]) {
    if (argc > 1) {
        if (argv[1][0] == '-') {
            return DEFAULT_JSON_FILE;
        }
        return argv[1];
    }
    return DEFAULT_JSON_FILE;
}

char* readServer(int argc, char* argv[]) {
    if (argc > 2) {
        for (int i = 2; i < argc; i++) {
            if (strcmp(argv[i], "-s") == 0) {
                return argv[i + 1];
            }
        }
    }
    return NULL;
}
