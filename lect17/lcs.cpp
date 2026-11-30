//lcs.cpp
//Leetcode problem: https://leetcode.com/problems/longest-consecutive-sequence/description/

class Solution {
public:

    int longestConsecutive(vector<int>& nums) {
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

        // Optimize this code that uses a hashtable
    int longestConsecutive_v2(const std::vector<int>& nums) {
        std::unordered_set<int> s(nums.begin(), nums.end());
        int maxLen = 0;
        for (int num : s) {
            int seqLen = 1;
            int current = num;
            // Check for consecutive numbers after current
            while (s.count(current + 1)) {
                current++;
                seqLen++;
            }
            maxLen = std::max(maxLen, seqLen);

            
        }
        return maxLen;
    }
};