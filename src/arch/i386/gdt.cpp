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
    entry::entry()
        : entry(0, 0, 0, 0, 0, 0, 0, 0, 0)
    {}

    entry::entry(
        uint32_t base,
        uint32_t limit,
        bool executable,
        bool rw_bit,
        bool dc_bit,
        uint8_t privilege_level,
        bool size_bit,
        bool long_mode,
        bool present
    )
        : limit_low__(0),
        base_low__(0),
        accessed__(0),
        rw_bit__(rw_bit),
        dc_bit__(dc_bit),
        executable__(executable),
        descriptor_type__(1),
        privilege_level__(privilege_level),
        segment_present__(present),
        limit_high__(0),
        system_use__(0),
        long_mode_cs__(long_mode),
        size_bit__(size_bit),
        granularity__(0),
        base_high__(0)
    {
        this->base(base);
        this->limit(limit);
    }

    uint32_t entry::base() const
    {

        // Combine higher 8 and lower 24 bits, and return
        return base_high__ << 24 | base_low__;
    }

    void entry::base(uint32_t value)
    {
        base_low__ = value & 0xffffff;
        base_high__ = value >> 24 & 0xff;
    }

    uint32_t entry::limit() const
    {

        // Combine higher 4 and lower 16 bits
        uint32_t limit = limit_high__ << 16 | limit_low__;

        // Convert limit info bytes if required
        if (granularity__ == 1)
        {
            limit = limit << 12 | 0xfff;
        }

        return limit;
    }

    void entry::limit(uint32_t value)
    {

        // Change granularity if required
        if (value > 0xfffff)
        {
            granularity__ = 1;
            value >>= 12;
        }

        limit_low__ = value & 0xffff;
        limit_high__ = value >> 16 & 0xf;
    }

    bool entry::executable() const
    {
        return executable__;
    }

    void entry::executable(bool value)
    {
        executable__ = value;
    }

    uint8_t entry::privilege_level() const
    {
        return privilege_level__;
    }

    void entry::privilege_level(uint8_t level)
    {
        privilege_level__ = level & 0b11;
    }

    bool entry::rw_bit() const
    {
        return rw_bit__;
    }

    void entry::rw_bit(bool value)
    {
        rw_bit__ = value;
    }

    bool entry::dc_bit() const
    {
        return dc_bit__;
    }

    void entry::dc_bit(bool value)
    {
        dc_bit__ = value;
    }

    bool entry::size_bit() const
    {
        return size_bit__;
    }

    void entry::size_bit(bool value)
    {
        size_bit__ = value;
    }

    bool entry::readable() const
    {

        // For a segment to be readable, either it must be a data segment (i.e
        // not executable) or the RW bit must be set to 1
        return !executable__ || rw_bit__;
    }

    bool entry::writable() const
    {

        // For a segment to be readable, it must be a data segment (i.e not
        // executable) and the RW bit must be set to 1
        return !executable__ && rw_bit__;
    }

    bool entry::conforming() const
    {

        // A segment is conforming when it is a code segment and it's DC bit is
        // set to 1
        return executable__ && dc_bit__;
    }

    bool entry::direction() const
    {

        // The DC bit of an entry holds the direction only when the segment is a
        // data segment
        return !executable__ && dc_bit__;
    }

    bool entry::accessed() const
    {

        // CPU automatically sets this to true when the segment is accessed
        return accessed__;
    }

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
