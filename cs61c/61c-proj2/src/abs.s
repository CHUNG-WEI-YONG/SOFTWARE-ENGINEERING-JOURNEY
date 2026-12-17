.globl abs

.text
# =================================================================
# FUNCTION: Given an int return its absolute value.
# Arguments:
#   a0 (int*) is a pointer to the input integer
# Returns:
#   None
# =================================================================
abs:
    # Prologue
    addi sp ,sp,-8
    sw ra 4(sp)
    sw s1 0(sp)

    # PASTE HERE
    lw s1 ,0(a0)
    srli t0,s1,31
    beq t0,x0,end
    addi s1,s1,-1
    xori s1,s1,-1
    sw s1,0(a0)

    # Epilogue
end:
    lw ra ,4(sp)
    lw s1 ,0(sp)
    addi sp, sp,8
    jr ra
