#include <vector>
#include <iostream>
#include <algorithm>

class Solution {
public:
    vector<int> maxNumber(std::vector<int>& nums1, std::vector<int>& nums2, int k) {
        std::vector<int> best;
        for (int i = std::max(0, k - (int)nums2.size()); i <= std::min(k, (int)nums1.size()); ++i) {
            std::vector<int> sub1 = maxSubarray(nums1, i);
            std::vector<int> sub2 = maxSubarray(nums2, k - i);
            best = std::max(best, mergeArrays(sub1, sub2));
        }
        return best;
    }

    std::vector<int> maxSubarray(vector<int>& nums, int len) {
        std::vector<int> result;
        int drop = nums.size() - len;
        for (int num : nums) {
            while (!result.empty() && drop > 0 && result.back() < num) {
                result.pop_back(); drop--;
            }
            result.push_back(num);
        }
        result.resize(len);
        return result;
    }

    vector<int> mergeArrays(std::vector<int>& nums1, std::vector<int>& nums2) {
        std::vector<int> result;
        auto it1 = nums1.begin(), it2 = nums2.begin();
        while (it1 != nums1.end() || it2 != nums2.end()) {
            if (std::lexicographical_compare(it1, nums1.end(), it2, nums2.end())) {
                result.push_back(*it2); ++it2;
            } else {
                result.push_back(*it1); ++it1;
            }
        }
        return result;
    }
};