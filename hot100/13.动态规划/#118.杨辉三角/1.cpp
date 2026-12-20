/*
给定一个非负整数 numRows，生成「杨辉三角」的前 numRows 行。

在「杨辉三角」中，每个数是它左上方和右上方的数的和。

示例 1：
输入：numRows = 5
输出：[[1],[1,1],[1,2,1],[1,3,3,1],[1,4,6,4,1]]

示例 2：
输入：numRows = 1
输出：[[1]]
*/

#include <vector>

class Solution {
public:
    std::vector<std::vector<int>> generate(int numRows) {
        std::vector<std::vector<int>> ans(numRows);

        ans[0] = {1};
        
        int curr = 1; //curr 作为当前处理所在的层号

        while (curr < numRows) {
            int prev_len = ans[curr - 1].size(); // 记录上一层的长度

            ans[curr].resize(prev_len + 1, 1); //将当前层数组初始化成全 1 数组

            for (int i = 1; i < prev_len; ++i) {                    
                int left = ans[curr - 1][i-1];
                int right = ans[curr - 1][i];

                ans[curr][i] = left + right;
            }

            curr++;
        }
        
        return ans;
    }
};
