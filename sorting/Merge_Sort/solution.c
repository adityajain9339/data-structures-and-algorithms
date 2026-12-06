#include <stdio.h>

/* Merges two sorted arrays a (size m) and b (size n) into result array c */
void mergeSortedArrays(int a[], int m, int b[], int n, int c[]) {
    int i = 0, j = 0, k = 0;

    /* Compare elements and place the smaller one into c */
    while (i < m && j < n) {
        if (a[i] <= b[j]) {
            c[k++] = a[i++];
        } else {
            c[k++] = b[j++];
        }
    }

    /* Copy any remaining elements from a */
    while (i < m) {
        c[k++] = a[i++];
    }

    /* Copy any remaining elements from b */
    while (j < n) {
        c[k++] = b[j++];
    }
}

/* Helper to print an array */
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int a[] = {1, 3, 5, 7, 9};
    int b[] = {2, 4, 6, 8, 10, 12};
    int c[11];  /* size = m + n */

    printf("Array a: ");
    printArray(a, 5);

    printf("Array b: ");
    printArray(b, 6);

    mergeSortedArrays(a, 5, b, 6, c);

    printf("Merged sorted array: ");
    printArray(c, 11);

    return 0;
}