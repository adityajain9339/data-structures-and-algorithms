#include<stdio.h>
#include<stdlib.h>
int longestSubarray(int* nums, int n) {
    if (n <= 2) return n;
    int *L = malloc(n * sizeof(int));
    int *R = malloc(n * sizeof(int));

    L[0] = 1;
    for (int i = 1; i < n; i++)
        L[i] = (nums[i-1] <= nums[i]) ? L[i-1] + 1 : 1;

    R[n-1] = 1;
    for (int i = n-2; i >= 0; i--)
        R[i] = (nums[i] <= nums[i+1]) ? R[i+1] + 1 : 1;

    int best = 1;
    for (int i = 0; i < n; i++) {
        int len;
        if (i == 0) len = 1 + R[1];
        else if (i == n-1) len = L[n-2] + 1;
        else if (nums[i-1] <= nums[i+1]) len = L[i-1] + 1 + R[i+1];
        else {
            int a = L[i-1] + 1, b = R[i+1] + 1;
            len = a > b ? a : b;
        }
        if (len > best) best = len;
    }
    free(L); free(R);
    return best;
}
int main(){
    int nums[] = {1, 2, 3, 1, 2};
    int numsSize = 5;
    printf("%d \n", longestSubarray(nums, numsSize));
}