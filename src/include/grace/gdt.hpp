#pragma once

#include <stdint.h>
#include <stddef.h>

namespace grace
{
    namespace gdt
    {

        /**
         * @brief Structure for a GDT entry
         *
         * @details @rst
         *
         * This structure holds a GDT entry in a format that is understood by
         * processor natively. The processor can read the GDT entry store in
         * this structure directly without any encoding. Pointer to a GDT entry
         * can also be casted to a pointer of this structure to inspect and
         * modify the entry directly.
         *
         * @endrst
         */
        struct entry
        {
        private:

            // The lower 16 bit of limit
            uint16_t limit_low__:16;

            // The lower 24 bit of base
            uint32_t base_low__:24;

            // Access bit, automatically set to true by CPU when the segment is
            // accessed (set to false initially)
            volatile bool accessed__:1;

            // Read bit for code segments, write bit for data segments
            bool rw_bit__:1;

            // Direction bit for data segments, conforming bit for code segments
            bool dc_bit__:1;

            // Whether the segment is executable
            bool executable__:1;

            // Descriptor type, always 1 or true
            bool descriptor_type__:1;

            // Privilege level of descriptor
            uint8_t privilege_level__:2;

            // Whether the segment is present
            bool segment_present__:1;

            // Higher 4 bit of limit
            uint8_t limit_high__:4;

            // Available for system use
            volatile bool system_use__:1;

            // Whether the segment is a long mode (x86_64) code segment
            bool long_mode_cs__:1;

            // Size bit, false or 0 means 16 bit protected mode, true or 0 means
            // 32 bit protected mode
            bool size_bit__:1;

            // Granularity
            bool granularity__:1;

            // Higher 8 bit of base
            uint8_t base_high__:8;

        public:

            /**
             * @brief Constructs new a GDT entry
             *
             * @details @rst
             *
             * This constructor constructs a new null GDT entry.
             *
             * @endrst
             */
            entry();

            /**
             * @brief Constructs a new GDT entry object
             *
             * @details @rst
             *
             * This constructor constructs a new GDT entry with given
             * parameters. For detailed description for parameters, see Intel
             * manual.
             *
             * @endrst
             *
             * @param base the base address of the segment
             * @param limit the limit of the segment, or the segments length
             * @param executable whether data the segment is executable,
             * ``true`` for code segments, ``false`` for data segments
             * @param rw_bit determines whether the segment readable if
             * ``executable`` param set to ``true``, otherwise determines
             * whether the segment is writable. (Reading is always allowed for
             * a data segment and writing is never allowed for a code segment)
             * @param dc_bit determines whether the segment is conforming if
             * parameter ``executable`` is set to ``true``, otherwise whether
             * the segment grows up (when set to ``false``) or down (when set to
             * ``true``).
             * @param privilege_level privilege level of segment, the ring from
             * where the segment can be accessed
             * @param size_bit the size of bit of the segment, 0 or ``false``
             * means 16 bit protected mode, 1 or ``true`` means 32 bit protected
             * mode
             * @param long_mode determines whether the segment is a long mode
             * code, non effective when segment is not executable
             * @param present whether the segment is present, should be ``true``
             * unless there any specific reason for setting to ``false``
             */
            entry(
                uint32_t base,
                uint32_t limit,
                bool executable,
                bool rw_bit,
                bool dc_bit,
                uint8_t privilege_level = 0,
                bool size_bit = 1,
                bool long_mode = 0,
                bool present = true
            );

            /**
             * @brief Returns the base of the segment
             *
             * @return the base of the segment
             */
            uint32_t base() const;

            /**
             * @brief Sets the base of the segment
             *
             */
            void base(uint32_t value);

            /**
             * @brief Returns the limit of the segment
             *
             * @return the limit of the segment
             */
            uint32_t limit() const;

            /**
             * @brief Sets the limit of the segment
             *
             */
            void limit(uint32_t value);

            /**
             * @brief Returns whether the segment is executable
             *
             * @return whether the segment is executable
             */
            bool executable() const;

            /**
             * @brief Sets whether the segment is executable
             *
             */
            void executable(bool value);

            /**
             * @brief Returns the privilege level of the segment
             *
             * @return the privilege level of the segment
             */
            uint8_t privilege_level() const;

            /**
             * @brief Sets the privilege level of the segment
             *
             */
            void privilege_level(uint8_t level);

            /**
             * @brief Returns the RW bit of the segment
             *
             * @return the RW bit of the segment
             */
            bool rw_bit() const;

            /**
             * @brief Sets the RW bit of the segment
             *
             */
            void rw_bit(bool value);

            /**
             * @brief Returns the DC bit of the segment
             *
             * @return the DC bit of the segment
             */
            bool dc_bit() const;

            /**
             * @brief Sets the DC bit of the segment
             *
             */
            void dc_bit(bool value);

            /**
             * @brief Returns the size bit of the segment
             *
             * @return the size bit of the segment
             */
            bool size_bit() const;

            /**
             * @brief Sets the size bit of the segment
             *
             */
            void size_bit(bool value);

            /**
             * @brief Returns whether the segment is readable
             *
             * @return whether the segment is readable
             */
            bool readable() const;

            /**
             * @brief Returns whether the segment is writable
             *
             * @return whether the segment is writable
             */
            bool writable() const;

            /**
             * @brief Returns whether the segment is conforming
             *
             * @return whether the segment is conforming
             */
            bool conforming() const;

            /**
             * @brief Returns the direction of growing (up or down) of the segment
             *
             * @details @rst
             *
             * This returns the direction of growing (up or down) of the
             * segment. If it returns ``false`` or 0, the segment grows
             * downwards, otherwise the segment grows upwards. See
             * https://wiki.osdev.org/Expand_Down#Expand_Down for details.
             *
             * @endrst
             *
             * @return returns ``false`` or 0 when the segment grows downwards,
             * return ``true`` or 1 when the segment grows upwards
             */
            bool direction() const;

            /**
             * @brief Returns whether the segment is accessed by the CPU
             *
             * @return whether the segment is accessed by the CPU
             */
            bool accessed() const;
        }
        #ifndef DOXYGEN_DOCUMENTATION_BUILD
        __attribute__((packed))
        #endif
        ;

        /**
         * @brief Flushes a GDT to CPU
         *
         * @details @rst
         *
         * This function flushes a GDT to CPU. It takes the value of six stack
         * register to set. These are ``cs``, ``ds``, ``fs``, ``gs`` and ``ss``.
         *
         * .. note::
         *
         *      The parameter used to set the above register must be 16 bit data
         *      and have the following format: (PL means privilege level)
         *
         *      .. code-block:: text
         *
         *          15  14  13  12  11  10  9   8   7   6   5   4   3   2   1   0
         *          +---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+
         *          |                   Index of the segment in GDT | 0 |    PL |
         *          +---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+
         *
         * @endrst
         *
         * @param entries pointer to first null entry of GDT entries
         * @param count count of GDT entries
         * @param cs code segment
         * @param ds data segment
         * @param fs general purpose segment
         * @param gs general purpose segment
         * @param ss stack segment
         */
        void flush(
            const entry* entries,
            size_t count,
            uint16_t cs,
            uint16_t ds,
            uint16_t fs,
            uint16_t gs,
            uint16_t ss
        );
    }
}
