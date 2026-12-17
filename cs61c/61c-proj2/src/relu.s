.globl relu

.text
# ==============================================================================
# FUNCTION: Performs an inplace element-wise ReLU on an array of ints
# Arguments:
#   a0 (int*) is the pointer to the array
#   a1 (int)  is the # of elements in the array
# Returns:
#   None
# Exceptions:
#   - If the length of the array is less than 1,
#     this function terminates the program with error code 36
# ==============================================================================
relu:
    # Prologue
    addi sp,sp ,-12
    sw ra, 0(sp)
    sw s1,4(sp)
    sw a0,8(sp)


    mv s1, a1
    li t0,1
    blt s1,t0,error
    li t1,0

#s1 count
#t1 i
loop_start:
    beq t1,s1,loop_end
    lw t2,0(a0)
    addi t1,t1,1
    blt t2,x0,loop_continue
    addi a0,a0 ,4
    j loop_start

loop_continue:
    sw x0,0(a0)
    addi a0,a0,4
    j loop_start



loop_end:
    lw ra, 0(sp)
    lw s1 , 4(sp)
    lw a0,8(sp)
    addi sp,sp ,12


    # Epilogue


    jr ra

error:
    li a0,36
    j exit