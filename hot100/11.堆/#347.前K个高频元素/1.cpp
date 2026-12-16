/*
给你一个整数数组 nums 和一个整数 k ，请你返回其中出现频率前 k 高的元素。你可以按 任意顺序 返回答案。

示例 1:
输入: nums = [1,1,1,2,2,3], k = 2
输出: [1,2]

示例 2:
输入: nums = [1], k = 1
输出: [1]
*/

#include <vector>
#include <unordered_map>
#include <utility>
#include <queue>


/*
1.遍历数组，按照（元素：次数）的方式存入哈希记录每个元素出现的次数
2.把哈希表中的键值反转成（次数：元素）的形式，然后根据次数建立小顶堆
3.小顶堆的总大小设为 k，只保存次数前 k 大的元素，当出现的次数小于堆顶的时候说明就没有资格进堆参与竞争
*/

class Solution {
public:
    std::vector<int> topKFrequent(std::vector<int>& nums, int k) {
        std::unordered_map<int, int> Frequent;
        int n = nums.size();

        for (int i = 0; i < n; i++){
            Frequent[nums[i]]++;
        }

        std::vector<std::pair<int, int>> tmp; //利用数组反转哈希表
        tmp.reserve(Frequent.size());

        for (const auto& [key, val] : Frequent){
            tmp.emplace_back(val, key);
        }
        
        Frequent.clear();
        for (const auto& [key, val] : tmp) {
            Frequent[key] = val;
        }

        std::priority_queue<int, std::vector<int>, std::greater<int>> topK; //小顶堆
        for (const auto& [key, val] : Frequent){
            topK.push(key);
            if (topK.size() > k){
                topK.pop();        // 弹出堆顶（当前最小值），只保留最大的 k 个
            }
        }
        
        std::vector <int> ans;
        while(!topK.empty()){
            ans.push_back(Frequent[topK.top()]);
            topK.pop();
        }

        return ans;
    }
};
