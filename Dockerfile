FROM ubuntu:22.04

# Avoid interactive prompts
ENV DEBIAN_FRONTEND=noninteractive

# Install dependencies
RUN apt-get update && apt-get install -y \
    clang \
    lld \
    make \
    qemu-system-arm \
    git \
    && rm -rf /var/lib/apt/lists/*

# Set working directory
WORKDIR /os

# Default command (can be overridden)
CMD ["make"]
