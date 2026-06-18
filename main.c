#include "setup/readParameters.h"
#include "setup/parseJSON.h"

#include <stdio.h>
#include "stdlib.h"

int main(int argc, char* argv[]) {
    char* json = readFileName(argc, argv);
    printf("File name: %s\n", json);

    int n = readN(argc, argv);
    printf("Number of servers: %d\n", n);

    server* servers = parseJSON(json, &n);

    printf("Servers:\n");
    for (int i = 0; i < n; i++) {
        printf("Server %d: %s, %s, %s, %s\n", i, servers[i].country, servers[i].city, servers[i].provider, servers[i].host);
    }

    free(servers);

    printf("Press any key to exit...\n");
    getchar();

    return 0;
}
