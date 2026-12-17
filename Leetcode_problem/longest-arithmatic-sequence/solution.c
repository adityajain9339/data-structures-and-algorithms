// Helper: returns the larger of two ints
int maxInt(int a, int b) {
    return a > b ? a : b;
}

int longestArithmetic(int* nums, int numsSize) {
    int n = numsSize;

    // With 1 or 2 elements, the whole array is already arithmetic.
    if (n <= 2) return n;

    // L[i] = length of longest arithmetic subarray ENDING at i
    // R[i] = length of longest arithmetic subarray STARTING at i
    int* L = (int*)malloc(n * sizeof(int));
    int* R = (int*)malloc(n * sizeof(int));

    // ---- Build L (left to right) ----
    // Differences use long long because nums[i] - nums[i-1] can overflow int.
    L[0] = 1;   // a single element is arithmetic
    L[1] = 2;   // any two elements are arithmetic
    for (int i = 2; i < n; i++) {
        long long d1 = (long long)nums[i] - nums[i - 1];
        long long d2 = (long long)nums[i - 1] - nums[i - 2];
        if (d1 == d2) L[i] = L[i - 1] + 1;  // same difference: extend the run
        else          L[i] = 2;             // new run: nums[i-1], nums[i]
    }

    // ---- Build R (right to left) ----
    R[n - 1] = 1;
    R[n - 2] = 2;
    for (int i = n - 3; i >= 0; i--) {
        long long d1 = (long long)nums[i + 1] - nums[i];
        long long d2 = (long long)nums[i + 2] - nums[i + 1];
        if (d1 == d2) R[i] = R[i + 1] + 1;
        else          R[i] = 2;
    }

    // ---- Case 0: change nothing ----
    int ans = 0;
    for (int i = 0; i < n; i++) ans = maxInt(ans, L[i]);

    // ---- Try changing each index i ----
    for (int i = 0; i < n; i++) {

        // Case 1: change nums[i] to CONTINUE the left run (always possible).
        if (i >= 1) ans = maxInt(ans, L[i - 1] + 1);

        // Case 2: change nums[i] to extend the right run backwards.
        if (i <= n - 2) ans = maxInt(ans, R[i + 1] + 1);

        // Case 3: nums[i] becomes the MIDDLE joining left and right runs.
        if (i >= 1 && i <= n - 2) {
            long long diff = (long long)nums[i + 1] - nums[i - 1];

            // The new value must be an integer, so diff must be even.
            if (diff % 2 == 0) {
                long long d = diff / 2;

                // Left side counts fully only if its own difference is d
                // (or it is a single element). Otherwise only nums[i-1] counts.
                int left = 1;
                if (i - 1 == 0 || (long long)nums[i - 1] - nums[i - 2] == d)
                    left = L[i - 1];

                // Right side: same idea.
                int right = 1;
                if (i + 1 == n - 1 || (long long)nums[i + 2] - nums[i + 1] == d)
                    right = R[i + 1];

                // left run + changed element + right run
                ans = maxInt(ans, left + 1 + right);
            }
        }
    }

    // Free the memory we allocated.
    free(L);
    free(R);

    return ans;
}