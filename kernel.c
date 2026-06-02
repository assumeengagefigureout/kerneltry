// typedefs for uint8_t, uint16_t (no stdint.h in freestanding)
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;

#define COM1 0x3F8

static inline void outb(uint16_t port, uint8_t val) {
    asm volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}
static inline uint8_t inb(uint16_t port) {
    uint8_t ret;
    asm volatile ("inb %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

void serial_init() {
    outb(COM1 + 1, 0x00);    // 关闭中断
    outb(COM1 + 3, 0x80);    // 设置 DLAB
    outb(COM1 + 0, 0x03);    // 波特率低字节 38400
    outb(COM1 + 1, 0x00);    // 波特率高字节
    outb(COM1 + 3, 0x03);    // 8 位，无校验，1 停止位
    outb(COM1 + 2, 0xC7);    // FIFO
    outb(COM1 + 4, 0x0B);    // IRQs 使能，RTS/DSR 设置
}

int serial_received() {
    return inb(COM1 + 5) & 1;
}
char serial_read() {
    while (!serial_received());
    return inb(COM1);
}
int is_transmit_empty() {
    return inb(COM1 + 5) & 0x20;
}
void serial_write(char a) {
    while (!is_transmit_empty());
    outb(COM1, a);
}
void print(const char* s) {
    while (*s) serial_write(*s++);
}

void shell() {
    char buf[128];
    while (1) {
        print("\r\n$ ");
        int i = 0;
        while (1) {
            char c = serial_read();
            if (c == '\r' || c == '\n') {
                serial_write('\r');
                serial_write('\n');
                buf[i] = 0;
                break;
            } else if (c == 127 || c == 8) { // 退格
                if (i > 0) {
                    i--;
                    print("\b \b");
                }
            } else if (i < 127) {
                buf[i++] = c;
                serial_write(c);
            }
        }
        // 简单命令解析
        if (buf[0] == 0) continue;
        if (!__builtin_strcmp(buf, "echo")) {
            print("usage: echo [text]\r\n");
            continue;
        }
        if (!__builtin_strncmp(buf, "echo ", 5)) {
            print(buf + 5);
            print("\r\n");
        } else if (!__builtin_strcmp(buf, "help")) {
            print("Commands: echo, help\r\n");
        } else {
            print("Unknown command\r\n");
        }
    }
}

void kernel_main() {
    serial_init();
    print("Minimal kernel booted!\r\nType 'help' for commands.\r\n");
    shell();
}
