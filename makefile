driver: src/*
	$(CXX) src/*.c -o driver

run: driver
	./driver
