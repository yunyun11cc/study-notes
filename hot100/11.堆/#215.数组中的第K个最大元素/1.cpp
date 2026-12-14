/*
给定整数数组 nums 和整数 k，请返回数组中第 k 个最大的元素。

请注意，你需要找的是数组排序后的第 k 个最大的元素，而不是第 k 个不同的元素。

你必须设计并实现时间复杂度为 O(n) 的算法解决此问题。

示例 1:
输入: [3,2,1,5,6,4], k = 2
输出: 5

示例 2:
输入: [3,2,3,1,2,4,5,5,6], k = 4
输出: 4
*/

#include <vector>
#include <queue>


/*
1.首先要确定的是第 k 大的数最终的下标一定会是 n-k
2.每次快排之后看基准下标落下的位置，如果比这个最终下标小，则取右边的数组找，左边的全抛弃，反之去左边找，右边抛弃
3.直到一次快排后基准落在下标 n-k+1 上，那么这个基准就是我们要找答案
*/

class Solution {
private:
    int quickselect(std::vector<int>& nums, int left, int right){
        int mid = (left + right) / 2;
        int pivot = nums[mid];
        std::swap(nums[left], nums[mid]); // 将基准放到数组的开头

        while(left < right){
            while(nums[left] > nums[right]){
                std::swap(nums[left], nums[right]);
                left++;
            }
            
            while(nums[left] < nums[right]){
                std::swap(nums[left], nums[right]);
                right--;
            }
        }
        nums[left] = pivot; // left 就是最后基准落下的位置

        return left;
    }

    int quicksort(std::vector<int>& nums, int left, int right, int target){
        if(left < right){
            int res = quickselect(nums, left , right); //基准落下的位置
            
            while(res != target){
                if(res < target){
                    quicksort(nums, res+1, right, target);
                }
                else{
                    quicksort(nums, left, res-1, target);
                }
            }
            
            return res;
        }
    }
    

public:
    int findKthLargest(std::vector<int>& nums, int k) {
        int n = nums.size();

        int ans = quicksort(nums, 0, n-1, n-k);

        return ans;

    }
};
