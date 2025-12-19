CC=gcc
all:
	gcc -o curl_project main.c sendData.c -lcurl
