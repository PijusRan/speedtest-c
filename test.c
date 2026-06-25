/*
 * speedtest_download.c
 *
 * Measures download speed against an HTTP(S) endpoint using libcurl.
 *
 * Build:
 *   gcc speedtest_download.c -o speedtest_download -lcurl
 *
 * Run:
 *   ./speedtest_download "http://speedtest.a-mobile.biz:8080/path/to/big-test-file"
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

/* We don't need the downloaded bytes themselves, only the count, so
 * the write callback discards the body and just tallies how many
 * bytes came through. This keeps memory flat even for a multi-
 * hundred-MB test file. */
static size_t discard_write_cb(void *ptr, size_t size, size_t nmemb, void *userdata) {
    (void)ptr;
    size_t *bytes_received = (size_t *)userdata;
    size_t realsize = size * nmemb;
    *bytes_received += realsize;
    return realsize; /* must return this exact value or curl aborts the transfer */
}

typedef struct {
    double mbps;          /* result: megabits per second */
    double bytes_total;
    double seconds_total;
    long   http_code;
} speedtest_result;

/*
 * Downloads `url`, discarding the body, and reports throughput.
 * Returns 0 on success, non-zero on curl error.
 */
int run_download_test(const char *url, speedtest_result *result) {
    CURL *curl = curl_easy_init();
    if (!curl) return -1;

    size_t bytes_received = 0;
    memset(result, 0, sizeof(*result));

    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, discard_write_cb);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &bytes_received);

    /* Some speedtest servers redirect to the actual file host. */
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);

    /* Don't silently reuse a stale/odd connection from a previous run. */
    curl_easy_setopt(curl, CURLOPT_FRESH_CONNECT, 1L);

    /* Safety cap in case the file is huge or the connection stalls. */
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 30L);

    /* Set a user agent and referer to mimic a browser request. */
    curl_easy_setopt(curl, CURLOPT_USERAGENT,
        "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36");
    curl_easy_setopt(curl, CURLOPT_REFERER, "http://speedtest.a-mobile.biz:8080/");

    CURLcode res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        fprintf(stderr, "curl error: %s\n", curl_easy_strerror(res));
        curl_easy_cleanup(curl);
        return -1;
    }

    curl_off_t total_time_us = 0;  /* microseconds, whole request incl. connect/TLS */
    curl_off_t speed_bps     = 0;  /* bytes/sec, as measured internally by curl */
    curl_easy_getinfo(curl, CURLINFO_TOTAL_TIME_T, &total_time_us);
    curl_easy_getinfo(curl, CURLINFO_SPEED_DOWNLOAD_T, &speed_bps);
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &result->http_code);

    result->bytes_total   = (double)bytes_received;
    result->seconds_total = total_time_us / 1e6;
    result->mbps          = (speed_bps * 8.0) / 1e6; /* bytes/s -> Mbps */

    curl_easy_cleanup(curl);
    return 0;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "usage: %s <download-test-url>\n", argv[0]);
        return 1;
    }

    curl_global_init(CURL_GLOBAL_DEFAULT);

    speedtest_result r;
    if (run_download_test(argv[1], &r) != 0) {
        curl_global_cleanup();
        return 1;
    }

    printf("HTTP status:    %ld\n", r.http_code);
    printf("Bytes received: %.0f\n", r.bytes_total);
    printf("Time taken:     %.3f s\n", r.seconds_total);
    printf("Download speed: %.2f Mbps\n", r.mbps);

    curl_global_cleanup();
    return 0;
}
