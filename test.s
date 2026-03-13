.text
.globl g
g:
addi sp, sp, -16
sw ra, 12(sp)
sw s0, 8(sp)
addi s0, sp, 16
li t0, 0
mv a0, t0
j .Lreturn_g
.Lreturn_g:
lw ra, 12(sp)
lw s0, 8(sp)
addi sp, sp, 16
ret
