    .type idt_flush__, @function
    .global idt_flush__
idt_flush__:

    // Load the IDT pointer and return
    mov 4(%esp), %eax
    lidt (%eax)
    ret
