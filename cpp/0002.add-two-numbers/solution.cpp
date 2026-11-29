// Created by Bob at 2026/11/29 09:47
// leetgo: 1.5.2
// https://leetcode.com/problems/add-two-numbers/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

template<typename BinaryFunction>
void zip_longest(ListNode* l1, ListNode* l2, BinaryFunction pred) {
	while(l1 || l2) {
		pred(l1, l2);

		if(l1 != nullptr) {
			l1 = l1->next;
		}

		if(l2 != nullptr) {
			l2 = l2->next;
		}
	}
}

class Solution {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        
		auto carry = false;
		auto ans = ListNode{0};

		auto append = [front = &ans] (int val) mutable {
			front->next = new ListNode(val);
			front = front->next;
		};

		zip_longest(l1, l2, [&](auto a, auto b) {

			auto const sum = carry + (a ? a->val : 0) + (b ? b->val : 0);
			
			carry = sum > 9;
			append(carry ? sum - 10 : sum);
		});

		if(carry) {
			append(1);
		}

		return ans.next;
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
