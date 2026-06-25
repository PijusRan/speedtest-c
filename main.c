#include <stdlib.h>
#include <stdio.h>

#include "setup/parse_json.h"
#include "setup/parse_params.h"
#include "setup/server_list.h"

#include "fetching/fetch_location.h"
#include "calculation/find_best_server.h"
#include "fetching/fetch_speed.h"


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
    char* request_url;
    if(params.fetch_server) {
        request_url = params.server_url;
        printf("Using server: %s\n", request_url);
    }
    else {
        printf("Finding best server...\n");

        int bestServer = find_best_server(serverList, &loc);
        if (bestServer == -1) {
            fprintf(stderr, "Failed to find best server.\n");
            return EXIT_FAILURE;
        }
        else if (params.fetch_best_server) {
            printf("Best server: %s\n", serverList.items[bestServer].host);
        }
        request_url = serverList.items[bestServer].host;
    }

    // --- DOWNLOAD SPEED ---
    printf("Fetching download speed...\n");

    speedtest_download_result download_result;
    if (fetch_download_speed(request_url, &download_result) != 0) {
        fprintf(stderr, "Failed to fetch download speed.\n");
        return EXIT_FAILURE;
    }
    else if (params.fetch_speed) {
        printf("Download speed: %.2f Mbps\n", download_result.mbps);
    }

    // --- UPLOAD SPEED ---
    printf("Fetching upload speed...\n");

    speedtest_upload_result upload_result;
    if (fetch_upload_speed(request_url, 4000*4000, &upload_result) != 0) {
        fprintf(stderr, "Failed to fetch upload speed.\n");
        return EXIT_FAILURE;
    }
    else if (params.fetch_speed) {
        printf("Upload speed: %.2f Mbps\n", upload_result.mbps);
    }

    printf("Tests done.\n");
    return EXIT_SUCCESS;
}
