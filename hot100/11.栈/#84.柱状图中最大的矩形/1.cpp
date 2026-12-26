/*
给定 n 个非负整数，用来表示柱状图中各个柱子的高度。每个柱子彼此相邻，且宽度为 1 。
求在该柱状图中，能够勾勒出来的矩形的最大面积。

示例 1
输入：heights = [2,1,5,6,2,3]
输出：10

示例 2
输入：heights = [2,4]
输出：4
*/

#include <vector>
#include <stack>
#include <algorithm>

/*
1.为元素数组创建一个每个高度可以横切的最大宽度数组，所有的宽度初始化成高度数组的长度 n
2.先从左往右扫一遍高度数组，找到比当前元素 i 小的右边的元素的位置。当当前元素大于栈顶或者栈空的时候则入栈；当当前元素小于栈顶的时候则开始不断向内部处理
3.再从右往左扫一遍数组，找到比当前元素小的左边的元素的位置。和上面同理
4.最后还在栈里面的就表示从左到右都没有比自己更小的元素，可以横切整个高度数组
5.那高度数组的高度乘上宽度数组的宽度，然后不断的更新最大值
*/



class Solution {
public:
    int largestRectangleArea(std::vector<int>& heights) {
        int n = heights.size();
        std::vector<int> width(n, n);
        std::stack<int> st;

        //从左往右扫描 heghts 找到右边小的值的位置
        for(int i = 0; i < n; i++){
            while(!st.empty() && heights[i] < heights[st.top()]){ //比栈顶元素小，这里要计算右边边被切掉的长度
                width[st.top()] -= (n - i);;
                st.pop();
            }
            st.push(i);
        }
        st = std::stack<int>();  //一键清空栈

        //从右往左扫描
        for(int i = n - 1; i >= 0; i--){
            while(!st.empty() && heights[i] < heights[st.top()]){
                width[st.top()] -= (i + 1);  //计算左边被切掉的长度
                st.pop();
            }
            st.push(i);
        }

        int ans = 0;
        for(int i = 0; i < n; i++){
            ans = std::max(ans, width[i] * heights[i]);
        }

        return ans;

    }
};
