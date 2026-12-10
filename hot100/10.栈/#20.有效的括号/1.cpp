/*
给定一个只包括 '('，')'，'{'，'}'，'['，']' 的字符串 s ，判断字符串是否有效。

有效字符串需满足：
1. 左括号必须用相同类型的右括号闭合。
2. 左括号必须以正确的顺序闭合。
3. 每个右括号都有一个对应的相同类型的左括号。

示例 1
输入：s = "()"
输出：true

示例 2
输入：s = "()[]{}"
输出：true

示例 3
输入：s = "(]"
输出：false

示例 4
输入：s = "([])"
输出：true
*/

#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
using namespace std;

/*
 简短思路：左括号无脑入栈，遇到右括号的时候就和栈顶的括号做匹配，如果能匹配，栈顶元素弹出，如果不能匹配直接返回 False
 */

class Solution {
public:
    bool isValid(string s) {
        unordered_map<char, char> check = {
            {')', '('},
            {']', '['},
            {'}', '{'},
        };
        vector<char> st;

        for (char ch : s) {
            if (check.count(ch)) { // ch 是右括号（在 key 里）
                if (st.empty() || st.back() != check[ch]) {
                    return false;
                }

                st.pop_back();
            } 
            else { // 非右即左，直接入栈
                st.push_back(ch);
            }
        }

        return st.empty();
    }
};
