.section .data
a: .byte 5 ; address 0x100 with value 5
b: .space 2, 3 ; address 0x101-0x102 initialised with value 3
c: .ascii 'hi' ; address 0x0103
d: .byte 0xAB

.section .text
.global asm_function

asm_function:
lds r18, a ; load from data store (using label a)
lds r19, d

ldi r26, lo8(c) ; load low byte of address c
ldi r27, hi8(c) ; load high byte of address c
ld r17, X ; load value at pointer (address) X 

ret

.end