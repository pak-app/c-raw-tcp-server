# Makefile that delegates to build directory

.PHONY: all clean rebuild server test tests run

# Default target: build everything
all: server tests

# Build the server executable
server:
	@cd build && cmake .. && make

# Build and run tests
tests: test

# Build and run tests (alias)
test:
	@cd build && cmake .. && make tests
	@cd build && ./tests

# Build the server and run it
run: server
	@./build/server

# Clean build directory
clean:
	@cd build && make clean

# Full rebuild
rebuild: clean all