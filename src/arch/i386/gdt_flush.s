.type flush_temp_gdt__, @function
.global flush_temp_gdt__
flush_temp_gdt__:
    mov 4(%esp), %eax
    lgdt (%eax)

    // Set the 'cs' register and jmp to load segment. For the explanation of
    // this instruction, see
    // <https://stackoverflow.com/questions/23978486/far-jump-in-gdt-in-bootloader>.
    ljmp $0x8, $load_temp_segments

load_temp_segments:
    mov $0x10, %ax
    mov %ax, %ds
    mov %ax, %fs
    mov %ax, %gs
    mov %ax, %ss

    ret

.type gdt_flush__, @function
.global gdt_flush__
gdt_flush__:
    mov 4(%esp), %eax
    lgdt (%eax)

    jmp load_segments

.type load_segments_ptr, @object
.global load_segments_ptr
load_segments_ptr:
    .long load_segments

load_segments:

    // Dummy segment, replaced with actual the code segment at runtime
    ljmp $0x0, $load_other_segments

load_other_segments:
    mov 8(%esp), %ax
    mov %ax, %ds
    mov 12(%esp), %ax
    mov %ax, %fs
    mov 16(%esp), %ax
    mov %ax, %gs
    mov 20(%esp), %ax
    mov %ax, %ss

    ret
