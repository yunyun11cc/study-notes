"""
实现用于存储字符串的 Trie 类。输入的单词和前缀都由小写英文字母组成。
Trie() 初始化一个空前缀树。
insert(word) 插入单词 word。
search(word) 判断是否插入过完全相同的单词。
startsWith(prefix) 判断是否有已插入的单词以 prefix 开头。

示例 1
输入：操作 = ["Trie", "insert", "search", "startsWith", "search"]
      参数 = [[], ["apple"], ["app"], ["app"], ["apple"]]
输出：[None, None, False, True, True]
解释：app 是 apple 的前缀，但目前只有 apple 作为完整单词插入。

示例 2
输入：操作 = ["Trie", "startsWith", "insert", "search", "startsWith"]
      参数 = [[], ["ca"], ["cat"], ["cat"], ["do"]]
输出：[None, False, None, True, False]
解释：空前缀树中没有以 ca 开头的单词。插入 cat 后能查到 cat。
"""





class Trie:
    def __init__(self) -> None:
        self.root = [[0, False, None] for _ in range(26)]

    def insert(self, word: str) -> None:
        curr = self.root
        
        for i, ch in enumerate(word):
            idx = ord(ch) - ord('a')
            n = len(word) - 1
            if i == n:  # 已经到最后一个字符了
                curr[idx][1] = True
                        
            if curr[idx][0] == 0:
                curr[idx][0] = 1
                next_arr = [[0, False, None] for _ in range(26)]
                curr[idx][2] = next_arr
                curr = next_arr
            else:
                curr = curr[idx][2]
            
                
    def search(self, word: str) -> bool:
        curr = self.root
        n = len(word) - 1
        
        for i, ch in enumerate(word):
            idx = ord(ch) - ord('a')
            if curr[idx][0] != 1:
                return False
            
            if i == n:
                if curr[idx][1]:
                    return True
                else:
                    return False
            curr = curr[idx][2]

    def startsWith(self, prefix: str) -> bool:
        curr = self.root
                
        for ch in prefix:
            idx = ord(ch) - ord('a')
            if curr[idx][0] != 1:
                return False
            curr = curr[idx][2]
        
        return True