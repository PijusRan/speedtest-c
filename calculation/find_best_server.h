#pragma once

#include "../setup/server_list.h"
#include "../fetching/location.h"
#include "../fetching/fetch_latency.h"

int find_best_server(server_list servers, location *loc);
