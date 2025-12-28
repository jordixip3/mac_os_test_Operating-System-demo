#include "heap.h"

/* PL011 UART Registers */
#define UART0_BASE 0x09000000
#define UART0_DR (*(volatile uint32_t *)(UART0_BASE + 0x00))
#define UART0_FR (*(volatile uint32_t *)(UART0_BASE + 0x18))
#define UART0_CR (*(volatile uint32_t *)(UART0_BASE + 0x30))
#define UART0_IMSC (*(volatile uint32_t *)(UART0_BASE + 0x38))
#define UART0_ICR (*(volatile uint32_t *)(UART0_BASE + 0x44))

/* Utility Functions */
void uart_putc(char c) {
  /* Wait for UART to become ready to transmit */
  while (UART0_FR & (1 << 5)) {
  }
  UART0_DR = c;
}

void uart_puts(const char *str) {
  while (*str) {
    uart_putc(*str++);
  }
}

void uart_put_hex(uint64_t n) {
  const char *hexdigits = "0123456789ABCDEF";
  uart_puts("0x");
  for (int i = 60; i >= 0; i -= 4) {
    uart_putc(hexdigits[(n >> i) & 0xF]);
  }
}

char uart_getc() {
  /* Wait for data to be received */
  while (UART0_FR & (1 << 4)) {
  }
  return (char)UART0_DR;
}

int strcmp(const char *s1, const char *s2) {
  while (*s1 && (*s1 == *s2)) {
    s1++;
    s2++;
  }
  return *(const unsigned char *)s1 - *(const unsigned char *)s2;
}

void kmemset(void *dest, int val, int n) {
  unsigned char *ptr = dest;
  while (n-- > 0)
    *ptr++ = val;
}

/* Exception Handlers */
void c_exception_handler() {
  uart_puts("\n\r[EXCEPTION] Synchronous Exception Occurred!\n\r");
  while (1)
    ; // Hang
}

void c_irq_handler() {
  uart_puts("\n\r[IRQ] Interrupt Request!\n\r");
  // Acknowledge interrupt here in future
}

/* Kernel Entry */
void kernel_main() {
  uart_puts("\n\rWelcome to ARM64 OS!\n\r");
  uart_puts("Initializing Heap...\n\r");
  heap_init();
  uart_puts("Heap initialized.\n\r");
  uart_puts("Type 'help' for commands.\n\r");

  char buffer[64];
  int idx = 0;

  while (1) {
    uart_puts("> ");
    idx = 0;
    kmemset(buffer, 0, 64);

    while (1) {
      char c = uart_getc();
      if (c == '\r') { /* Enter */
        uart_putc('\n');
        uart_putc('\r');
        break;
      } else if (c == 127) { /* Backspace */
        if (idx > 0) {
          idx--;
          buffer[idx] = 0;
          uart_puts("\b \b");
        }
      } else {
        if (idx < 63) {
          buffer[idx++] = c;
          uart_putc(c); /* Echo */
        }
      }
    }

    if (strcmp(buffer, "help") == 0) {
      uart_puts("Available commands:\n\r");
      uart_puts("  help      - Show this message\n\r");
      uart_puts("  hello     - Say hello\n\r");
      uart_puts("  version   - Show OS version\n\r");
      uart_puts("  clear     - Clear screen\n\r");
      uart_puts("  memtest   - Test memory allocator\n\r");
    } else if (strcmp(buffer, "hello") == 0) {
      uart_puts("Hello World!\n\r");
    } else if (strcmp(buffer, "version") == 0) {
      uart_puts("ARM64 Demo OS v0.1\n\r");
    } else if (strcmp(buffer, "clear") == 0) {
      uart_puts("\033[2J\033[H"); /* ANSI clear */
    } else if (strcmp(buffer, "memtest") == 0) {
      uart_puts("Allocating 100 bytes...\n\r");
      void *p1 = kmalloc(100);
      uart_puts("p1: ");
      uart_put_hex((uint64_t)p1);
      uart_puts("\n\r");

      uart_puts("Allocating 50 bytes...\n\r");
      void *p2 = kmalloc(50);
      uart_puts("p2: ");
      uart_put_hex((uint64_t)p2);
      uart_puts("\n\r");

      uart_puts("Freeing p1...\n\r");
      kfree(p1);

      uart_puts("Allocating 50 bytes (should reuse p1 slot if fitting or "
                "new)...\n\r");
      void *p3 = kmalloc(50);
      uart_puts("p3: ");
      uart_put_hex((uint64_t)p3);
      uart_puts("\n\r");
    } else if (idx > 0) {
      uart_puts("Unknown command: ");
      uart_puts(buffer);
      uart_puts("\n\r");
    }
  }
}
