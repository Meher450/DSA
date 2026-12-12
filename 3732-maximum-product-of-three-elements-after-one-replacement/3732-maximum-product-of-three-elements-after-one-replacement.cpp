class Solution {
public:
    long long maxProduct(vector<int>& nums) {

        long long a = 0, b = 0;

        for (int i = 0; i < nums.size(); i++) {

            // Consider the absolute value of the current element
            long long x = abs(nums[i]);

            // Update the two largest absolute values
            if (x > a) {
                b = a;
                a = x;
            }
            else if (x > b) {
                b = x;
            }
        }

        // Replace a third element with the maximum allowed value
        return a * b * 100000;
    }
};

/*
APPROACH:
1. We need to maximize the product of three elements after
   replacing exactly one element with a value in [-100000, 100000].

2. Since we can choose the replacement value, we can always
   choose either +100000 or -100000 to make the product positive.

3. Therefore, the problem reduces to finding the two elements
   with the largest absolute values.

4. Traverse the array once and maintain:
   - a = largest absolute value.
   - b = second largest absolute value.

5. Multiply these two values by 100000 to get the answer.


WHY THIS WORKS:
- The replaced element can contribute a maximum absolute value
  of 100000 to the product.
- The other two selected elements should have the largest
  possible absolute values.
- Their signs do not matter because we can choose the sign
  of the replacement to make the final product positive.
- Since nums.length >= 3, there is always a third distinct
  index available for the replacement.

Therefore, the maximum achievable product is:

largestAbsolute * secondLargestAbsolute * 100000


DRY RUN:

Input:
nums = [-5, 7, 0]

Initially:
a = 0, b = 0

Iteration 1:
nums[0] = -5
x = abs(-5) = 5

5 > a:
b = 0
a = 5

Now:
a = 5, b = 0

Iteration 2:
nums[1] = 7
x = abs(7) = 7

7 > a:
b = 5
a = 7

Now:
a = 7, b = 5

Iteration 3:
nums[2] = 0
x = abs(0) = 0

0 is not greater than a or b.

Final:
a = 7
b = 5

Answer:
7 * 5 * 100000 = 3500000


COMPLEXITY:
- Time Complexity: O(n)
  We traverse the array exactly once.

- Auxiliary Space Complexity: O(1)
  We use only two variables to maintain the largest values.


PATTERN:
Greedy + Single Pass + Maintaining Top 2 Values
*/ 