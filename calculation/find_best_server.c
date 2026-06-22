#include "find_best_server.h"

#include <stdio.h>
#include <float.h>
#include <string.h>


int find_best_server(server_list servers, location *loc){
    int best_server = -1;
    double best_latency = 5000; // Timeout after 3s anyways

    for (int i = 0; i < servers.count; i++) {
        if (strcmp(servers.items[i].country, loc->country) == 0) {
            double latency = fetch_latency(servers.items[i].host);
            if ((latency < best_latency || best_latency == 5000) && latency != -1) {
                best_server = i;
                best_latency = latency;
            }
        }
    }

    return best_server;
}
