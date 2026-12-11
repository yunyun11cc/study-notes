/*
给定一个经过编码的字符串，返回它解码后的字符串。

编码规则为: k[encoded_string]，表示其中方括号内部的 encoded_string 正好重复 k 次。注意 k 保证为正整数。
你可以认为输入字符串总是有效的；输入字符串中没有额外的空格，且输入的方括号总是符合格式要求的。
此外，你可以认为原始数据不包含数字，所有的数字只表示重复的次数 k ，例如不会出现像 3a 或 2[4] 的输入。

示例 1
输入：s = "3[a]2[bc]"
输出："aaabcbc"

示例 2
输入：s = "3[a2[c]]"
输出："accaccacc"

示例 3
输入：s = "2[abc]3[cd]ef"
输出："abcabccdcdcdef"
*/

#include <string>
#include <stack>
#include <algorithm>
#include <cctype>
using namespace std;



// 1. 维护一个元素类型统一的主栈，遍历输入字符串
//    - 遇到非 ']' 的字符（字母、数字、'['），直接入主栈

// 2. 遇到 ']' 时触发解码：
//    - 持续出栈直到 '['，收集当前子串并还原正序
//    - 弹出 '['
//    - 在“栈非空 && 栈顶是数字”的条件下持续出栈，还原正序并转为整数 count
//    - 将正序子串重复 count 次，重新压回主栈

// 3. 遍历结束后，将主栈中剩余元素全部出栈并还原正序，即为最终答案

class Solution {
public:
    string decodeString(string s) {
        stack<string> st;  //用来读取字符的主栈

        for(char ch : s){
            if(ch != ']') st.push(string(1, ch)); //不是右括号无脑入栈，这里ch要转成字符串才能入栈
            
            else{
                string sub_s; //遇到了右括号，初始化一个空子串开始字符拼接
                while(st.top() != "["){ //栈不为空，
                    string ch = st.top();
                    sub_s += ch;
                    st.pop(); // 处理完以后弹出栈顶元素
                }
                st.pop(); //把栈顶残留的 [ 弹出

                //开始遇到数字，拼接数字
                string sub_dig;
                while(!st.empty() && isdigit(st.top()[0])){
                    string ch = st.top();
                    sub_dig += ch;
                    st.pop();
                }
                reverse(sub_dig.begin(), sub_dig.end()); //将拼好的数字反转还原顺序

                int count = stoi(sub_dig);
                string sub;
                for(int i=0;i<count;i++){
                    sub += sub_s; //重复拼接count次
                }
                st.push(sub);
                }
            
        }

        string ans;
        while(!st.empty()){
            string ch = st.top();
            ans += ch;
            st.pop();
        }
        reverse(ans.begin(), ans.end());

        return ans;

    }
};
