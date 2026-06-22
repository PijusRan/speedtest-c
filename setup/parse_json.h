#pragma once

typedef struct {
    char* country;
    char* city;
    char* provider;
    char* host;
    char* id;
} server;

server* parse_json(char* json, int *n);
