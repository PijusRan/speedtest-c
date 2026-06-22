#include <stdlib.h>
#include <stdio.h>

#include "setup/parse_json.h"
#include "setup/parse_params.h"
#include "setup/server_list.h"

#include "fetching/fetch_location.h"
#include "calculation/find_best_server.h"

int main(int argc, char *argv[]) {
    Params params;
    if (!parse_params(argc, argv, &params)) {
        return EXIT_FAILURE;
    }

    // --- LOCATION ----
    location loc;
    if (fetch_location(&loc) != 0) {
        fprintf(stderr, "Failed to get location.\n");
        return EXIT_FAILURE;
    }
    else if (params.fetch_location) {
        printf("Location: %s, %s, %s\n", loc.city, loc.region, loc.country);
    }

    // --- SERVER ARRAY ---
    printf("Parsing JSON: %s\n", params.server_json);

    server_list serverList = parse_json(params.server_json);
    if (serverList.count == 0) {
        fprintf(stderr, "Failed to get servers.\n");
        return EXIT_FAILURE;
    }
    else if (params.fetch_best_server || params.fetch_speed) {
        printf("Fetched %d servers from %s\n", serverList.count, params.server_json);
    }

    // --- BEST SERVER ---
    printf("Finding best server...\n");

    int bestServer = find_best_server(serverList, &loc);
    if (bestServer == -1) {
        fprintf(stderr, "Failed to find best server.\n");
        return EXIT_FAILURE;
    }
    else if (params.fetch_best_server) {
        printf("Best server: %s\n", serverList.items[bestServer].host);
    }


    return EXIT_SUCCESS;
}
