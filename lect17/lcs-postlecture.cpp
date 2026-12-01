//lcs.cpp
//Leetcode problem: https://leetcode.com/problems/longest-consecutive-sequence/description/

/*
Approach 1: Sort the vector
Sort the array.
Iterate from index 0 to n-2:
if next element is a duplicate, skip
else if next number is exactly +1 (consecutive), extend the streak by 1
if there is a gap, record the maximum streak so far and reset the streak
Return the maximum streak seen.


Approach 2: Use a data structure that stores elements in order (set).
Insert all numbers into a set.
Iterate through the set in order.
For each element:
    if a consecutive element exists in the set, update the streak by 1
    else record the max streak and reset the streak
Return the maximum streak seen.

Approach 3: Hop through consecutive elements in a hashtable.
Put all numbers in an unordered_set.
Iterate through the unordered_set.
Only when (num - 1) is not in the set (start of a sequence):
    hop through consecutive elements, counting the length of the walk
    when a gap is reached, record the max streak, then reset the streak
Return the maximum length.


Approach 4: Similar to approach 3 but recursive.
Put all numbers in an unordered_set.

Define:
lcs(key) = 0 if key is not in the set
= 1 + lcs(key + 1) otherwise

Iterate through the set.
Only when (key - 1) is not in the set (start of a sequence):

call lcs(key)
Return the maximum length returned.

*/

class Solution {
public:
      int lcs(int key, unordered_set<int>& S){
            if (S.count(key) == 0) return 0;
            return 1 +lcs(key + 1, S);
      }

      int longestConsecutive(vector<int>& nums){
        // Approach 4 
        /* Define lcs(key, S) this recursively
           return the length of the longest consecutive sequence starting at key, given the hashtable S
           
           lcs(key, S)  =   0, if key does not exsit in S
                        =   1  + lcs( key + 1, S ), otherwise
        */

        /* Put all the elements in an unordered_set (S)
           Iterate through the  unordered_set
           If the element is at the start of a streak,
              find the lcs(elem, S), and update maxlen
            return the maxlen
        */
        std::unordered_set<int> S(nums.begin(), nums.end());
        int maxLen = 0;
        for (int num : S) {
            // Check that you are at the beginning of a streak
            if (S.count(num - 1) == 0){
                // Start of a streak!
                maxLen = std::max(maxLen, lcs(num, S));
            }
          
        }
        return maxLen;
      }
      int longestConsecutive_v3(vector<int>& nums) {
        /* Approach 3: Hop through consecutive elements in a hashtable.
            Put all numbers in an unordered_set.
            Iterate through the unordered_set.
            Only when (num - 1) is not in the set (start of a sequence):
                hop through consecutive elements, counting the length of the walk
                when a gap is reached, record the max streak, then reset the streak
            Return the maximum length.
        */
        
        // O(n) average because every number is examined no more than two times

        std::unordered_set<int> s(nums.begin(), nums.end());
        int maxLen = 0;
        for (int num : s) {
            int seqLen = 1;
            int current = num;
            // Check that you are at the beginning of a streak
            if (s.count(current - 1) == 0){
                // Start of a streak!
                while (s.count(current + 1)) {
                    current++;
                    seqLen++;
                }

            }
          
            maxLen = std::max(maxLen, seqLen);
        }
        return maxLen;

        
    }
      int longestConsecutive_v2(vector<int>& nums) {
        /* Approach 2: Use a data structure that stores elements in order (set).
            Insert all numbers into a set.
            Iterate through the set in order.
            For each element:
                if a consecutive element exists in the set, update the streak by 1
                else record the max streak and reset the streak
            Return the maximum streak seen.
        */
        if(nums.size() == 0) return 0;
        set<int> S(nums.begin(), nums.end()); // n insertions into a balanced BST - O(nlogn)
        int seqlen = 1;
        int result = 0;
        for (auto num : S){ // O(n)
            if(S.count(num + 1) == 1){
                seqlen++;
            }else{
                result = max(result, seqlen);
                seqlen = 1;
            }
        } 
       result = max(result, seqlen);
       return result;
        
    }
    int longestConsecutive_v1(vector<int>& nums) {
        /* Approach 1
        1. Sort the vector
        2. Iterate through the indices 0 : n - 2
           if the next element is a duplicate, continue (skip)
           else if the next element is exactly + 1 (consecutive), then extend the streak length by 1
           else (there is a gap) record the streak length  (by updating maxlen) and reset the streaklength to  1
        3. update and return the max length
        */
        if(nums.size() == 0) return 0;
        std::sort(nums.begin(), nums.end()); // O(nlogn)
        int seqlen = 1;
        int result = 0;
        for (int i = 0; i < nums.size() - 1 ; i++){
            if(nums[i] == nums[i+1]){
                continue;
            }else if(nums[i] + 1 == nums[i+1]){
                seqlen++;
            }else{
                result = max(result, seqlen);
                seqlen = 1;
            }
        } 
       result = max(result, seqlen);
       return result;
        
    }
};