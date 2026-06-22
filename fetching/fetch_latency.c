#include <stdio.h>
#include <curl/curl.h>

static size_t discard_write_cb(char *ptr, size_t size, size_t nmemb, void *userdata)
{
    (void)ptr;
    (void)userdata;
    return size * nmemb;
}

double fetch_latency(const char *url, int verbose)
{
    CURL *curl;
    CURLcode res;
    double connect_time = -1.0;

    curl = curl_easy_init();
    if (!curl) {
        fprintf(stderr, "Failed to initialize curl\n");
        return -1.0;
    }

    curl_easy_setopt(curl, CURLOPT_URL, url);

    /* Don't write any response body to stdout - discard it instead. */
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, discard_write_cb);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, NULL);

    /* Follow redirects (Ookla's site/CDN often redirects a few times). */
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_MAXREDIRS, 10L);


    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT_MS, 250L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 1L);

    /* Some endpoints behave differently (or block) with curl's default UA. */
    curl_easy_setopt(curl, CURLOPT_USERAGENT,
                      "Mozilla/5.0 (compatible; fetch_latency/1.0)");

    /* Turn on for protocol-level debug output (DNS/TCP/TLS/headers). */
    //curl_easy_setopt(curl, CURLOPT_VERBOSE, verbose ? 1L : 0L);

    res = curl_easy_perform(curl);


    if (res == CURLE_OK) {
        /* Time in seconds from start until connect (TCP+TLS) completed. */
        res = curl_easy_getinfo(curl, CURLINFO_CONNECT_TIME, &connect_time);
        if (res == CURLE_OK) connect_time *= 1000.0; /* convert seconds to milliseconds */
        else connect_time = -1.0;
    }
    else connect_time = -1.0;

    curl_easy_cleanup(curl);
    return connect_time;
}
