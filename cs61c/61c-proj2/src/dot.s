.globl dot

.text
# =======================================================
# FUNCTION: Dot product of 2 int arrays
# Arguments:
#   a0 (int*) is the pointer to the start of arr0
#   a1 (int*) is the pointer to the start of arr1
#   a2 (int)  is the number of elements to use
#   a3 (int)  is the stride of arr0
#   a4 (int)  is the stride of arr1
# Returns:
#   a0 (int)  is the dot product of arr0 and arr1
# Exceptions:
#   - If the number of elements to use is less than 1,
#     this function terminates the program with error code 36
#   - If the stride of either array is less than 1,
#     this function terminates the program with error code 37
# =======================================================
dot:
    li t5,1
    blt a2,t5, error36
    blt a3,t5,error37
    blt a4,t5,error37

    li t2,0
    slli t3,a3,2
    slli t4,a4,2

loop_start:
    lw t0 ,0(a0)
    lw t1 ,0(a1)
    mul t0 , t1,t0
    add t2,t2,t0

    add  a0, a0, t3          # advance arr0 pointer by byte stride
    add  a1, a1, t4          # advance arr1 pointer by byte stride
    addi a2, a2, -1          # decrement remaining elements count
    bne  a2, x0, loop_start



loop_end:
    mv a0,t2
    jr ra

error36:
    li a0,36
    j exit
error37:
    li a0,37
    j exit