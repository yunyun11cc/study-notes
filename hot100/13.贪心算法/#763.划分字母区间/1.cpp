/*
给你一个字符串 s 。我们要把这个字符串划分为尽可能多的片段，同一字母最多出现在一个片段中。

注意，划分结果需要满足：将所有划分结果按顺序连接，得到的字符串仍然是 s 。

返回一个表示每个字符串片段的长度的列表。

示例 1：
输入：s = "ababcbacadefegdehijhklij"
输出：[9,7,8]

示例 2：
输入：s = "eccbbbbdec"
输出：[10]
*/

#include <string>
#include <vector>
#include <unordered_map>


/*
1.先遍历字符串s，记录每一个字符最后出现的位置，这里我们用哈希表来存
2.再次遍历字符串s，取出当前起点最后的位置，开始检查区间（i+1，j）
3.区间中的字符的最后出现的位置如果 k 超过了 j，那么就把这个k 作为新的 j 扩大窗口
4.当当前窗口被检查完了以后在 j 的位置切下一刀作为一个子串，并计算长度加入结果中
*/

class Solution {
public:
    std::vector<int> partitionLabels(std::string s) {
        int n = s.size();

        std::unordered_map<char, int> last_position;
        for (int i = 0; i < n; ++i) {
            last_position[s[i]] = i; //存下最后出现的坐标
        }

        std::vector<int> ans;
        int start = 0;
        while (start  < n) {
            int end = last_position[s[start ]];
            for (int curr = start + 1; curr <= end; ++curr) {
                end = std::max(end, last_position[s[curr]]); //不断的测试 end 窗口会不会扩大，直到窗口被检查完
            }

            ans.push_back(end - start + 1);
            start  = end + 1;
        }   

        return ans;
    }
};
