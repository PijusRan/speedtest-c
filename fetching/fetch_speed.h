#pragma once

#include <curl/curl.h>

typedef struct {
    double mbps;          /* result: megabits per second */
    double bytes_total;
    double seconds_total;
    long   http_code;
} speedtest_download_result;

typedef struct {
    curl_off_t remaining; /* bytes left to "send" */
} upload_ctx;
typedef struct {
    double mbps;
    double bytes_total;
    double seconds_total;
    long   http_code;
} speedtest_upload_result;

int fetch_download_speed(const char *url, speedtest_download_result *result);
int fetch_upload_speed(const char *url, curl_off_t upload_size, speedtest_upload_result *result);
