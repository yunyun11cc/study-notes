from collections import defaultdict


              
class Trie:
    def __init__(self) -> None:
        self.root = [None, False]
        self.ch_map = {}
        self.root[0] = self.ch_map

    def insert(self, word: str) -> None:
        curr = self.root
        
        for ch in word:  # 遍历所有字符 
            curr = curr[0] # 此时的curr变成哈希表
            
            if ch not in curr:
                next_ch = {} # 新建下一个字符的哈希表
                curr[ch] = [next_ch, False] # 将下一个字符的哈希表存到当前值数组里面
                curr = curr[ch] # curr重新把看成数组
                
            curr = curr[ch]
        
        curr[1] = True
             
    def search(self, word: str) -> bool:
        curr = self.root
        
        for ch in word:
            curr = curr[0] # 先拿到字符对应的哈希表
            
            if ch not in curr:
                return False
            
            curr = curr[ch]
            
        return curr[1]
            

    def startsWith(self, prefix: str) -> bool:
        curr = self.root
        
        for ch in prefix:
            curr = curr[0] # 先拿到字符对应的哈希表
            
            if ch not in curr:
                return False
            
            curr = curr[ch]
                    
        return True