CC = clang
LD = clang

CFLAGS = --target=aarch64-none-elf -ffreestanding -nostdlib -O2 -Wall -Wextra
LDFLAGS = --target=aarch64-none-elf -fuse-ld=lld -nostdlib -Wl,-T,linker.ld

SRCS = start.S kernel.c heap.c vectors.S
OBJS = start.o kernel.o heap.o vectors.o

all: kernel.elf

start.o: start.S
	$(CC) $(CFLAGS) -c start.S -o start.o

vectors.o: vectors.S
	$(CC) $(CFLAGS) -c vectors.S -o vectors.o

kernel.o: kernel.c
	$(CC) $(CFLAGS) -c kernel.c -o kernel.o

kernel.elf: $(OBJS) linker.ld
	$(LD) $(LDFLAGS) $(OBJS) -o kernel.elf

clean:
	rm -f *.o *.elf
