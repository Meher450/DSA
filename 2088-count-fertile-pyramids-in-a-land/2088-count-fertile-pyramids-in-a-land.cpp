class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        int ans = 0;
        vector<vector<int>> dp(m, vector<int>(n, 0));
        // 1 . Count normal pyramids
        for (int i = m - 1; i >= 0; i--) {
            for (int j = 0; j < n; j++) {
                // Barren cell cannot form a pyramid
                if (grid[i][j] == 0) {
                    dp[i][j] = 0;
                }
                // Fertile cell starts with height 1
                else {
                    dp[i][j] = 1;
                    // Check three supporting cells below
                    if (i + 1 < m && j > 0 && j + 1 < n) {
                        dp[i][j] += min({
                            dp[i + 1][j - 1],
                            dp[i + 1][j],
                            dp[i + 1][j + 1]
                        });
                    }
                    // Exclude single-cell pyramids
                    ans += dp[i][j] - 1;
                }
            }
        }
        // 2. COUNT INVERTED PYRAMIDS
        // Reset DP table
        dp.assign(m, vector<int>(n, 0));
        // Process from top to bottom
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                // Barren cell cannot form a pyramid
                if (grid[i][j] == 0) {
                    dp[i][j] = 0;
                }
                // Fertile cell starts with height 1
                else {
                    dp[i][j] = 1;
                    // Check three supporting cells above
                    if (i > 0 && j > 0 && j + 1 < n) {
                        dp[i][j] += min({
                            dp[i - 1][j - 1],
                            dp[i - 1][j],
                            dp[i - 1][j + 1]
                        });
                    }
                    // Exclude single-cell pyramids
                    ans += dp[i][j] - 1;
                }
            }
        }
        return ans;
    }
};

/*
APPROACH:

We need to count two types of pyramids:
1. Upright pyramids.
2. Inverted pyramids.

A single fertile cell is NOT considered a pyramid.

UPRIGHT PYRAMIDS:

1. Create a 2D DP array initialized with 0.

2. Traverse the grid from bottom to top.

3. If grid[i][j] == 0:
   The cell is barren, so dp[i][j] = 0.

4. Otherwise, initialize dp[i][j] = 1.

5. If the three supporting cells below are available:

   dp[i][j] += min(
       dp[i+1][j-1],
       dp[i+1][j],
       dp[i+1][j+1]
   );

6. Add dp[i][j] - 1 to the answer because
   a single-cell pyramid must not be counted.


INVERTED PYRAMIDS:

1. Reset the DP array.

2. Traverse the grid from top to bottom.

3. If grid[i][j] == 0:
   dp[i][j] = 0.

4. Otherwise, initialize dp[i][j] = 1.

5. If the three supporting cells above are available:

   dp[i][j] += min(
       dp[i-1][j-1],
       dp[i-1][j],
       dp[i-1][j+1]
   );

6. Add dp[i][j] - 1 to the answer.

Finally, return the total count.


WHY THIS WORKS:

The DP value represents the maximum pyramid height
that can be formed with the current cell as its apex.

We use MIN because all three supporting positions
must be able to support the next level.

For example:

Left   = 2
Center = 3
Right  = 1

dp = 1 + min(2, 3, 1)
   = 2

The weakest supporting position limits the pyramid.

The recurrence counts all possible pyramid heights
greater than 1 using dp - 1.

We calculate both orientations separately because
they depend on different rows.


DRY RUN:

Input:

grid = {
    {1, 1, 1},
    {1, 1, 1},
    {1, 1, 1}
};

UPRIGHT DP:

Process from bottom to top.

Bottom row:
1 1 1

Middle row:
1 2 1

Top row:
1 2 1

Upright DP table:

1 2 1
1 2 1
1 1 1

Count:
(2-1) + (2-1) = 2


INVERTED DP:

Process from top to bottom.

Top row:
1 1 1

Middle row:
1 2 1

Bottom row:
1 2 1

Inverted DP table:

1 1 1
1 2 1
1 2 1

Count:
(2-1) + (2-1) = 2


FINAL ANSWER:

Upright pyramids  = 2
Inverted pyramids = 2

Total = 2 + 2 = 4


COMPLEXITY:

Let m = number of rows and n = number of columns.

Time Complexity: O(m * n)

We traverse every cell twice:
once for upright pyramids and once for inverted pyramids.

Space Complexity: O(m * n)

We use a 2D DP array of size m * n.


PATTERN:

2D Dynamic Programming
- Grid DP
- Bottom-up traversal
- Directional DP
- Greedy minimum of three supporting states
*/