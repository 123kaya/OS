.equ MODE_USR, 0x10

.section .startup, "x"
.global _Reset
_Reset:
	push {lr}
    	msr cpsr_c, MODE_USR
	mov sp, r0
	bl main
	mov r0, #0x70
	swi 0xff
	mov pc, lr
