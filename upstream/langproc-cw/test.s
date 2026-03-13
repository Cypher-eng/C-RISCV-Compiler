.text
.globl f
f:
addi sp, sp, -32
sw ra, 28(sp)
sw s0, 24(sp)
addi s0, sp, 32
li t0, 5
    sw t0, -4(s0)
li t0, 0
    sw t0, -8(s0)
.L0:
lw t0, -4(s0)
beq t0, zero, .L1
lw t0, -4(s0)
addi sp, sp, -4
sw t0, 0(sp)
li t0, 3
lw t1, 0(sp)
addi sp, sp, 4
sub t0, t1, t0
beq t0, zero, .L2
lw t0, -8(s0)
addi sp, sp, -4
sw t0, 0(sp)
lw t0, -4(s0)
lw t1, 0(sp)
addi sp, sp, 4
add t0, t1, t0
sw t0, -8(s0)
j .L3
.L2:
.L3:
lw t0, -4(s0)
addi sp, sp, -4
sw t0, 0(sp)
li t0, 1
lw t1, 0(sp)
addi sp, sp, 4
sub t0, t1, t0
sw t0, -4(s0)
j .L0
.L1:
lw t0, -8(s0)
mv a0, t0
j .Lreturn_f
.Lreturn_f:
lw ra, 28(sp)
lw s0, 24(sp)
addi sp, sp, 32
ret
