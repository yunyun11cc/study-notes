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


# 1. 节点建模：TrieNode 存 26 位 children 数组和 is_end 标记，Trie 初始化虚拟根节点 root（字符存在边下标，不在节点内）
# 2. 插入 insert：从 root 出发，逐字符算 idx = ord(ch) - ord('a')，槽位为空则按需新建 TrieNode，推进 curr；循环结束令 curr.is_end = True
# 3. 查询复用：抽 _find_node 顺着路径走到落脚节点（中断返 None）；search 判节点非空且 is_end 为 True，startsWith 仅判节点非空


class TrieNode:
    def __init__(self) -> None:
        self.children = [None] * 26  # 26 个小写字母对应的子节点槽位
        self.is_end = False          # 标记是否有单词在此节点结束


class Trie:
    def __init__(self) -> None:
        self.root = TrieNode()  # 虚拟根节点，不存字符

    def insert(self, word: str) -> None:
        curr = self.root

        for ch in word:
            idx = ord(ch) - ord('a')

            # 路不通时按需开辟下一层节点
            if curr.children[idx] is None:
                curr.children[idx] = TrieNode()

            curr = curr.children[idx]

        # 循环结束，curr 正好停在末字符节点上
        curr.is_end = True

    def _find_node(self, prefix: str):
        """顺着 prefix 往下走，走通返回落脚节点，中断返回 None"""
        curr = self.root

        for ch in prefix:
            idx = ord(ch) - ord('a')

            if curr.children[idx] is None:
                return None

            curr = curr.children[idx]

        return curr

    def search(self, word: str) -> bool:
        node = self._find_node(word)

        # 路径存在且必须是完整单词结尾
        return node is not None and node.is_end

    def startsWith(self, prefix: str) -> bool:
        return self._find_node(prefix) is not None