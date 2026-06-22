#include "parse_json.h"

#include <stdio.h>
#include <stdlib.h>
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

server* parseJSON(char* filename, int *n) {
    // Parameter reading
    char* fileData = readJSONFile(filename);
    if (!fileData) return NULL;
    cJSON* root = cJSON_Parse(fileData);
    if (!root) return NULL;
    free(fileData);
    if( *n == -1 ) {
        *n = cJSON_GetArraySize(root);
    }


    server* serverArr = malloc(sizeof(server) * (*n));

    for (int i = 0; i < *n; i++) {
        cJSON* serverObj = cJSON_GetArrayItem(root, i);
        if (!serverObj) {
            free(serverArr);
            return NULL;
        }

        serverArr[i].country = cJSON_GetObjectItem(serverObj, "country")->valuestring;
        serverArr[i].city = cJSON_GetObjectItem(serverObj, "city")->valuestring;
        serverArr[i].provider = cJSON_GetObjectItem(serverObj, "provider")->valuestring;
        serverArr[i].host = cJSON_GetObjectItem(serverObj, "host")->valuestring;
        serverArr[i].id = cJSON_GetObjectItem(serverObj, "id")->valuestring;
    }

    return serverArr;
}
