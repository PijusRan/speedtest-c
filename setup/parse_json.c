#include "parse_json.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cjson/cJSON.h>

char* readJSONFile(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    long length = ftell(file);
    fseek(file, 0, SEEK_SET);
    char* json = malloc(length + 1);
    fread(json, 1, length, file);
    json[length] = '\0';
    fclose(file);

    return json;
}

server_list parse_json(char* jsonFile) {
    server_list serverList = {0};

    char* fileData = readJSONFile(jsonFile);
    if (!fileData) return serverList;
    cJSON* root = cJSON_Parse(fileData);
    if (!root) {
        free(fileData);
        return serverList;
    }
    free(fileData);

    serverList.count = cJSON_GetArraySize(root);
    serverList.items = malloc(sizeof(server) * serverList.count);

    for (int i = 0; i < serverList.count; i++) {
        cJSON* serverObj = cJSON_GetArrayItem(root, i);
        if (!serverObj) {
            printf("Error parsing server %d\n", i);
            free(serverList.items);
            cJSON_Delete(root);
            return serverList;
        }

        serverList.items[i].country  = strdup(cJSON_GetObjectItem(serverObj, "country")->valuestring);
        serverList.items[i].city     = strdup(cJSON_GetObjectItem(serverObj, "city")->valuestring);
        serverList.items[i].provider = strdup(cJSON_GetObjectItem(serverObj, "provider")->valuestring);
        serverList.items[i].host     = strdup(cJSON_GetObjectItem(serverObj, "host")->valuestring);
        serverList.items[i].id       = cJSON_GetObjectItem(serverObj, "id")->valueint;
    }

    cJSON_Delete(root);

    return serverList;
}
