class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {

        // Step 1: Create a hash map to store value -> index
        unordered_map<int, int> mp;

        // Store the initial positions of all elements
        for (int i = 0; i < nums.size(); i++) {
            mp[nums[i]] = i;
        }

        // Step 2: Process every replacement operation
        for (auto& op : operations) {

            int oldValue = op[0];
            int newValue = op[1];

            // Find the index of the old value
            int idx = mp[oldValue];

            // Update the element in the original array
            nums[idx] = newValue;

            // Remove the old value from the hash map
            mp.erase(oldValue);

            // Store the new value with the same index
            mp[newValue] = idx;
        }

        return nums;
    }
};

/*
APPROACH:
1. Create a hash map:
      mp[value] = index

   It stores the current index of every element.

2. INITIALIZATION:
   - Traverse nums.
   - Store each element and its index in the hash map.

3. PROCESS OPERATIONS:
   - Traverse every replacement operation.
   - Extract:
       oldValue = operations[i][0]
       newValue = operations[i][1]

4. FIND INDEX:
   - Use mp[oldValue] to directly find its index.
   - Store the index in idx.

5. UPDATE ARRAY:
   - Replace nums[idx] with newValue.

6. UPDATE HASH MAP:
   - Remove the old mapping using mp.erase(oldValue).
   - Insert the new mapping:
       mp[newValue] = idx

7. Return the updated nums array.

WHY THIS WORKS:
Instead of searching the entire array for every operation,
we maintain a mapping between each value and its index.

Whenever a value is replaced:
   - Its array position remains unchanged.
   - Only its value changes.
   - Therefore, the new value can reuse the old value's index.

By updating the hash map after every operation,
it always contains the current value-to-index relationship.

This allows us to find an element's index in O(1)
average time instead of performing a linear search.

DRY RUN:
Input:
nums = [1, 2, 4, 6]

operations = [
    [1, 3],
    [4, 7],
    [6, 1]
]

STEP 1: BUILD HASH MAP

   nums = [1, 2, 4, 6]

   Hash Map:
      1 -> 0
      2 -> 1
      4 -> 2
      6 -> 3

STEP 2: PROCESS OPERATIONS

OPERATION 1: 1 -> 3

   oldValue = 1
   newValue = 3

   Find index:
      mp[1] = 0

   Update array:
      nums[0] = 3

   Update hash map:
      Remove 1 -> 0
      Insert 3 -> 0

   nums = [3, 2, 4, 6]

   Hash Map:
      3 -> 0
      2 -> 1
      4 -> 2
      6 -> 3

OPERATION 2: 4 -> 7

   oldValue = 4
   newValue = 7

   Find index:
      mp[4] = 2

   Update array:
      nums[2] = 7

   Update hash map:
      Remove 4 -> 2
      Insert 7 -> 2

   nums = [3, 2, 7, 6]

   Hash Map:
      3 -> 0
      2 -> 1
      7 -> 2
      6 -> 3

OPERATION 3: 6 -> 1

   oldValue = 6
   newValue = 1

   Find index:
      mp[6] = 3

   Update array:
      nums[3] = 1

   Update hash map:
      Remove 6 -> 3
      Insert 1 -> 3

   nums = [3, 2, 7, 1]

   Hash Map:
      3 -> 0
      2 -> 1
      7 -> 2
      1 -> 3

Output:
   [3, 2, 7, 1]

COMPLEXITY:
Let:
   n = Number of elements in nums.
   m = Number of operations.

Time Complexity:
   - Building the hash map: O(n)
   - Processing each operation: O(1) average
   - Processing all operations: O(m) average
   - Overall: O(n + m) average

Space Complexity:
   - Hash map stores n elements.
   - Overall: O(n)

PATTERN:
Hash Map + Value-to-Index Mapping + Direct Lookup
*/