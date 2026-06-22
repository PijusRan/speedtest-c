#include "fetch_location.h"
#include "location.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <cjson/cJSON.h>

// Struct to hold the response data
struct ResponseBuffer {
    char *data;
    size_t size;
};

// Callback function for libcurl to write received data into our buffer
static size_t write_callback(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t realsize = size * nmemb;
    struct ResponseBuffer *mem = (struct ResponseBuffer *)userp;

    char *ptr = realloc(mem->data, mem->size + realsize + 1);
    if (!ptr) {
        fprintf(stderr, "Not enough memory (realloc failed)\n");
        return 0;
    }

    mem->data = ptr;
    memcpy(&(mem->data[mem->size]), contents, realsize);
    mem->size += realsize;
    mem->data[mem->size] = 0; // Null-terminate

    return realsize;
}

/*
 * fill_location()
 * Parses JSON in chunk_data and fills the given Location struct.
 * Returns 0 on success, -1 on failure.
 */
int fill_location(location *loc, const char *chunk_data) {
    if (!loc || !chunk_data) {
        return -1;
    }

    cJSON *root = cJSON_Parse(chunk_data);
    if (!root) {
        return -1;
    }

    cJSON *city = cJSON_GetObjectItemCaseSensitive(root, "city");
    cJSON *region = cJSON_GetObjectItemCaseSensitive(root, "regionName");
    cJSON *country = cJSON_GetObjectItemCaseSensitive(root, "country");

    loc->city    = cJSON_IsString(city)    ? strdup(city->valuestring)    : NULL;
    loc->region  = cJSON_IsString(region)  ? strdup(region->valuestring)  : NULL;
    loc->country = cJSON_IsString(country) ? strdup(country->valuestring) : NULL;

    cJSON_Delete(root);
    return 0;
}

/*
 * get_location()
 * Fetches IP-based geolocation info from ip-api.com (free, no key required)
 * and prints it. Returns 0 on success, -1 on failure.
 */
int fetch_location(location* loc) {
    CURL *curl_handle;
    CURLcode res;
    struct ResponseBuffer chunk;

    chunk.data = malloc(1); // Will be grown by realloc
    chunk.size = 0;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl_handle = curl_easy_init();

    if (!curl_handle) {
        fprintf(stderr, "Failed to initialize curl\n");
        free(chunk.data);
        curl_global_cleanup();
        return -1;
    }

    // ip-api.com returns JSON with fields like city, region, country, lat, lon
    curl_easy_setopt(curl_handle, CURLOPT_URL, "http://ip-api.com/json/");
    curl_easy_setopt(curl_handle, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl_handle, CURLOPT_WRITEDATA, (void *)&chunk);
    curl_easy_setopt(curl_handle, CURLOPT_USERAGENT, "libcurl-location-finder/1.0");
    curl_easy_setopt(curl_handle, CURLOPT_TIMEOUT, 10L);

    res = curl_easy_perform(curl_handle);

    if (res != CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        curl_easy_cleanup(curl_handle);
        free(chunk.data);
        curl_global_cleanup();
        return -1;
    }

    if (fill_location(loc, chunk.data) != 0) {
        fprintf(stderr, "Failed to parse location data\n");
        curl_easy_cleanup(curl_handle);
        free(chunk.data);
        curl_global_cleanup();
        return -1;
    }

    curl_easy_cleanup(curl_handle);
    free(chunk.data);
    curl_global_cleanup();

    return 0;
}
