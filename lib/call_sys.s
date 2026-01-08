.section .text, "x"
.global call_sys
call_sys:
	push {lr}
	mov r3,sp
	swi 0xff
	mov r0, #5
	mov pc, lr
