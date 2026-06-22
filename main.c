#include <stdlib.h>
#include <stdio.h>

#include "setup/parse_json.h"
#include "setup/parse_params.h"
#include "fetching/fetch_location.h"

int main(int argc, char *argv[]) {
    Params params;
    if (!parse_params(argc, argv, &params)) {
        return EXIT_FAILURE;
    }

    // --- LOCATION ----
    Location loc;
    if (get_location(&loc) != 0) {
        fprintf(stderr, "Failed to get location.\n");
        return EXIT_FAILURE;
    }
    else if (params.fetch_location) {
        printf("Location: %s, %s, %s\n", loc.city, loc.region, loc.country);
    }

    // --- SERVER ARRAY ---
    server* servers = NULL;
    if (get_servers(&servers) != 0) {
        fprintf(stderr, "Failed to get servers.\n");
        return EXIT_FAILURE;
    }


    return EXIT_SUCCESS;
}
