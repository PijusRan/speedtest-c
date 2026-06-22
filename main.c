#include <stdlib.h>
#include <stdio.h>

#include "setup/parseParams.h"
#include "fetching/fetchLocation.h"

int main(int argc, char *argv[]) {
    Params params;
    if (!parseParams(argc, argv, &params)) {
        return EXIT_FAILURE;
    }

    // --- LOCATION ----
    Location loc;
    if (get_location(&loc) != 0) {
        fprintf(stderr, "Failed to get location.\n");
        return EXIT_FAILURE;
    }
    else if (params.fetchLocation) {
        printf("Location: %s, %s, %s\n", loc.city, loc.region, loc.country);
    }

    // --- BEST SERVER ---

    return EXIT_SUCCESS;
}
