#include <grace/gdt.hpp>

#ifndef __i386__
#error Loading GDT is currently only supported for i386 architecture :(
#endif

extern "C" void gdt_flush__(void* gdt_ptr);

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

    pointer gdt_ptr;
}

namespace grace::gdt
{
    void flush(const entry* table, size_t count)
    {
        gdt_ptr =
            {
            static_cast<uint16_t>(sizeof(entry) * count - 1),
            reinterpret_cast<uint32_t>(table)
        };
        gdt_flush__(&gdt_ptr);
    }

    entry* init(bool flush)
    {
        static entry gdt[16];

        gdt[1] = entry(0, 0xffffffff, true, true, false, 0x0);
        gdt[2] = entry(0, 0xffffffff, false, true, false, 0x0);

        for (uint8_t i = 3; i < 16; i++)
        {
            gdt[i] = entry();
        }

        if (flush)
        {
            grace::gdt::flush(gdt, 16);
        }

        return gdt;
    }
}
