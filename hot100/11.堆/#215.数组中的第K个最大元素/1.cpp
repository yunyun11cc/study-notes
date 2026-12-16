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
    //一趟划分，把mid放到最终的位置上，返回基准落下的位置
    int Partition(std::vector<int>& nums, int left, int right){
        int mid = (left + right) / 2;
        int pivot = nums[mid];
        std::swap(nums[left], nums[mid]); // 将基准放到数组的开头

        while(left < right){
            while(left < right && nums[right] >= pivot){
                right--;
            }
            nums[left] = nums[right];

            while(left < right && nums[left] <= pivot){
                left++;
            }
            nums[right] = nums[left];
        }
        nums[left] = pivot; // left 就是最后基准落下的位置

        return left;
    }

    void quicksort(std::vector<int>& nums, int left, int right, int target, int &ans){
        if(left > right){
            return;
        }
        
        ans = Partition(nums, left, right); // 对当前区间做一次划分拿到基准落下的位置
        
        //判断这一次的划分有没有落在我们的目标位置上
        if(ans == target) return; 
        
        else if(ans < target){ //基准落在了目标的左边，去右边继续找
            quicksort(nums, ans+1, right, target, ans);
        }
        else{
            quicksort(nums, left, ans-1, target, ans);
        }

        return;
    
    }
    

public:
    int findKthLargest(std::vector<int>& nums, int k) {
        int n = nums.size();
        int ans = 0;
        
        quicksort(nums, 0, n-1, n-k, ans);

        return nums[ans];

    }
};
