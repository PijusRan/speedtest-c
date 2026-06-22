#pragma once

typedef struct {
    // First param, default - speedtest_server_list.json
    char* server_json;

    // Whether to show location (-l)
    int fetch_location;

    // Whether to fetch a specific server (-s)
    int fetch_server;
    char* server_url;

    // Whether to show best server (-b)
    int fetch_best_server;

    // Whether to perform a speed test (-t)
    int fetch_speed;
} Params;
