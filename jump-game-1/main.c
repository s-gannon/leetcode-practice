#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define sizearr(arr) sizeof(arr) / sizeof(arr[0])

int comp(const void * a, const void * b) {
    return (*(int *)b - *(int *)a);
}

bool canJumpRecursive(int* nums, int numsSize, int pos, int depth){
    #ifdef DEBUG_STATEMENTS
        printf("[DEBUG] Depth of %d\n", depth);
        printf("[DEBUG] Position of %d\n", pos);
    #endif
    int last_pos = (numsSize - 1); //this is the last position of the array
    int temp_arr_size = nums[pos]; // how many additional positions we can reach from here

    if(temp_arr_size == 0)
        return false;

    int * temp_arr = calloc(temp_arr_size, sizeof(int)); // new array to sort

    if(depth > 20){ // safety in case we get out of hand
        return false;
    }
    
    if((pos == last_pos) || ((pos + nums[pos]) >= last_pos)){ // we're at the last position of the array, we've made it OR we can make it to the last position from here
        return true;
    }

    int arr_pos = 0;
    for(int i = pos + 1; i <= (pos + nums[pos]); i++){
        temp_arr[arr_pos++] = nums[i];
    }

    qsort(temp_arr, temp_arr_size, sizeof(int), comp);

    for(int i = 0; i < temp_arr_size; i++){
        if(canJumpRecursive(nums, numsSize, pos + temp_arr[i], depth + 1)){
            free(temp_arr);
            return true;
        }
    }

    free(temp_arr);
    return false;
}

bool canJump(int* nums, int numsSize){
    return canJumpRecursive(nums, numsSize, 0, 0);
}

int main(void){
    int arr[] = {3,0,8,2,0,0,1};

    if(canJump(arr, sizearr(arr))){
        printf("Yes\n");
    }
    else{
        printf("No\n");
    }

    return 0;
}
