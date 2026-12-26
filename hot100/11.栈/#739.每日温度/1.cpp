/*
给定一个整数数组 temperatures ，表示每天的温度，返回一个数组 answer ，其中 answer[i] 是指对于第 i 天，下一个更高温度出现在几天后。如果气温在这之后都不会升高，请在该位置用 0 来代替。

示例 1
输入：temperatures = [73,74,75,71,69,72,76,73]
输出：[1,1,4,2,1,1,0,0]

示例 2
输入：temperatures = [30,40,50,60]
输出：[1,1,1,0]

示例 3
输入：temperatures = [30,60,90]
输出：[1,1,0]
*/

#include <vector>
#include <stack>
using namespace std;


/*
总体思路：
1.初始化 ans 为一个全 0 的数组
2.遍历 temp 数组，如果栈空或者当前 i 对应的温度比栈顶小，那么把下标 i 入栈
3.如果下 i 对应的温度比栈顶大，那么更新 ans[top] = i-top
4.当 temp 遍历完的时候返回 ans
*/

class Solution {
public:
    vector<int> dailyTemperatures(vector<int>& temperatures) {
        int n = temperatures.size();
        vector<int> ans(n, 0);
        stack<int> st;
        
        for(int i = 0; i<n; i++){
            if(st.empty() || temperatures[i] <= temperatures[st.top()]){ // i 对应的温度小于栈顶，入栈
                st.push(i);
            }
            else{ // i 对应的温度大于栈顶，开始处理
                while(!st.empty() && temperatures[i] > temperatures[st.top()]){
                    ans[st.top()] = i - st.top();
                    st.pop();
                }
                st.push(i);
            }
        }
        
        return ans;
    }
};
