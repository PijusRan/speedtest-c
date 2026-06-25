#include "fetch_speed.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

/* We don't need the downloaded bytes themselves, only the count, so
 * the write callback discards the body and just tallies how many
 * bytes came through. This keeps memory flat even for a multi-
 * hundred-MB test file. */
static size_t discard_download_cb(void *ptr, size_t size, size_t nmemb, void *userdata) {
    (void)ptr;
    size_t *bytes_received = (size_t *)userdata;
    size_t realsize = size * nmemb;
    *bytes_received += realsize;
    return realsize; /* must return this exact value or curl aborts the transfer */
}

/*
 * Downloads `url`, discarding the body, and reports throughput.
 * Returns 0 on success, non-zero on curl error.
 */
int fetch_download_speed(char *url, speedtest_download_result *result) {
    CURL *curl = curl_easy_init();
    if (!curl) return -1;

    size_t bytes_received = 0;
    memset(result, 0, sizeof(*result));

    // Setup new url
    char *new_url = NULL;
    if (asprintf(&new_url, "%s/random4000x4000.jpg", url) < 0) {
        curl_easy_cleanup(curl);
        return -1;
    }

    curl_easy_setopt(curl, CURLOPT_URL, new_url);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, discard_download_cb);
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
    curl_easy_setopt(curl, CURLOPT_REFERER, url);

    CURLcode res = curl_easy_perform(curl);

    if (res != CURLE_OK) {
        fprintf(stderr, "curl error: %s\n", curl_easy_strerror(res));
        curl_easy_cleanup(curl);
        free(new_url);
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
    free(new_url);
    return 0;
}

/*
 * speedtest_upload.c
 *
 * Measures upload speed against an HTTP endpoint using libcurl's
 * multipart/form-data (mime) API. Generates random bytes on the fly
 * instead of reading a real file from disk.
 *
 * Build:
 *   gcc speedtest_upload.c -o speedtest_upload -lcurl
 *
 * Run:
 *   ./speedtest_upload "http://speedtest.a-mobile.biz:8080/upload.php" 1000000
 *   (second arg = number of bytes to upload, default 1,000,000 if omitted)
 */

/* Mime read callback: instead of reading from a real file, we just
 * fill the buffer with pseudo-random bytes until `remaining` hits 0.
 * This is what actually drives the timed upload. */
static size_t random_read_cb(char *buffer, size_t size, size_t nitems, void *arg) {
    upload_ctx *ctx = (upload_ctx *)arg;
    size_t want = size * nitems;
    if ((curl_off_t)want > ctx->remaining) {
        want = (size_t)ctx->remaining;
    }
    for (size_t i = 0; i < want; i++) {
        buffer[i] = (char)(rand() & 0xFF);
    }
    ctx->remaining -= (curl_off_t)want;
    return want;
}

/* Discard whatever small response body the server sends back
 * (e.g. Speedtest Mini replies with something like "size=1000000"). */
static size_t discard_upload_cb(void *ptr, size_t size, size_t nmemb, void *userdata) {
    (void)ptr; (void)userdata;
    return size * nmemb;
}

int fetch_upload_speed(char *url, curl_off_t upload_size, speedtest_upload_result *result) {
    CURL *curl = curl_easy_init();
    if (!curl) return -1;

    memset(result, 0, sizeof(*result));
    upload_ctx ctx = { .remaining = upload_size };

    curl_mime *mime = curl_mime_init(curl);
    curl_mimepart *part = curl_mime_addpart(mime);
    curl_mime_name(part, "content");                 /* field name expected by upload.php */
    curl_mime_data_cb(part, upload_size, random_read_cb, NULL, NULL, &ctx);
    curl_mime_filename(part, "speedtest-payload.bin");

    // New URL
    char *new_url = NULL;
    if (asprintf(&new_url, "%s/upload.php", url) < 0) {
        curl_easy_cleanup(curl);
        return -1;
    }

    curl_easy_setopt(curl, CURLOPT_URL, new_url);
    curl_easy_setopt(curl, CURLOPT_MIMEPOST, mime);
    curl_easy_setopt(curl, CURLOPT_USERAGENT,
        "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36");
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, discard_upload_cb);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 30L);

    CURLcode res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        fprintf(stderr, "curl error: %s\n", curl_easy_strerror(res));
        curl_mime_free(mime);
        curl_easy_cleanup(curl);
        return -1;
    }

    curl_off_t total_time_us = 0;
    curl_off_t speed_bps     = 0;
    curl_easy_getinfo(curl, CURLINFO_TOTAL_TIME_T, &total_time_us);
    curl_easy_getinfo(curl, CURLINFO_SPEED_UPLOAD_T, &speed_bps);
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &result->http_code);

    result->bytes_total   = (double)upload_size;
    result->seconds_total = total_time_us / 1e6;
    result->mbps          = (speed_bps * 8.0) / 1e6;

    curl_mime_free(mime);
    curl_easy_cleanup(curl);
    return 0;
}
