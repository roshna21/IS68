// 5_bitmask_dp.c

#include <stdio.h>
#include <string.h>
#define MAXN 20
#define INF 1000000

int n;
int cost[MAXN][MAXN];
int dp[1<<MAXN];

int min(int a, int b) {
    return a < b ? a : b;
}

int solve(int mask) {
    int worker = __builtin_popcount(mask);
    if (worker == n)
        return 0;

    if (dp[mask] != -1)
        return dp[mask];

    int ans = INF;

    for (int task = 0; task < n; task++) {
        if (!(mask & (1<<task))) {
            ans = min(ans,
                cost[worker][task] +
                solve(mask | (1<<task)));
        }
    }

    return dp[mask] = ans;
}

int main() {
    n = 3;
    int temp[3][3] = {
        {9, 2, 7},
        {6, 4, 3},
        {5, 8, 1}
    };

    memcpy(cost, temp, sizeof(temp));
    memset(dp, -1, sizeof(dp));

    printf("Minimum Cost: %d\n", solve(0));
    return 0;
}