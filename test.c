/*
 * Best server selection (by response time / "location") using libcurl.
 *
 * Idea: we have a list of servers (e.g. different regional CDN/API
 * endpoints). All of them are tested IN PARALLEL using curl_multi,
 * we measure the real response time (CURLINFO_TOTAL_TIME) and pick
 * the fastest one.
 *
 * Build (Linux/Ubuntu):
 *   gcc -o best_server best_server.c -lcurl
 *
 * Run:
 *   ./best_server
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

typedef struct {
    const char *url;
    CURL *easy;
    double total_time;     /* total response time in seconds */
    double connect_time;   /* TCP/TLS connection time */
    int success;
} ServerInfo;

/* libcurl requires a write callback, but we don't need the body -
   just discard the received bytes */
static size_t discard_cb(void *ptr, size_t size, size_t nmemb, void *userdata) {
    (void)ptr; (void)userdata;
    return size * nmemb;
}

int main(void) {
    /* === Your list of servers === */
    const char *urls[] = {
        "speedtest.kis.lt:8080",
        "speed-kaunas.telia.lt:8080",
        "speedtest.litnet.lt:8080",
        "sp1.kli.lt:8080",
    };
    const int n = (int)(sizeof(urls) / sizeof(urls[0]));

    curl_global_init(CURL_GLOBAL_DEFAULT);
    CURLM *multi = curl_multi_init();
    if (!multi) {
        fprintf(stderr, "Failed to initialize curl_multi\n");
        return 1;
    }

    ServerInfo *servers = calloc((size_t)n, sizeof(ServerInfo));
    if (!servers) {
        fprintf(stderr, "Memory allocation error\n");
        return 1;
    }

    /* Create an "easy" handle for each server and attach it to multi */
    for (int i = 0; i < n; i++) {
        servers[i].url = urls[i];
        servers[i].easy = curl_easy_init();
        if (!servers[i].easy) continue;

        curl_easy_setopt(servers[i].easy, CURLOPT_URL, urls[i]);
        curl_easy_setopt(servers[i].easy, CURLOPT_NOBODY, 1L);      /* HEAD, not GET - faster */
        curl_easy_setopt(servers[i].easy, CURLOPT_WRITEFUNCTION, discard_cb);
        curl_easy_setopt(servers[i].easy, CURLOPT_TIMEOUT, 3L);     /* max 3s for full response */
        curl_easy_setopt(servers[i].easy, CURLOPT_CONNECTTIMEOUT, 3L); /* max 3s to connect */
        curl_easy_setopt(servers[i].easy, CURLOPT_FOLLOWLOCATION, 1L);
        curl_easy_setopt(servers[i].easy, CURLOPT_SSL_VERIFYPEER, 1L);
        curl_easy_setopt(servers[i].easy, CURLOPT_PRIVATE, &servers[i]); /* lets us identify the result */

        curl_multi_add_handle(multi, servers[i].easy);
    }

    /* Run all requests in parallel */
    int still_running = 1;
    while (still_running) {
        CURLMcode mc = curl_multi_perform(multi, &still_running);
        if (mc != CURLM_OK) {
            fprintf(stderr, "curl_multi_perform error: %s\n", curl_multi_strerror(mc));
            break;
        }
        if (still_running) {
            /* Wait until there's something to do, instead of busy-polling */
            curl_multi_wait(multi, NULL, 0, 1000, NULL);
        }
    }

    /* Collect the results of completed requests */
    CURLMsg *msg;
    int msgs_left;
    while ((msg = curl_multi_info_read(multi, &msgs_left)) != NULL) {
        if (msg->msg == CURLMSG_DONE) {
            ServerInfo *srv = NULL;
            curl_easy_getinfo(msg->easy_handle, CURLINFO_PRIVATE, &srv);
            if (!srv) continue;

            srv->success = (msg->data.result == CURLE_OK);
            if (srv->success) {
                curl_easy_getinfo(msg->easy_handle, CURLINFO_TOTAL_TIME, &srv->total_time);
                curl_easy_getinfo(msg->easy_handle, CURLINFO_CONNECT_TIME, &srv->connect_time);
            } else {
                fprintf(stderr, "Error (%s): %s\n", srv->url,
                        curl_easy_strerror(msg->data.result));
            }
        }
    }

    /* Print results and find the fastest one */
    printf("\n%-45s %-10s %-12s %-12s\n", "Server", "Status", "Connect (s)", "Total (s)");
    printf("---------------------------------------------------------------------------\n");

    int best = -1;
    for (int i = 0; i < n; i++) {
        if (servers[i].success) {
            printf("%-45s %-10s %-12.3f %-12.3f\n",
                   servers[i].url, "OK", servers[i].connect_time, servers[i].total_time);
            if (best == -1 || servers[i].total_time < servers[best].total_time)
                best = i;
        } else {
            printf("%-45s %-10s %-12s %-12s\n",
                   servers[i].url, "UNREACHABLE", "-", "-");
        }
        curl_multi_remove_handle(multi, servers[i].easy);
        curl_easy_cleanup(servers[i].easy);
    }

    if (best != -1) {
        printf("\n>>> Best server: %s (%.3f s)\n",
               servers[best].url, servers[best].total_time);
    } else {
        printf("\n>>> Could not reach any server.\n");
    }

    free(servers);
    curl_multi_cleanup(multi);
    curl_global_cleanup();
    return (best != -1) ? 0 : 1;
}
