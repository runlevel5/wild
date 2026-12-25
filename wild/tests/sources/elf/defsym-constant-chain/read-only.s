.section .rodata, "a"
.balign 8

.globl chained_value
chained_value:
.quad chained

.globl offset_value
offset_value:
.quad offset

.section .note.GNU-stack, "", %progbits
