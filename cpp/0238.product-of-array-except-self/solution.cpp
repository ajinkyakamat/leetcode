// Created by Bob at 2026/12/02 13:26
// leetgo: 1.5.2
// https://leetcode.com/problems/product-of-array-except-self/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    vector<int> productExceptSelf(vector<int>& nums) {

        auto result = std::vector<int>(nums.size(), 1);
        auto indices = std::views::iota(std::size_t{}, nums.size());

        auto multiply_prefix = [&, prefix = 1](auto i) mutable {
            result[i] *= prefix;
            prefix *= nums[i];
        };

        std::ranges::for_each(indices, multiply_prefix);
        std::ranges::for_each(indices | std::views::reverse, multiply_prefix);

        return result;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> nums = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.productExceptSelf(nums);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
