// Created by Bob at 2026/12/02 15:27
// leetgo: 1.5.2
// https://leetcode.com/problems/subarray-sum-equals-k/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int subarraySum(vector<int>& nums, int k) {
        
		struct Counter {

			Counter(std::initializer_list<std::pair<int const, std::size_t>> init)
			: storage{init} {}

            std::unordered_map<int, std::size_t> storage;

            int count(int key) const {
                auto itr = storage.find(key);
                return itr != storage.end() ? itr->second : 0;
            }

            void increment(int key) {
                ++storage[key];
            }
        };

        auto count_subarrays_ending_with = 
			[&, p_right = 0, p_left_candidate_counter = Counter{{0, 1}}]
			(int result, int num) mutable {

				p_right += num;
				
				auto const p_left = p_right - k;
				auto const num_subarray =  p_left_candidate_counter.count(p_left);

				p_left_candidate_counter.increment(p_right);

				return result + num_subarray;
			};

        return std::accumulate(nums.cbegin(), nums.cend(), 0, count_subarrays_ending_with);
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> nums = LeetCodeIO::deserialize<vector<int>>(cin);
		int k = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.subarraySum(nums, k);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
