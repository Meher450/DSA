class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {

        int rows = land.size();
        int cols = land[0].size();

        vector<vector<int>> ans;

        // Traverse every cell in the grid
        for (int r = 0; r < rows; r++) {

            for (int c = 0; c < cols; c++) {

                // If the current cell is farmland,
                // it represents the top-left corner of a new group
                if (land[r][c]) {

                    int r2 = r;
                    int c2 = c;

                    // Find the bottom boundary of the farmland
                    for (; r2 < rows && land[r2][c]; r2++) {

                        // Traverse right to find the right boundary
                        for (c2 = c; c2 < cols && land[r2][c2]; c2++) {

                            // Mark visited farmland as 0
                            // so that we don't process it again
                            land[r2][c2] = 0;
                        }
                    }

                    // Store the coordinates:
                    // {top row, left column, bottom row, right column}
                    ans.push_back({r, c, r2 - 1, c2 - 1});
                }
            }
        }

        return ans;
    }
};


/*
APPROACH:

1. Traverse the entire land grid using two nested loops.

2. Whenever land[r][c] == 1, we have found a new
   farmland group.

3. Since farmland groups are rectangular and non-overlapping,
   the first unvisited cell is the top-left corner.

4. Use two variables:
   - r2: to find the bottom boundary.
   - c2: to find the right boundary.

5. Move downward while the first column of the farmland
   contains 1.

6. For every row, move right while cells contain 1.

7. Mark every visited farmland cell as 0 to avoid
   processing the same group again.

8. Once the boundaries are found, store:

   {r, c, r2 - 1, c2 - 1}

9. Return all farmland coordinates.


WHY THIS WORKS:

- Every farmland group is a rectangle.
- Groups do not overlap.
- The first unvisited farmland cell encountered during
  row-by-row traversal is the top-left corner of its group.
- Moving downward and rightward identifies the rectangle's
  boundaries.
- Marking visited cells as 0 ensures that each group
  is processed only once.

WHY DO WE USE r2 - 1 AND c2 - 1?

Both loops stop when they encounter a boundary or an empty cell.

Therefore:
- r2 points to the first row outside the farmland.
- c2 points to the first column outside the farmland.

The actual bottom-right coordinates are:

Bottom row = r2 - 1
Right column = c2 - 1


DRY RUN:

Input:

land = {
    {1, 0, 0},
    {0, 1, 1},
    {0, 1, 1}
};

Initial grid:

1 0 0
0 1 1
0 1 1


STEP 1:

Start at (0, 0).

land[0][0] = 1

Found a farmland group.

Top-left = (0, 0)

Move downward:
- Row 0 contains farmland.
- Row 1 does not contain farmland in column 0.

Therefore:
r2 = 1

Move right:
- Column 0 contains farmland.
- Column 1 is empty.

Therefore:
c2 = 1

Bottom-right = (r2 - 1, c2 - 1)
             = (0, 0)

Store:
{0, 0, 0, 0}

Mark visited cell as 0.


STEP 2:

Continue traversing.

At cell (1, 1):

land[1][1] = 1

Found another farmland group.

Top-left = (1, 1)

Move downward and rightward:

1 1
1 1

The complete rectangular group is found.

The loops stop at:
r2 = 3
c2 = 3

Bottom-right = (2, 2)

Store:
{1, 1, 2, 2}

Mark all four cells as 0.


FINAL RESULT:

ans = {
    {0, 0, 0, 0},
    {1, 1, 2, 2}
}


COMPLEXITY:

Let m = number of rows and n = number of columns.

Time Complexity: O(m * n)

- The outer loops traverse the grid.
- Each farmland cell is visited and marked as 0 only once.
- The inner loops collectively process each farmland cell
  at most once.

Space Complexity: O(1) auxiliary space

- We modify the input grid directly.
- We use only a few variables.

Output Space: O(k), where k is the number of farmland groups.


PATTERN:

2D Grid Traversal
- Boundary Detection
- In-place Modification
- Rectangle Identification
*/ 