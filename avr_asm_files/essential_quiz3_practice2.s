.section .data
    a: .byte 5, 4, 6, 3, 3, 4, 12
    b: .byte 0
    c: .byte 20
    d: .space 07

.section .text
.global asm_function

asm_function:
    ldi r28, lo8(a) ; Y = a[0]
    ldi r29, hi8(a) 

    ldi r30, lo8(d) ; Z = d
    ldi r31, hi8(d)

    ldi r20, 0 ; r20 = 0
    lds r22, b ; r22 = 0
    lds r23, c ; r23 = 20

loop_start:
    inc r20 ; r20 = 1

    ld r21, Y+ ; r21 = 5, Y = a[1]
    add r22, r21 ; r22 = r22 + r21 = 0 + 5 = 5

    cp r22, r23
    brsh loop_end ; if r22 >= r23 then branch -> (5 >= 20)

    st Z+, r21 ; store r21 at Z = d -> d = 5, Z points to location after d

    jmp loop_start

loop_end:
    sub r22, r21 ; r22 = 21 - 3 = 18
    sts b, r22
    sts c, r23

    ret

.end
