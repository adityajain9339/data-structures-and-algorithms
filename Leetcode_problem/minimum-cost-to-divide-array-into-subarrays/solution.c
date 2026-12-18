#include<stdio.h>
#include<limits.h>

long long minimumCost(int* nums, int numsSize, int* cost, int costSize, int k) {
    (void)costSize;
    int n = numsSize;
    long long* s = (long long*)calloc(n + 1, sizeof(long long));
    long long* c = (long long*)calloc(n + 1, sizeof(long long));
    long long* f = (long long*)malloc((n + 1) * sizeof(long long));

    for (int i = 0; i < n; ++i) {
        s[i + 1] = s[i] + nums[i];
        c[i + 1] = c[i] + cost[i];
    }

    f[0] = 0;
    for (int i = 1; i <= n; ++i) {
        f[i] = LLONG_MAX;
        for (int j = 0; j < i; ++j) {
            long long val =
                f[j] + s[i] * (c[i] - c[j]) + 1LL * k * (c[n] - c[j]);
            if (val < f[i]) {
                f[i] = val;
            }
        }
    }

    long long ans = f[n];
    free(s);
    free(c);
    free(f);
    return ans;
}
