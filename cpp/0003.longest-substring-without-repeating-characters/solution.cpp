// Created by Bob at 2026/11/29 13:59
// leetgo: 1.5.2
// https://leetcode.com/problems/longest-substring-without-repeating-characters/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

/// @brief Solution that advances pointers by a single position
class Solution1 {
public:
    int lengthOfLongestSubstring(string s) {
        
		auto alphabet_presence = std::array<std::uint8_t, 256>{};

		auto alphabet_index = [](char ch) -> std::size_t {
			return static_cast<std::size_t>(ch);
		};

		auto is_present = [&](char lower) -> bool {
			return alphabet_presence[alphabet_index(lower)];
		};

		auto push = [&](char lower) {
			alphabet_presence[alphabet_index(lower)] = true;
		};

		auto pop = [&](char lower) {
			alphabet_presence[alphabet_index(lower)] = false;
		};

		auto advance_while = [](auto itr, auto end, auto unary_predicate) {
			
			while(itr != end && unary_predicate(*itr)) {
				itr = std::next(itr);
			}

			return itr;
		};

		auto left = s.cbegin();
		auto right = s.cbegin();
		auto const end = s.cend();
		auto longest = std::size_t{};

		while(right != end) {

			right = advance_while(right, end, [&](char c){

				if(is_present(c)) {
					return false;
				}

				push(c);
				return true;
			});

			longest = std::max(
				longest,
				static_cast<std::size_t>(std::distance(left, right))
			);

			if (right == end) {
				return longest;
			}

			left = advance_while(left, right, [&](char c){
				
				if (c == *right)
					return false;

				pop(c);
				return true;
			});

			pop(*left);
			left = std::next(left);
		}

		return longest;
    }
};


// @lc code=begin

class Solution {
public:
    int lengthOfLongestSubstring(string s) {

		using Index = std::uint32_t;
		auto last_seen_at = [last_seen_table = std::array<Index, 256>{}]
			(char c) mutable -> Index& {
			return last_seen_table[c];
		};

		auto left = Index{};
		auto longest = Index{};

		for(auto right : std::ranges::iota_view(Index{}, static_cast<Index>(s.size()))) {

			auto& last_position = last_seen_at(s[right]);

			left = std::max(left, last_position);
			last_position = right + 1;

			longest = std::max(right - left + 1, longest);
		}
		

		return longest;
	}
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		string s = LeetCodeIO::deserialize<string>(cin);

		Solution obj;
		auto res = obj.lengthOfLongestSubstring(s);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
