# Raw TCP Server in C

A lightweight TCP server implementation in **C** using epoll for event-driven I/O.

---

## Features

- Event-driven architecture using Linux epoll
- Edge-triggered mode for high performance
- Non-blocking socket handling
- Graceful shutdown support (SIGINT/SIGTERM)
- SO_REUSEADDR for quick server restarts

---

## Project Structure

```bash
.
├── src/
│   ├── main.c      # Entry point
│   └── tcp.c       # TCP server implementation
├── include/
│   └── tcp.h       # Header file
├── CMakeLists.txt  # Build configuration
└── build/          # Compiled binary (after build)
```

---

## Build & Run

### Using CMake (Recommended)

```bash
# Create build directory and compile
mkdir -p build && cd build
cmake ..
make

# Run the server
./build/server
```

### Alternative: Direct GCC

```bash
gcc -std=c17 src/main.c src/tcp.c -I include -o server
./server
```

The server listens on **port 8080** by default.

---

## Testing

```bash
# In another terminal, connect with netcat
nc localhost 8080

# Type some text and press Enter - you'll see it echoed in the server terminal

# Or use Python to test
python3 manual_test/tcp_client.py
```

---

## Signal Handling

- Press `Ctrl+C` or send `SIGTERM` for graceful shutdown
- The server will close all connections and clean up resources

---

## License

MIT License
