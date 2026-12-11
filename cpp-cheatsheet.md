# LeetCode Hot 100 · C++ 语法速查

适用 C++17。按题目给定的函数签名提交，通常不用自己写 `main` 或处理输入输出。用 `⌘F` / `Ctrl+F` 搜函数名，或从目录跳转。

> **维护原则（极简模式）**：新增或修改条目时不写长篇原理，每条只保留 **写法**（1~3 个最小常用片段）、**返回值 / 副作用**（1 句话：是否原地修改、返回迭代器还是值）、**避坑**（1 句话点出最易写错的点，无则填 `—`）。

- [vector 动态数组](#vector-动态数组)
- [string 字符串](#string-字符串)
- [哈希表和集合](#哈希表和集合)
- [栈、队列和堆](#栈队列和堆)
- [迭代器和标准算法](#迭代器和标准算法)
- [链表和树的指针](#链表和树的指针)
- [遍历和 pair](#遍历和-pair)

`T`、`K`、`V` 为类型占位符；`x` 为值，`it` 为迭代器。

## vector 动态数组

头文件：`<vector>`

| 操作 | 写法 | 返回值 / 副作用 | 避坑 |
| --- | --- | --- | --- |
| 创建 | `std::vector<T> v;` / `std::vector<T> v(n, val);` | 初始化为空或 `n` 个 `val`。 | — |
| 二维数组 | `std::vector<std::vector<T>> g(r, std::vector<T>(c, val));` | 创建 `r` 行 `c` 列二维数组。 | 先写行数 `r`，再写列数 `c`。 |
| 访问 | `v[i]` / `v.front()` / `v.back()` | 返回元素引用。 | `[]` 不查越界；`front()`/`back()` 要求非空。 |
| 长度/判空 | `v.size()` / `v.empty()` | 返回元素个数（`size_t`）/ 是否为空（`bool`）。 | `size()` 是无符号数，空容器做 `v.size() - 1` 会下溢。 |
| 末尾增删 | `v.push_back(x)` / `v.pop_back()` | 原地增删末尾元素，均返回 `void`。 | `pop_back()` 不返回值且要求非空；扩容会使旧迭代器/引用失效。 |
| 按位删除 | `v.erase(it)` | 原地删除 `it` 处元素，返回下一个位置的迭代器（可能为 `v.end()`）。 | 参数是迭代器不是下标；删除处及之后的旧迭代器失效。 |

## string 字符串

头文件：`<string>`（字符判断用 `<cctype>`）

| 操作 | 写法 | 返回值 / 副作用 | 避坑 |
| --- | --- | --- | --- |
| 创建/访问 | `std::string s;` / `s[i]` / `s.size()` | `s[i]` 返回 `char&`，`size()` 返回长度。 | 访问前确保 `i < s.size()`。 |
| 拼接 | `s += text` / `s.push_back(ch)` | 原地追加到末尾。 | `push_back` 只接单个 `char`，不能接字符串。 |
| 查找 | `s.find(text, pos)` / `s.find(ch, pos)` | 从 `pos`（默认 `0`）起找，返回首下标；找不到返回 `std::string::npos`。 | 用 `!= std::string::npos` 判找到，不要直接和 `-1` 比较。 |
| 截取 | `s.substr(pos, len)` | 返回新子串（不改原串）；省略 `len` 取到末尾。 | 第二个参数是**长度**不是结束下标；`pos > s.size()` 抛异常。 |
| 字符转串 | `std::string(1, ch)` / `std::string(n, ch)` | 返回由 `1` 个或 `n` 个 `ch` 构成的新 `string`。 | 向 `stack<string>` 压单字符时必须这样转，不能直接压 `char`。 |
| 字符判断 | `std::isdigit(ch)` / `std::isalpha(ch)` / `std::isalnum(ch)` | 返回非 0 表示真（需 `<cctype>`）。 | 参数是 `char` 不是 `string`，判断串首字符要写 `s[0]`。 |
| 串数互转 | `std::stoi(s)` / `std::stoll(s)` / `std::to_string(num)` | 返回 `int`、`long long` 或 `string`（不改原值）。 | `stoi`/`stoll` 遇到空串、非数字或溢出直接抛异常。 |

## 哈希表和集合

头文件：`<unordered_map>`、`<unordered_set>`；有序版 `<map>`、`<set>`。

| 操作 | 写法 | 返回值 / 副作用 | 避坑 |
| --- | --- | --- | --- |
| 哈希表读写 | `std::unordered_map<K, V> m;` / `m[key]` | 返回值的引用；**键不存在会自动插入默认值**（整数为 `0`）。 | 只查存在性时别用 `m[key]`，会意外插入新键。 |
| 哈希表查找 | `m.find(key)` / `m.count(key)` | `find` 返回迭代器（未找到返回 `m.end()`）；`count` 返回 `0` 或 `1`，无副作用。 | 取值用 `it->second`，解引用前先判 `it != m.end()`。 |
| 哈希集合 | `std::unordered_set<T> st;` / `st.insert(x)` / `st.count(x)` / `st.erase(x)` | 原地增删并去重；`count` 返回 `0` 或 `1`。 | 不保证遍历顺序。 |
| 有序表/集合 | `std::map<K, V> m;` / `std::set<T> st;` | 原地维护，按键/元素默认升序排列。 | 单次操作 $O(\log n)$，不需要有序时优先用 `unordered_`。 |

## 栈、队列和堆

头文件：`<stack>`、`<queue>`；最小堆另需 `<vector>`、`<functional>`。

| 操作 | 写法 | 返回值 / 副作用 | 避坑 |
| --- | --- | --- | --- |
| 栈 | `std::stack<T> st;` / `st.push(x)` / `st.top()` / `st.pop()` | `top()` 返回栈顶引用；`push`/`pop` 原地修改且返回 `void`。 | `pop()` 不返回值，需先 `top()` 再 `pop()`；操作前必判 `!st.empty()`。 |
| 队列 | `std::queue<T> q;` / `q.push(x)` / `q.front()` / `q.pop()` | `front()` 返回队首引用；`push` 入队尾、`pop` 删队首（返回 `void`）。 | 看队首是 `front()` 不是 `top()`；空队访问/弹出是 UB。 |
| 最大堆 | `std::priority_queue<T> pq;` / `pq.push(x)` / `pq.top()` / `pq.pop()` | `top()` 返回最大值常引用；`push`/`pop` 原地维护堆（返回 `void`）。 | 默认就是大顶堆；`top()` 只读不能直接修改。 |
| 最小堆 | `std::priority_queue<T, std::vector<T>, std::greater<T>> pq;` | 同上，`top()` 返回最小值常引用。 | 三个模板参数缺一不可，且需包含 `<vector>` 和 `<functional>`。 |

## 迭代器和标准算法

头文件：`<algorithm>`（`accumulate` 用 `<numeric>`）。`v.begin()` 为起始，`v.end()` 为末尾之后；`[first, last)` 均为左闭右开区间。

| 操作 | 写法 | 返回值 / 副作用 | 避坑 |
| --- | --- | --- | --- |
| 排序 | `std::sort(first, last)` / `std::sort(first, last, comp)` | 原地排序（默认升序），返回 `void`。 | 自定义 `comp(a, b)` 必须严格弱序，绝不能用 `<=` 或 `>=`。 |
| 线性查找 | `std::find(first, last, x)` | 返回首个等于 `x` 的迭代器；未找到返回 `last`。 | `last`（如 `v.end()`）不能解引用，使用前先判 `it != last`。 |
| 二分下界 | `std::lower_bound(first, last, x)` | 返回升序区间中首个 `>= x` 的迭代器（可能为 `last`）。 | 仅适用于已升序区间；转下标用 `it - v.begin()`。 |
| 二分上界 | `std::upper_bound(first, last, x)` | 返回升序区间中首个 `> x` 的迭代器（可能为 `last`）。 | 注意与 `lower_bound` 的 `>=` / `>` 区别。 |
| 反转 | `std::reverse(first, last)` | 原地反转区间元素，返回 `void`。 | 没有返回值，不能写成 `s = std::reverse(...)`。 |
| 填充 | `std::fill(first, last, val)` | 原地将区间全部覆写为 `val`，返回 `void`。 | 只覆写已有元素，不会改变容器大小。 |
| 累加 | `std::accumulate(first, last, init)` | 返回以 `init` 为初值的累加和（不改原区间）。 | 累加类型由 `init` 决定，防溢出需传 `0LL` 而非 `0`。 |

## 链表和树的指针

`ListNode` 和 `TreeNode` 通常由题目提供，`p`、`q` 为节点指针。

| 操作 | 写法 | 返回值 / 副作用 | 避坑 |
| --- | --- | --- | --- |
| 声明/判空 | `ListNode* p = nullptr;` / `p == nullptr` | 初始化空指针 / 返回是否为空。 | 裸指针不初始化是野指针，解引用前必判空。 |
| 访问成员 | `p->val` / `p->next` / `p->left` / `p->right` | 访问所指节点成员。 | `p` 为 `nullptr` 时用 `->` 直接崩溃。 |
| 移动指针 | `p = q` / `p = p->next` | 只改变量 `p` 自身指向，不改链表/树结构。 | — |
| 修改连接 | `p->next = q` / `p->left = q` / `p->right = q` | 原地修改节点内部的指针成员。 | 改断旧连接前，若后续还需访问原节点必须先保存旧指针。 |

## 遍历和 pair

`pair` 头文件：`<utility>`。

| 操作 | 写法 | 返回值 / 副作用 | 避坑 |
| --- | --- | --- | --- |
| 按值遍历 | `for (auto x : v)` | 复制元素到 `x`，不改原容器。 | 修改 `x` 不影响原容器；元素为 `string`/`vector` 时拷贝开销大。 |
| 按引用遍历 | `for (auto& x : v)` / `for (const auto& x : v)` | 直接引用原元素；前者可原地修改，后者只读零拷贝。 | 遍历期间不要增删原容器元素（会导致迭代器失效）。 |
| `pair` | `std::pair<A, B> p;` / `p.first` / `p.second` | 打包两个值，支持默认字典序比较。 | — |
| 结构化绑定 | `auto [a, b] = p;` / `const auto& [a, b] = p;` | C++17 解包 `pair`；前者拷贝，后者只读引用。 | 遍历 `map` 时常用 `for (const auto& [k, v] : m)`。 |
