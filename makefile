main: main.c fetching/fetch_location.c setup/parse_params.c
	gcc -o main main.c fetching/fetch_location.c setup/parse_params.c -lcjson -lcurl
test: test.c
	gcc -o test test.c -lcjson -lcurl
