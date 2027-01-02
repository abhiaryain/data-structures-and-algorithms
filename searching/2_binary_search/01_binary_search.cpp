#include <bits/stdc++.h>
using namespace std;

// Prerequisite:
// Requires a sorted search space.

// Intuition:
// Reduce the search space by half in every iteration.

// ================================================================================================

// Standard Binary Search
//
// Assumptions:
//  1. `nums` is sorted in ascending order.
//
// Implementation Limitations:
//  1. Duplicate `target`: This implementation returns any matching index; does not guarantee the first or last occurrence.
//  2. For descending order, reverse the comparison operators.
//
// SC: O(1)
// TC: O(log n)

class StandardBinarySearch {
 public:
  int search(const vector<int>& nums, int target) {
    int left = 0;
    int right = static_cast<int>(nums.size()) - 1;

    while (left <= right) {
      // Overflow-safe midpoint calculation
      int mid = left + (right - left) / 2;

      if (nums[mid] == target)
        return mid;
      if (nums[mid] < target) // Use `nums[mid] > target` for descending order.
        left = mid + 1;
      else
        right = mid - 1;
    }

    return -1;  // `target` not found
  }
};

// ================================================================================================

// Recursive Binary Search
//
// SC: O(log n)
// TC: O(log n)

class RecursiveBinarySearch {
 private:
  int search(int left, int right, int target, const vector<int>& nums) {
    if (left > right) return -1;
    int mid = left + (right - left) / 2;
    if (nums[mid] == target) return mid;
    if (nums[mid] < target) return search(mid + 1, right, target, nums);
    return search(left, mid - 1, target, nums);
  }

 public:
  int search(const vector<int>& nums, int target) {
    int size = static_cast<int>(nums.size());
    return search(0, size - 1, target, nums);
  }
};

// ================================================================================================

// Lower Bound Binary Search
//
// Assumptions:
//  1. `nums` is sorted in ascending order.
//  2. `target` is guaranteed to exist in `nums`.
//
// Intuition:
//  1. If nums[mid] < target, the target must be strictly to the right of mid.
//  2. Otherwise, the target is at mid or somewhere to its left.
//  3. Continue until left == right, identifying the first occurrence.
//
// Implementation Limitations:
//  1. If duplicates exist, returns the first occurrence.
//  2. If target does not exist, returns its insertion position.
//  3. For descending order, reverse the comparison operators.
//
// SC: O(1)
// TC: O(log n)

class LowerBoundBinarySearch {
 public:
  int search(const vector<int>& nums, int target) {
    int left = 0;
    int right = static_cast<int>(nums.size()) - 1;

    while (left < right) {
      int mid = left + (right - left) / 2;

      if (nums[mid] < target) // Use `nums[mid] > target` for descending order.
        left = mid + 1;
      else
        right = mid;
    }

    return left;
  }
};

// ================================================================================================

// Different ways to calculate the midpoint:
//  1. Standard      : `int mid = (left + right) / 2;`
//  2. Bitwise       : `int mid = (left + right) >> 1;`
//  3. Overflow-safe : `int mid = left + (right - left) / 2;`
//
// Note: 
// Binary Search is not limited to finding an elements in a sorted array. It can also be applied to Binary Search on Answer when the search space has a suitable monotonic property.
