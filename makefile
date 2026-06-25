speedtest-c: main.c setup/parse_params.c setup/parse_json.c setup/print_help.c fetching/fetch_location.c calculation/find_best_server.c fetching/fetch_latency.c fetching/fetch_speed.c
	gcc -o speedtest-c main.c setup/parse_params.c setup/parse_json.c setup/print_help.c fetching/fetch_location.c calculation/find_best_server.c fetching/fetch_latency.c fetching/fetch_speed.c -lcjson -lcurl

run: speedtest-c
	./speedtest-c
