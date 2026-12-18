# Makefile that delegates to build directory

.PHONY: all clean rebuild server

all: server

server:
	@cd build && cmake .. && make

clean:
	@cd build && make clean

rebuild: clean server

# Run the server
run: server
	@./build/server