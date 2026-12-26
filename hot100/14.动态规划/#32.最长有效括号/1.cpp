/*
给你一个只包含 '(' 和 ')' 的字符串，找出最长有效（格式正确且连续）括号子串的长度。

示例 1：
输入：s = "(()"
输出：2

示例 2：
输入：s = ")()())"
输出：4

示例 3：
输入：s = ""
输出：0
*/

#include <string>
#include <vector>
#include <stack>

class Solution {
public:
    int longestValidParentheses(std::string s) {
        // 1、维护一个状态表，能做上匹配的位置状态为1，匹配不上的位置状态为0，初始的状态全为0
        const int n = s.size();
        std::vector<int> valid(n, 0);

        // 2、扫一遍字符串，左括号下标入栈，右括号找栈顶左括号，只有栈顶左括号匹配了才更新状态表
        // 当扫完字符串，最后栈里面残留的左括号都是无法匹配的，但是不用处理，因为状态全为0
        std::stack<int> st;
        for (int i = 0; i < n; ++i) {
            if (!st.empty() && s[i] == ')') {
                valid[st.top()] = valid[i] = 1; // 扫到右括号且栈顶非空，更新匹配
                st.pop();
            }
            else if (s[i] == '(') st.push(i); // 扫描到左括号，入栈；扫到右括号栈顶为空不做任何的操作
        }

        // 3、扫一遍状态表，连续的1就是所有有效括号的长度，把这些长度都集合起来找出最大值
        int curr_length = 0;
        int ans = 0;
        for (int i = 0; i < n; ++i) {
            if (valid[i] == 1) curr_length ++;
            
            else{
                ans = std::max(ans, curr_length);
                curr_length = 0;
            }
        }

        return std::max(ans, curr_length);
    }
};
