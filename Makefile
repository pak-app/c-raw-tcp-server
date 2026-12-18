# Makefile that delegates to build directory

.PHONY: all clean rebuild server test tests run

# Default target: build only server (no tests)
all: server

# Build the server executable
server:
	@cd build && cmake .. && make

# Build with tests
test: tests

tests:
	@cd build && cmake -DBUILD_TESTS=ON .. && make tests
	@cd build && ./tests

# Build the server and run it
run: server
	@./build/server

# Clean build directory
clean:
	@cd build && make clean

# Full rebuild
rebuild: clean all