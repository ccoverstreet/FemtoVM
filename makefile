driver: src/*
	$(CC) src/*.c -o driver

run: driver
	./driver
