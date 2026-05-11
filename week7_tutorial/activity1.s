.section .data
a: .byte 10
array_b: .byte 5, 10, 15, 20, 25
u: .space 1 // 3 byte ints u, v, w
v: .space 1
w: .space 1
b: .byte 

.byte 41, 15

.section .text
.global asm_function

asm_function:

    ldi     r15, 5 // a=5
    ldi     r16,   // 

    ret


.end