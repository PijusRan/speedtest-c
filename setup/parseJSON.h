#pragma once

typedef struct {
    char* country;
    char* city;
    char* provider;
    char* host;
    char* id;
} server;

server* parseJSON(char* json, int *n);
