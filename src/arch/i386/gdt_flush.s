.type gdt_flush__, @function
.global gdt_flush__
gdt_flush__:
    mov 4(%esp), %eax
    lgdt (%eax)
    ljmp $0x8, $load_other_segments

load_other_segments:
    mov $0x10, %ax
    mov %ax, %ds
    mov %ax, %fs
    mov %ax, %gs
    mov %ax, %ss
    ret
