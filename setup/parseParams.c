#include "parseParams.h"

#include <unistd.h>

int parseParams(int argc, char* argv[], Params* params) {
    params->serverJSON = "speedtest_server_list.json";
    params->fetchLocation = 0;
    params->fetchServer = 0;
    params->serverURL = NULL;
    params->fetchBestServer = 0;
    params->fetchSpeed = 0;

    int opt;
    while ((opt = getopt(argc, argv, "ls:btv")) != -1) {
        switch (opt) {
            case 'l':
                params->fetchLocation = 1;
                break;
            case 's':
                params->fetchServer = 1;
                params->serverURL = optarg;
                break;
            case 'b':
                params->fetchBestServer = 1;
                break;
            case 't':
                params->fetchSpeed = 1;
                break;
            case 'v':
                params->fetchLocation = 1;
                params->fetchBestServer = 1;
                params->fetchSpeed = 1;
                break;
            default:
                return 0;
        }
    }

    if (optind < argc) {
        params->serverJSON = argv[optind];
    }

    return 1;
}
