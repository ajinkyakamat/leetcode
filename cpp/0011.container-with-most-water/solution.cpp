// Created by Bob at 2026/12/02 17:55
// leetgo: 1.5.2
// https://leetcode.com/problems/container-with-most-water/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int maxArea(vector<int>& height) {

        auto container_area = [&](auto left, auto right) -> int {
			return (right - left) * std::min(height[left], height[right]);
		};

		auto left = std::size_t{0};
		auto right = height.size() - 1; 

		auto max_area = 0;

		while(left < right) {
			max_area = std::max(container_area(left, right), max_area);

			if(height[left] < height[right]) {
				left = left + 1;
			} else {
				right = right - 1;
			}
		}

		return max_area;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> height = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.maxArea(height);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
