.section .data
a: .byte 9, 11, 11, 9
b: .byte 5, 6, 7, 8
l: .byte 4
result: .space 1

.section .text
.global asm_function

asm_function:
    ldi r26, lo8(a)
    ldi r27, hi8(a)

    ldi r28, lo8(b)
    ldi r29, hi8(b)

    lds r16, l

loop_one:
    ld r17, X+
    ld r18, Y+

    sub r17, r18
    add r19, r17
    
    dec r16
    cpi r16, 0
    breq loop_end

    cpi r17, 5
    breq loop_two 

    jmp loop_one

loop_two:
    ld r17, X+
    ld r18, Y+

    add r17, r18
    add r19, r17

    dec r16
    cpi r16, 0
    breq loop_end
    
    cpi r17, 4
    breq loop_one
    
    jmp loop_two

loop_end:
    sts result, r19
    ret

.end