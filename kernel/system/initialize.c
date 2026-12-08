#include <barelib.h>
#include <bareio.h>
#include <interrupts.h>

void display_kernel_info(void) {
    kprintf("Kernel start: %x\n", (unsigned long)&text_start);
    kprintf("--Kernel size: %d\n", (int)(&data_start - &text_start));
    kprintf("Globals start: %x\n", (unsigned long)&data_start);
    kprintf("Heap/Stack start: %x\n", (unsigned long)&mem_start);
    kprintf("--Free Memory Available: %d\n", (int)(&mem_end - &mem_start));
}

void initialize(void) {
    init_uart();
    init_interrupts();
}
