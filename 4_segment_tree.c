// 4_segment_tree.c

#include <stdio.h>
#include <limits.h>

#define MAX 100

int tree[4*MAX];

int max(int a, int b) {
    return (a > b) ? a : b;
}

void build(int arr[], int node, int start, int end) {
    if (start == end) {
        tree[node] = arr[start];
    } else {
        int mid = (start + end) / 2;
        build(arr, 2*node, start, mid);
        build(arr, 2*node+1, mid+1, end);
        tree[node] = max(tree[2*node], tree[2*node+1]);
    }
}

void update(int node, int start, int end, int idx, int val) {
    if (start == end) {
        tree[node] = val;
    } else {
        int mid = (start + end)/2;
        if (idx <= mid)
            update(2*node, start, mid, idx, val);
        else
            update(2*node+1, mid+1, end, idx, val);

        tree[node] = max(tree[2*node], tree[2*node+1]);
    }
}

int query(int node, int start, int end, int l, int r) {
    if (r < start || end < l)
        return INT_MIN;

    if (l <= start && end <= r)
        return tree[node];

    int mid = (start + end)/2;
    return max(query(2*node, start, mid, l, r),
               query(2*node+1, mid+1, end, l, r));
}

int main() {
    int arr[] = {1, 3, 5, 7, 9, 11};
    int n = 6;

    build(arr, 1, 0, n-1);

    printf("Max in range (1,4): %d\n", query(1,0,n-1,1,4));

    update(1,0,n-1,1,10);
    printf("After update: %d\n", query(1,0,n-1,1,4));

    return 0;
}