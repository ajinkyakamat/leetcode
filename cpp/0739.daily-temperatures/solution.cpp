// Created by Bob at 2026/12/10 14:19
// leetgo: 1.5.2
// https://leetcode.com/problems/daily-temperatures/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:

    vector<int> dailyTemperatures(vector<int>& temperatures) {

		auto indices = [](auto const size) {
			return std::views::iota(std::size_t{0}, size);
		};

		auto constexpr sentinal = std::size_t{0};

		auto days_till_warmer = std::vector<int>(temperatures.size(), sentinal);

		auto find_next_warmer = [&](auto const i) {

            for (auto j = i + 1; j < temperatures.size(); j += days_till_warmer[j]) {

                if (temperatures[j] > temperatures[i])
                    return j - i;

                if (days_till_warmer[j] == sentinal)
                    break;
            }

            return sentinal;
        };

		for(auto const i : indices(temperatures.size()) | std::views::reverse) {	
			days_till_warmer[i] = find_next_warmer(i);
		}

		return days_till_warmer;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> temperatures = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.dailyTemperatures(temperatures);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
