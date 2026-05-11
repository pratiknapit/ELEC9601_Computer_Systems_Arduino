.section .data
a: .byte 1
b: .byte 1
c: .byte 1
d: .byte 1

.section .text
.global asm_function

asm_function:
	lds r16, a
	lsl r16
	lsl r16
	inc r16
	sts a, r16
	
	mov r17, r16
	lsl r17
	sts b, r17

	mov r18, r17
	inc r18
	inc r18 
	sts c, r18

	lds r16, a
	lds r18, c
	add r16, r18
	sts d, r16

   	ret

.end
