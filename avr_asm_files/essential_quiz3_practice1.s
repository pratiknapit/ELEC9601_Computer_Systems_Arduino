.section .data
    x: .byte 4 ; x = 4
    y: .byte 10 ; y = 10
    a: .byte 2, 19 ; a = [2, 19]
    n1: .space 1 ; n1 = None
    n2: .space 2 ; n2 = None

.section .text
.global asm_function

asm_function:
    lds r18, x ; r18 = x = 4
    lds  r19, y ; r19 = y = 10

    lsl r18 ; r18 = r18 * 2 = 8

    mov r20, r18; r20 = r18 = 8

    inc r20; r20 = r20 + 1 = 9

    ldi r27, hi8(a) ; X = &a[0]
    ldi r26, lo8(a)

    cp r20, r19 ; 
    brsh else_code ; branches if r20 >= r19

if_code:
    inc r26 ; X = &a[1]
    ld r21, X ; ld indirect using mem address in X -> r21 = a[1] = 19
    jmp after_if_1

else_code:
    ld r21, X ; r21 = a[0] = 2

after_if_1:

    add r19, r21 ; r19 = r19 + r21
    dec r19; r19 -= 1 
    sts n1, r21; store direct to data space -> n1 = r21

    ldi r21, 0 ; r21 = 0
    
    
    cpi r19, 15 ; 
    brne after_if_2 ; branches if r19 != 15 

if_2_code: ; if r19 == 15
    ldi r21, 255 

after_if_2:
        sts n2, r21 ; store at data memory location n2 the value of r21
        sts x, r18
        sts y, r19
        ret 

.end