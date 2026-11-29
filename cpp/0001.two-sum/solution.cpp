// Created by Bob at 2026/11/29 09:08
// leetgo: 1.5.2
// https://leetcode.com/problems/two-sum/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {

		if (nums.size() < 10) {

			for (int i = 0; i < std::ssize(nums); ++i) {
	            for (int j = i + 1; j < std::ssize(nums); ++j) {
    	            if (nums[i] + nums[j] == target) {
						return {i, j};
					}
				}
			}

		} else {
	        auto map = std::unordered_map<int, int>{};

			for (int i = 0; i < std::ssize(nums); ++i) {
				auto const num = nums[i];

				if (auto itr = map.find(num); itr != map.end())
					return {itr->second, i};

				map.emplace(target - num, i);
			}

		}

    
        return {};
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> nums = LeetCodeIO::deserialize<vector<int>>(cin);
		int target = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.twoSum(nums, target);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
