/*
给你一个字符串 s 和一个字符串列表 wordDict 作为字典。如果可以利用字典中出现的一个或多个单词拼接出 s 则返回 true。

注意：不要求字典中出现的单词全部都使用，并且字典中的单词可以重复使用。

示例 1：
输入：s = "leetcode", wordDict = ["leet", "code"]
输出：true

示例 2：
输入：s = "applepenapple", wordDict = ["apple", "pen"]
输出：true

示例 3：
输入：s = "catsandog", wordDict = ["cats", "dog", "sand", "and", "cat"]
输出：false
*/

#include <string>
#include <vector>

class Solution {
public:
    bool wordBreak(std::string s, std::vector<std::string>& wordDict) {
        // 1. 初始化状态 dp 数组，每个位置保存 s 对应位置中能否被填满
        
        const int n = s.size();
        std::vector<bool> dp(n + 1, false);
        dp[0] = true;

        int min_len = INT_MAX;
        for (const auto& word : wordDict) {
            int len = word.size();
            min_len = std::min(min_len, len); //算一个最小的长度，如果 i 小于最小的长度没有做判断的必要
        }

        // 2. 遍历 s 中从 1 - n 所有位置的字符，到该字符为止能否被 wordDict 中的字符串填满
        // 这里还要考虑到 i 为止的步长在不在 wordDict 字符串的长度中，枚举所有的长度
        // 只有当该长度往前看的位置的状态是 true 的时候才做字符串匹配
        
        s = " " + s; // 在开头插入一个空字符，从下标 1 开始遍历
        for (int i = 1; i <= n; ++i) {
            if (i < min_len) continue;

            for (const auto& word : wordDict) {
                int len = word.size();
                if (i - len < 0 || !dp[i - len]) continue; // 往前对齐的位置状态为 false，该 word 即不合法

                if (s.compare(i - len + 1, len, word) == 0) {
                    dp[i] = true;
                    break;
                }
            }
        }

        return dp[n];
    }
};
