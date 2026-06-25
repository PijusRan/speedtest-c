main: main.c setup/parse_params.c setup/parse_json.c fetching/fetch_location.c calculation/find_best_server.c fetching/fetch_latency.c fetching/fetch_speed.c
	gcc -o main main.c setup/parse_params.c setup/parse_json.c fetching/fetch_location.c calculation/find_best_server.c fetching/fetch_latency.c fetching/fetch_speed.c -lcjson -lcurl
test: test.c fetching/fetch_latency.c
	gcc -o test test.c fetching/fetch_latency.c -lcjson -lcurl
