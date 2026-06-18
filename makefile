main: main.c setup/readParameters.c setup/parseJSON.c
	gcc -o main main.c setup/readParameters.c setup/parseJSON.c -lcjson
