#include <stdio.h>
#include <curl/curl.h>

#include "fetching/fetch_latency.h"

int main() {
    double latency = fetch_latency("speedtest.litnet.lt:8080");
    printf("Latency: %.2f ms\n", latency);

    return 0;
}
