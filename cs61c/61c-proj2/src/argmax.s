.globl argmax

.text
# =================================================================
# FUNCTION: Given a int array, return the index of the largest
#   element. If there are multiple, return the one
#   with the smallest index.
# Arguments:
#   a0 (int*) is the pointer to the start of the array
#   a1 (int)  is the # of elements in the array
# Returns:
#   a0 (int)  is the first index of the largest element
# Exceptions:
#   - If the length of the array is less than 1,
#     this function terminates the program with error code 36
# =================================================================
argmax:
    # Prologue
    addi sp,sp,-4
    li t4,1
    blt a1,t4 ,error
    li t0,0
    lw t2,0(a0)
    li t3,0
    


#t0 index
#t2 max
#t3 max index

loop_start:
    beq t0,a1,loop_end
    lw t1, 0(a0)
    blt t2,t1,loop_continue
    addi a0,a0,4
    addi t0,t0,1
    j loop_start




loop_continue:
    mv t3,t0
    mv t2,t1
    addi a0,a0,4
    addi t0,t0,1
    j loop_start


loop_end:
    # Epilogue
    addi sp,sp,4
    mv a0,t3

    jr ra

error:
    li a0,36
    j exit
