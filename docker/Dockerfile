# ============================================
# Stage 1: Builder - Build the C application
# ============================================
FROM gcc:bookworm AS builder

# Install CMake and make
RUN apt-get update && apt-get install -y --no-install-recommends \
    cmake \
    make \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# Copy source files
COPY src/ src/
COPY include/ include/
COPY CMakeLists.txt .
COPY Makefile .

# Create build directory and build
RUN mkdir -p build && \
    cd build && \
    cmake .. && \
    make

# ============================================
# Stage 2: Runtime - Minimal runtime image
# ============================================
FROM debian:bookworm-slim AS runtime

# Install runtime dependencies
RUN apt-get update && apt-get install -y --no-install-recommends \
    ca-certificates \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# Copy the built server binary
COPY --from=builder /app/build/server /usr/local/bin/server

# Expose the default server port
EXPOSE 8080

# Run the server
CMD ["server"]