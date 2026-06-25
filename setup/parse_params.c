#include "parse_params.h"

#include "print_help.h"

#include <unistd.h>

int parse_params(int argc, char* argv[], Params* params) {
    params->server_json = "speedtest_server_list.json";
    params->fetch_location = 0;
    params->fetch_server = 0;
    params->server_url = NULL;
    params->fetch_best_server = 0;
    params->fetch_speed = 0;

    int opt;
    while ((opt = getopt(argc, argv, "ls:btvh")) != -1) {
        switch (opt) {
            case 'l':
                params->fetch_location = 1;
                break;
            case 's':
                params->fetch_server = 1;
                params->server_url = optarg;
                break;
            case 'b':
                params->fetch_best_server = 1;
                break;
            case 't':
                params->fetch_speed = 1;
                break;
            case 'v':
                params->fetch_location = 1;
                params->fetch_best_server = 1;
                params->fetch_speed = 1;
                break;
            case 'h':
                print_help();
                return 0;
            default:
                return 0;
        }
    }

    return 1;
}
