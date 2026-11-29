// Created by Bob at 2026/11/29 09:47
// leetgo: 1.5.2
// https://leetcode.com/problems/add-two-numbers/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		ListNode* l1 = LeetCodeIO::deserialize<ListNode*>(cin);
		ListNode* l2 = LeetCodeIO::deserialize<ListNode*>(cin);

		Solution obj;
		auto res = obj.addTwoNumbers(l1, l2);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
