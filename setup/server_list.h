#pragma once

typedef struct {
    char* country;
    char* city;
    char* provider;
    char* host;
    int id;
} server;

typedef struct {
    server* items;
    int count;
} server_list;
