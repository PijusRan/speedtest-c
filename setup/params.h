#pragma once

typedef struct {
    // First param, default - speedtest_server_list.json
    char* serverJSON;

    // Whether to show location (-l)
    int fetchLocation;

    // Whether to fetch a specific server (-s)
    int fetchServer;
    char* serverURL;

    // Whether to show best server (-b)
    int fetchBestServer;

    // Whether to perform a speed test (-t)
    int fetchSpeed;
} Params;
