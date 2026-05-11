.section .data
a: .byte 1, 4, 3, 2
l: .byte 4
result: .byte 0

.section .text
.global main

main:
    ldi r26, lo8(a)
    ldi r27, hi8(a)

    lds r18, l        ; loop counter
    ld r17, X+        ; r17 = first element (initial max)

    dec r18

loop:
    ld r16, X+        ; load next element

    cp r17, r16       ; compare max vs current
    brsh skip_update  ; if max >= current, skip

    mov r17, r16      ; update max

skip_update:
    dec r18
    cpi r18, 0
    brne loop

loop_end:
    sts result, r17
    ret

.end