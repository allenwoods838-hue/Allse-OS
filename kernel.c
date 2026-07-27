/* Kernel Entry Point - Written in C */

/* VGA Text Mode Constants */
#define VGA_MEMORY 0xB8000
#define VGA_WIDTH 80
#define VGA_HEIGHT 25

/* VGA Color Codes */
enum vga_color {
    VGA_BLACK = 0,
    VGA_BLUE = 1,
    VGA_GREEN = 2,
    VGA_CYAN = 3,
    VGA_RED = 4,
    VGA_MAGENTA = 5,
    VGA_BROWN = 6,
    VGA_LIGHT_GREY = 7,
    VGA_DARK_GREY = 8,
    VGA_LIGHT_BLUE = 9,
    VGA_LIGHT_GREEN = 10,
    VGA_LIGHT_CYAN = 11,
    VGA_LIGHT_RED = 12,
    VGA_LIGHT_MAGENTA = 13,
    VGA_LIGHT_BROWN = 14,
    VGA_WHITE = 15,
};

/* VGA Entry Structure */
struct vga_entry {
    unsigned char character;
    unsigned char color;
};

/* Global variables */
static size_t cursor_x = 0;
static size_t cursor_y = 0;
static uint16_t* vga_buffer = (uint16_t*)VGA_MEMORY;

/* Function to create a VGA entry */
static inline uint16_t vga_entry(unsigned char uc, uint8_t color) {
    return (uint16_t)uc | ((uint16_t)color << 8);
}

/* Function to set cursor position */
static void vga_set_cursor(size_t x, size_t y) {
    size_t pos = y * VGA_WIDTH + x;
    outb(0x3D4, 0x0F);
    outb(0x3D5, (uint8_t)(pos & 0xFF));
    outb(0x3D4, 0x0E);
    outb(0x3D5, (uint8_t)((pos >> 8) & 0xFF));
}

/* Port I/O functions */
static inline void outb(uint16_t port, uint8_t val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

static inline uint8_t inb(uint16_t port) {
    uint8_t ret;
    __asm__ volatile ("inb %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

/* Clear the screen */
static void vga_clear() {
    for (size_t i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        vga_buffer[i] = vga_entry(' ', VGA_ENTRY_COLOR(VGA_LIGHT_GREY, VGA_BLACK));
    }
    cursor_x = 0;
    cursor_y = 0;
    vga_set_cursor(0, 0);
}

/* Create color entry */
static inline uint8_t vga_entry_color(uint8_t fg, uint8_t bg) {
    return fg | (bg << 4);
}

/* Print a character */
static void vga_putchar(char c) {
    if (c == '\n') {
        cursor_x = 0;
        cursor_y++;
        return;
    }
    
    if (cursor_x >= VGA_WIDTH) {
        cursor_x = 0;
        cursor_y++;
    }
    
    if (cursor_y >= VGA_HEIGHT) {
        /* Scroll the screen */
        for (size_t i = 0; i < (VGA_WIDTH * (VGA_HEIGHT - 1)); i++) {
            vga_buffer[i] = vga_buffer[i + VGA_WIDTH];
        }
        for (size_t i = VGA_WIDTH * (VGA_HEIGHT - 1); i < VGA_WIDTH * VGA_HEIGHT; i++) {
            vga_buffer[i] = vga_entry(' ', VGA_ENTRY_COLOR(VGA_LIGHT_GREY, VGA_BLACK));
        }
        cursor_y = VGA_HEIGHT - 1;
    }
    
    vga_buffer[cursor_y * VGA_WIDTH + cursor_x] = 
        vga_entry(c, VGA_ENTRY_COLOR(VGA_WHITE, VGA_BLACK));
    cursor_x++;
}

/* Print a string */
static void vga_print(const char* str) {
    while (*str) {
        vga_putchar(*str);
        str++;
    }
}

/* Print an integer */
static void vga_print_int(int num) {
    char buffer[12];
    int i = 0;
    int is_negative = 0;
    
    if (num < 0) {
        is_negative = 1;
        num = -num;
    }
    
    do {
        buffer[i++] = (num % 10) + '0';
        num /= 10;
    } while (num > 0);
    
    if (is_negative) {
        buffer[i++] = '-';
    }
    
    /* Reverse the string */
    for (int j = 0; j < i / 2; j++) {
        char temp = buffer[j];
        buffer[j] = buffer[i - 1 - j];
        buffer[i - 1 - j] = temp;
    }
    
    buffer[i] = '\0';
    vga_print(buffer);
}

/* Kernel entry point */
void kernel_main() {
    vga_clear();
    vga_print("Welcome to Allse-OS!");
    vga_print("\r\n");
    vga_print("Kernel loaded successfully.\r\n");
    vga_print("\r\n");
    vga_print("System Information:\r\n");
    vga_print("- CPU: Intel x86\r\n");
    vga_print("- Memory: Protected Mode\r\n");
    vga_print("- Version: 0.1\r\n");
    vga_print("\r\n");
    vga_print("Boot completed at address: ");
    vga_print_int((int)kernel_main);
    vga_print("\r\n");
    
    /* Infinite loop */
    while (1) {
        __asm__ volatile ("hlt");
    }
}
