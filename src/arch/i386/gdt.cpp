#include <grace/gdt.hpp>

#ifndef __i386__
#error Loading GDT is currently only supported for i386 architecture :(
#endif

extern "C" void flush_temp_gdt__(void* gdt_ptr);
extern "C" void gdt_flush__(
    void* gdt_ptr,
    uint16_t ds,
    uint16_t fs,
    uint16_t gs,
    uint16_t ss
);
extern void* load_segments_ptr;

namespace
{
    struct pointer
    {

        // Size of GDT
        uint16_t limit;

        // Base address of GDT
        uint32_t base;
    }
    __attribute__((packed));
}

pointer gdt_ptr;

namespace grace::gdt
{
    void flush(
        const entry* entries,
        size_t count,
        uint16_t cs,
        uint16_t ds,
        uint16_t fs,
        uint16_t gs,
        uint16_t ss
    )
    {

        // First, stop interrupts, or things may go wrong
        asm volatile("cli");

        // Setup a temporary GDT so that the kernel can write code and execute
        // that itself
        entry temp_gdt[3];
        temp_gdt[1] = grace::gdt::entry(0, 0xffffffff, true, true, false);
        temp_gdt[2] = grace::gdt::entry(0, 0xffffffff, false, true, false);
        pointer temp_ptr = {
            static_cast<uint16_t>(sizeof(temp_gdt) * 3 - 1),
            reinterpret_cast<uint32_t>(temp_gdt)
        };
        flush_temp_gdt__(&temp_ptr);

        // Change the segment value of the ljmp instruction, allowing the kernel
        // to set the cs register at runtime
        *reinterpret_cast<uint16_t*>(static_cast<uint8_t*>(load_segments_ptr) + 5) = cs;

        // Load the actual GDT
        gdt_ptr = {
            static_cast<uint16_t>(sizeof(entry) * count - 1),
            reinterpret_cast<uint32_t>(entries)
        };
        gdt_flush__(&gdt_ptr, ds, fs, gs, ss);
    }
}
