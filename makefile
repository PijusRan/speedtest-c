main: main.c fetching/fetchLocation.c setup/parseParams.c
	gcc -o main main.c fetching/fetchLocation.c setup/parseParams.c -lcjson -lcurl
test: test.c
	gcc -o test test.c -lcjson -lcurl
