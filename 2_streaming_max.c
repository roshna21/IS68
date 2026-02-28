
#include <stdio.h>
#include <stdlib.h>

void slidingWindowMax(int arr[], int n, int k) {
    int *deque = (int*)malloc(n * sizeof(int));
    int front = 0, back = -1;

    for (int i = 0; i < n; i++) {

        while (front <= back && deque[front] <= i - k)
            front++;

        while (front <= back && arr[deque[back]] <= arr[i])
            back--;

        deque[++back] = i;

        if (i >= k - 1)
            printf("%d ", arr[deque[front]]);
    }
    printf("\n");
}

int main() {
    int arr[] = {1, 3, -1, -3, 5, 3, 6, 7};
    int n = sizeof(arr)/sizeof(arr[0]);
    int k = 3;

    slidingWindowMax(arr, n, k);
    return 0;
}