#include <grace/idt.hpp>
#include <grace/vga.h>
#include <grace/utils.h>

namespace
{

    // Structure for holding registers pushed by low-level assembly handler
    struct registers
    {
        uint32_t ds;
        uint32_t edi;
        uint32_t esi;
        uint32_t ebp;
        uint32_t unused__; // Unused
        uint32_t ebx;
        uint32_t edx;
        uint32_t ecx;
        uint32_t eax;
        uint32_t interrupt;
        uint32_t code;
        uint32_t eip;
        uint32_t cs;
        uint32_t eflags;
        uint32_t esp;
        uint32_t ss;
    };

    grace::idt::interrupt_handler handlers[256];
}

namespace grace::idt
{
    void set_handler(uint8_t interrupt, interrupt_handler handler)
    {
        handlers[interrupt] = handler;
    }

    interrupt_handler get_handler(uint8_t interrupt)
    {
        return handlers[interrupt];
    }
}

extern "C" void isr_common__(volatile registers pushed_registers)
{

    // Check if a handler is registered for the interrupt
    if (handlers[pushed_registers.interrupt] != nullptr)
    {

        // Setup the structure to pass to the handler
        grace::idt::registers_t registers =
            {
            static_cast<uint16_t>(pushed_registers.cs),
            static_cast<uint16_t>(pushed_registers.ds),
            static_cast<uint16_t>(pushed_registers.ds),
            static_cast<uint16_t>(pushed_registers.ds),
            static_cast<uint16_t>(pushed_registers.cs),
            pushed_registers.eip,
            pushed_registers.eflags
        };

        // Call the handler
        handlers[pushed_registers.interrupt](
            pushed_registers.interrupt,
            pushed_registers.code,
            registers
        );

        // Update registers
        pushed_registers.cs = registers.cs;
        pushed_registers.ds = registers.ds;
        pushed_registers.eip = registers.eip;
        pushed_registers.eflags = registers.eflags;
    }

    // Otherwise, show "unhandler interrupt" and halt
    else
    {

        // Required to convert "uint8_t" to hexadecimal number
        char hex_digits[] =
            {
            '0', '1', '2', '3', '4', '5', '6', '7', '8',
            '9', 'a', 'b', 'c', 'd', 'e', 'f'
        };

        // Show unhandled interrupt error
        vga_write("unhandled interrupt: 0x", 23);
        vga_putc(hex_digits[pushed_registers.interrupt >> 4 & 0xf]);
        vga_putc(hex_digits[pushed_registers.interrupt & 0xf]);
        vga_putc('\n');
        vga_flush();

        // We don't know what to do, halting CPU is the best solution
        grace_freeze_cpu();
    }
}
