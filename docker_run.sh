#!/bin/bash

IMAGE_NAME="arm_os_dev"

# 1. Build Docker Image if needed
if [[ "$(docker images -q $IMAGE_NAME 2> /dev/null)" == "" ]]; then
  echo "Building Docker environment..."
  docker build -t $IMAGE_NAME .
fi

# 2. Compile Kernel
echo "Compiling Kernel..."
docker run --rm -v $(pwd):/os $IMAGE_NAME make

if [ $? -eq 0 ]; then
    echo "Build Successful."
    
    # 3. Run QEMU
    echo "Starting Emulator (Press Ctrl+A then X to exit)..."
    docker run -it --rm -v $(pwd):/os $IMAGE_NAME ./run.sh
else
    echo "Build Failed!"
fi
