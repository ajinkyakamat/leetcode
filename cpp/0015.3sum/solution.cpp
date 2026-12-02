// Created by Bob at 2026/11/29 16:21
// leetgo: 1.5.2
// https://leetcode.com/problems/3sum/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

template<
    typename Iterator,
    typename Compare,
    typename Advance,
    typename Retreat,
    typename Emit>
void search_pairs(
    Iterator left,
    Iterator right,
    Compare compare,
    Advance advance,
    Retreat retreat,
    Emit emit)
{
    while (left < right) {
        auto const cmp = compare(*left, *right);

        if (cmp == 0)
            emit(*left, *right);

        if (cmp <= 0)
            advance(left, right);

        if (cmp >= 0 && left < right)
            retreat(right, left);
    }
}

class Solution {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {

        if (nums.size() < 3)
            return {};

        if (nums.size() == 3) {
            if (std::accumulate(nums.begin(), nums.end(), 0) == 0)
                return {nums};

            return {};
        }

		auto result = std::vector<std::vector<int>>{};

        auto is_non_positive = [&](auto i) {
            return nums[i] <= 0;
        };

        auto is_first_occurrence = [&](auto i) {
            return i == 0 || nums[i] != nums[i - 1];
        };

		auto two_sum = [&](auto i) {

            auto const a = nums[i];

			auto advance_distinct = [](auto& itr, auto bound) {
				auto const value = *itr;

				do {
					++itr;
				} while (itr < bound && *itr == value);
	        };

			auto retreat_distinct = [](auto& itr, auto bound) {
				auto const value = *itr;

				do {
					--itr;
				} while (itr > bound && *itr == value);
			};

            search_pairs(
                nums.begin() + i + 1,
                std::prev(nums.end()),
                [a](auto b, auto c) { return (a + b + c) <=> 0; },
                advance_distinct,
                retreat_distinct,
                [&](auto b, auto c) { result.push_back({a, b, c});}
            );
        };

		std::ranges::sort(nums);

        auto candidates =
            std::views::iota(std::size_t{}, nums.size() - 2)
            | std::views::take_while(is_non_positive)
            | std::views::filter(is_first_occurrence);

        std::ranges::for_each(candidates, two_sum);

        return result;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> nums = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.threeSum(nums);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
