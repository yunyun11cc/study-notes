# LeetCode Hot 100 · C++ 语法速查

适用 C++17。按题目给定的函数签名提交，通常不用自己写 `main` 或处理输入输出。用 `⌘F` / `Ctrl+F` 搜函数名，或从目录跳转。

> **维护原则**：每个写法独占一行、各容器独立分节；每条保留 **写法**、**返回值 / 副作用**、**避坑**，不写冗余长文。

- [vector 动态数组](#vector-动态数组)
- [string 字符串](#string-字符串)
- [unordered_map 哈希表](#unordered_map-哈希表)
- [unordered_set 哈希集合](#unordered_set-哈希集合)
- [map 有序映射](#map-有序映射)
- [set 有序集合](#set-有序集合)
- [stack 栈](#stack-栈)
- [queue 队列](#queue-队列)
- [deque 双端队列](#deque-双端队列)
- [priority_queue 堆](#priority_queue-堆)
- [迭代器和标准算法](#迭代器和标准算法)
- [链表和树的指针](#链表和树的指针)
- [pair 二元组](#pair-二元组)
- [遍历与 auto 和 const](#遍历与-auto-和-const)

`T`、`K`、`V` 为类型占位符；`x` 为值，`it` 为迭代器，`[first, last)` 为左闭右开区间。

## vector 动态数组

头文件：`<vector>`

| 操作           | 写法                                                        | 返回值 / 副作用                                              | 避坑                                                         |
| -------------- | ----------------------------------------------------------- | ------------------------------------------------------------ | ------------------------------------------------------------ |
| 创建空数组     | `std::vector<T> v;`                                         | 初始化为空数组，容量与长度均为 `0`。                         | —                                                            |
| 指定长度创建   | `std::vector<T> v(n);`                                      | 创建长度为 `n` 的数组，元素默认初始化（`int` 为 `0`）。      | 别把圆括号 `v(n)` 和花括号 `v{n}` 写混，后者是 `1` 个元素 `n`。 |
| 指定初值创建   | `std::vector<T> v(n, val);`                                 | 创建长度为 `n`、值全为 `val` 的数组。                        | 局部静态或大数组开在函数内可能爆栈，动辄 `10^7` 以上要留意。 |
| 列表初始化     | `std::vector<T> v = {1, 2, 3};`                             | 用给定元素初始化数组。                                       | —                                                            |
| 迭代器区间构造 | `std::vector<T> v(first, last);`                            | 复制 `[first, last)` 区间元素建新数组（如 `std::vector<std::pair<int, int>> v(hash.begin(), hash.end());`）。 | 两个迭代器须属于同一容器且满足 `first <= last`（能推进到 `last`）。 |
| 二维数组       | `std::vector<std::vector<T>> g(r, std::vector<T>(c, val));` | 创建 `r` 行 `c` 列二维数组，初值为 `val`。                   | 先写行数 `r`，再写列数 `c`。                                 |
| 预留容量       | `v.reserve(n)`                                              | 只提前申请至少可容纳 `n` 个元素的内存，**不改变 `v.size()`**，返回 `void`。 | `reserve(n)` 后不能直接用 `v[i]` 读写，必须靠 `push_back`/`emplace_back` 放入元素。 |
| 调整长度       | `v.resize(n, val)`                                          | 将 `v.size()` 改为 `n`；变大时末尾补 `val`（可省略），变小时截断。 | 变小会销毁多余元素并可能使指向末尾的迭代器失效。             |
| 下标访问       | `v[i]`                                                      | 返回第 `i` 个元素的引用，时间复杂度 $O(1)$。                 | 不做越界检查，访问前确保 `0 <= i && i < v.size()`。          |
| 取首元素       | `v.front()`                                                 | 返回首元素引用（`v[0]`）。                                   | 空数组调用是未定义行为（UB），使用前必判 `!v.empty()`。      |
| 取尾元素       | `v.back()`                                                  | 返回末元素引用（`v[v.size() - 1]`）。                        | 空数组调用是 UB，使用前必判 `!v.empty()`。                   |
| 取长度         | `v.size()`                                                  | 返回当前元素个数，类型为无符号整数 `size_t`。                | `v.size() - 1` 在 `v` 为空时会下溢成极大正数，做下标运算前先转 `int` 或判空。 |
| 判空           | `v.empty()`                                                 | 数组为空返回 `true`，否则 `false`。                          | 优先用 `v.empty()` 而非 `v.size() == 0`。                    |
| 末尾追加       | `v.push_back(x)`                                            | 将 `x` 拷贝或移动到末尾，返回 `void`。                       | 触发扩容时会使所有旧迭代器、指针和引用失效。                 |
| 末尾原地构造   | `v.emplace_back(args...)`                                   | 直接用构造参数在末尾原地构造对象（如 `v.emplace_back(k, val)` 省去临时 `pair`）。 | 传入单个已构造对象时与 `push_back` 效果相同。                |
| 末尾删除       | `v.pop_back()`                                              | 原地删掉最后一个元素，返回 `void`。                          | **不返回被删元素**，需先 `v.back()` 取值；空数组调用是 UB。  |
| 按位插入       | `v.insert(it, x)`                                           | 在 `it` 前插入 `x`，返回指向新插入元素的迭代器，复杂度 $O(n)$。 | 参数必须是迭代器；插入会导致后续元素整体后移，旧迭代器可能失效。 |
| 按位删除       | `v.erase(it)`                                               | 原地删掉 `it` 处元素，返回下一位置迭代器（可能为 `v.end()`），复杂度 $O(n)$。 | 参数是迭代器不是下标；删除点及之后的旧迭代器失效。           |
| 清空           | `v.clear()`                                                 | 原地清空所有元素，`size()` 变为 `0`，通常不释放已占容量。    | —                                                            |

## string 字符串

头文件：`<string>`（字符判断与大小写转换用 `<cctype>`）

| 操作 | 写法 | 返回值 / 副作用 | 避坑 |
| --- | --- | --- | --- |
| 创建空串 | `std::string s;` | 初始化为空字符串 `""`。 | — |
| 重复字符创建 | `std::string s(n, ch);` | 创建由 `n` 个 `ch` 构成的字符串（单字符转串写 `std::string(1, ch)`）。 | 向 `stack<string>` 压单字符时必须用 `std::string(1, ch)`，不能直接压 `char`。 |
| 下标访问 | `s[i]` | 返回第 `i` 个字符的引用 `char&`，可原地修改。 | 访问前确保 `i < s.size()`。 |
| 取首字符 | `s.front()` | 返回首字符引用 `char&`。 | 空串调用是 UB。 |
| 取尾字符 | `s.back()` | 返回末字符引用 `char&`。 | 空串调用是 UB。 |
| 取长度 | `s.size()` | 返回字符串字节长度（`size_t`）。 | 同样是无符号整数，空串做 `s.size() - 1` 会下溢。 |
| 判空 | `s.empty()` | 空串返回 `true`，否则 `false`。 | — |
| 拼接串 | `s += text` | 原地把字符串 `text` 或字符追加到 `s` 末尾。 | 循环内增量拼接尽量用 `s += ...` 原地写，避免写 `s = s + ...` 引发整串拷贝。 |
| 末尾加字符 | `s.push_back(ch)` | 原地追加单个字符 `ch` 到末尾，返回 `void`。 | 只接单个 `char`，不能接字符串字面量 `"a"`。 |
| 末尾删字符 | `s.pop_back()` | 原地删掉最后一个字符，返回 `void`。 | 空串调用是 UB。 |
| 查找子串 | `s.find(text, pos)` | 从下标 `pos`（可省，默认 `0`）起找 `text`，返回首下标；找不到返回 `std::string::npos`。 | 判找到用 `!= std::string::npos`，不要直接和 `-1` 比较。 |
| 查找字符 | `s.find(ch, pos)` | 从下标 `pos`（默认 `0`）起找字符 `ch`，返回首下标或 `std::string::npos`。 | 同上。 |
| 截取定长子串 | `s.substr(pos, len)` | 返回从 `pos` 起长度为 `len` 的新子串（不改原串）。 | 第二个参数是**长度**不是结束下标；`pos > s.size()` 会抛 `out_of_range` 异常。 |
| 截取到末尾 | `s.substr(pos)` | 返回从 `pos` 到字符串末尾的新子串（不改原串）。 | `pos > s.size()` 会抛异常。 |
| 清空 | `s.clear()` | 原地清空字符串，长度归 `0`。 | — |
| 判数字字符 | `std::isdigit(ch)` | `ch` 为 `'0'~'9'` 返回非 0，否则返回 `0`（需 `<cctype>`）。 | 参数是 `char` 不是 `string`，判断串首字符要写 `s[0]`。 |
| 判字母 | `std::isalpha(ch)` | `ch` 为大小写英文字母返回非 0，否则返回 `0`（需 `<cctype>`）。 | 同上。 |
| 判字母或数字 | `std::isalnum(ch)` | `ch` 为字母或数字返回非 0，否则返回 `0`（需 `<cctype>`）。 | 同上。 |
| 转小写 | `std::tolower(ch)` | 返回对应小写字符的 `int`（需强转或赋给 `char`，不改原变量）。 | 传入有符号负 `char`（非 ASCII）前建议先强转 `(unsigned char)ch`。 |
| 转大写 | `std::toupper(ch)` | 返回对应大写字符的 `int`（不改原变量）。 | 同上。 |
| 串转 int | `std::stoi(s)` | 返回解析出的 `int`（不改原串）。 | 空串、纯非数字或超出 `int` 范围会直接抛异常。 |
| 串转 long long | `std::stoll(s)` | 返回解析出的 `long long`（不改原串）。 | 同上，大整数优先用 `stoll`。 |
| 数转串 | `std::to_string(num)` | 将数值转为新 `std::string` 返回。 | — |

## unordered_map 哈希表

头文件：`<unordered_map>`，底层是哈希桶，均摊单次操作 $O(1)$，最坏 $O(n)$。

| 操作 | 写法 | 返回值 / 副作用 | 避坑 |
| --- | --- | :-: | --- |
| 创建 | `std::unordered_map<K, V> m;` | 初始化空哈希表。 | 内部每个元素本质是 `std::pair<const K, V>`（键只读），遍历序不保证有序。 |
| 下标读写 | `m[key]` | 返回 `key` 对应值的引用 `V&`；**若 `key` 不存在会自动插入默认初值**（整数为 `0`）。 | 只查是否存在时**严禁**用 `m[key]`，会无意塞入垃圾键污染 `m.size()`。 |
| 频次累加 | `m[key]++` | 若不存在先建默认值 `0` 再自增 `1`；若存在则原值加 `1`。 | 统计出现次数最常用的写法。 |
| 原地插入 | `m.emplace(k, v)` | 当 `k` 不存在时插入 `(k, v)`；**若 `k` 已存在则不覆盖**，返回 `pair<iterator, bool>`。 | 要强制覆盖旧值时用 `m[k] = v`，不要用 `emplace`。 |
| 查找 | `m.find(key)` | 返回指向该键值对的迭代器；找不到返回 `m.end()`，无插入副作用。 | 取值写 `it->second`，解引用前必须先判 `it != m.end()`。 |
| 判存在 | `m.count(key)` | 存在返回 `1`，不存在返回 `0`，无插入副作用。 | 只关心“在不在”时比 `find` 更简洁。 |
| 按键删除 | `m.erase(key)` | 若存在则删除该键，返回删除个数（`0` 或 `1`）。 | — |
| 按迭代器删除 | `m.erase(it)` | 删除 `it` 指向的节点，返回下一个有效迭代器。 | 边遍历边删时要用 `it = m.erase(it)` 接住新迭代器，否则旧 `it` 失效。 |
| 取元素数 | `m.size()` | 返回当前键值对数量。 | — |
| 判空 | `m.empty()` | 空表返回 `true`，否则 `false`。 | — |
| 清空 | `m.clear()` | 清空所有键值对。 | — |
| 只读遍历 | `for (const auto& [k, v] : m)` | 逐个读取键值对（零拷贝）；元素也可直接传给需要 `pair` 的容器/堆。 | 若只是把 `(k, v)` 放进堆里排序，可直接遍历 `m` 入堆，不必先复制到 `vector`。 |

## unordered_set 哈希集合

头文件：`<unordered_set>`，均摊单次操作 $O(1)$，自动去重，无序。

| 操作 | 写法 | 返回值 / 副作用 | 避坑 |
| --- | --- | --- | --- |
| 创建空集合 | `std::unordered_set<T> st;` | 初始化空哈希集合。 | `std::pair` 默认没有 `std::hash` 特化，不能直接放进 `unordered_set` 当元素。 |
| 从区间建集合 | `std::unordered_set<T> st(v.begin(), v.end());` | 把 `[first, last)` 元素导入集合并自动去重。 | — |
| 插入 | `st.insert(x)` | 若 `x` 不存在则插入，返回 `pair<iterator, bool>`（`second` 表示是否新插入成功）。 | — |
| 查找 | `st.find(x)` | 找到返回指向 `x` 的迭代器，未找到返回 `st.end()`。 | 解引用前先判 `it != st.end()`。 |
| 判存在 | `st.count(x)` | 存在返回 `1`，不存在返回 `0`。 | — |
| 删除 | `st.erase(x)` | 若存在则删除 `x`，返回删除个数（`0` 或 `1`）。 | — |
| 取大小 | `st.size()` | 返回集合内元素个数。 | — |
| 判空 | `st.empty()` | 空集合返回 `true`，否则 `false`。 | — |
| 清空 | `st.clear()` | 原地清空所有元素。 | — |

## map 有序映射

头文件：`<map>`，底层红黑树，键按升序排列，单次操作 $O(\log n)$。

| 操作 | 写法 | 返回值 / 副作用 | 避坑 |
| --- | --- | --- | --- |
| 创建 | `std::map<K, V> m;` | 初始化空有序映射。 | 不需要按键有序或二分查找时优先用 `unordered_map`（更快）。 |
| 下标读写 | `m[key]` | 返回值的引用；键不存在会自动插入默认值。 | 只查询不修改时别用 `m[key]`。 |
| 查找 | `m.find(key)` | 返回对应迭代器或 `m.end()`。 | 解引用前必判 `it != m.end()`。 |
| 判存在 | `m.count(key)` | 返回 `0` 或 `1`。 | — |
| 删除 | `m.erase(key)` | 删除对应键，返回删除个数（`0` 或 `1`）。 | — |
| 二分下界 | `m.lower_bound(key)` | 返回首个键 `>= key` 的迭代器（可能为 `m.end()`），复杂度 $O(\log n)$。 | 必须用成员函数 `m.lower_bound`，不要用全局 `std::lower_bound(m.begin(), ...)`（后者会退化成 $O(n)$）。 |
| 二分上界 | `m.upper_bound(key)` | 返回首个键 `> key` 的迭代器（可能为 `m.end()`），复杂度 $O(\log n)$。 | 同上。 |
| 最小键迭代器 | `m.begin()` | 返回指向最小键键值对的迭代器。 | 表空时 `m.begin() == m.end()`，不可解引用。 |
| 最大键迭代器 | `m.rbegin()` | 反向迭代器，指向最大键键值对。 | 取其键值用 `m.rbegin()->first` / `second`，判空先于访问。 |
| 取大小 | `m.size()` | 返回键值对个数。 | — |
| 判空 | `m.empty()` | 空表返回 `true`，否则 `false`。 | — |

## set 有序集合

头文件：`<set>`，底层红黑树，元素升序排列，单次操作 $O(\log n)$；`multiset` 允许重复元素。

| 操作 | 写法 | 返回值 / 副作用 | 避坑 |
| --- | --- | --- | --- |
| 创建去重集合 | `std::set<T> st;` | 初始化空有序集合（自动去重）。 | 集合中元素是只读的，不能通过 `*it = ...` 原地修改。 |
| 创建可重集合 | `std::multiset<T> mst;` | 初始化有序可重集合（允许多个相等元素）。 | 滑动窗口动态维护中位数/最值时常用。 |
| 插入 | `st.insert(x)` | 原地插入 `x`（`set` 会去重，`multiset` 总是插入）。 | — |
| 查找 | `st.find(x)` | 返回首个等于 `x` 的迭代器；未找到返回 `st.end()`。 | 解引用前先判 `it != st.end()`。 |
| 计数 | `st.count(x)` | `set` 返回 `0`/`1`；`multiset` 返回 `x` 出现次数。 | `multiset::count` 复杂度为 $O(\log n + \text{数量})$，判存在优先用 `find`。 |
| 按值删除 | `st.erase(x)` | 删除**所有**等于 `x` 的元素，返回删除个数。 | **`multiset` 用 `mst.erase(x)` 会把重复的 `x` 全删光**！ |
| 只删一个（可重集合） | `mst.erase(mst.find(x))` | 只删除 `find(x)` 指向的那一个元素，返回下一个迭代器。 | 调用前务必保证 `x` 在 `mst` 中（先 `auto it = mst.find(x); if (it != mst.end())`），传 `mst.end()` 是 UB。 |
| 二分下界 | `st.lower_bound(x)` | 返回首个 `>= x` 的迭代器，复杂度 $O(\log n)$。 | 同 `map`，必须调成员函数，不能用 `std::lower_bound`。 |
| 二分上界 | `st.upper_bound(x)` | 返回首个 `> x` 的迭代器，复杂度 $O(\log n)$。 | — |
| 取最小值 | `*st.begin()` | 返回最小元素的值。 | 访问前必判 `!st.empty()`。 |
| 取最大值 | `*st.rbegin()` | 返回最大元素的值。 | 访问前必判 `!st.empty()`。 |
| 取大小 | `st.size()` | 返回元素个数。 | — |
| 判空 | `st.empty()` | 空集合返回 `true`，否则 `false`。 | — |

## stack 栈

头文件：`<stack>`，后进先出（LIFO）容器适配器，不支持下标访问和迭代器遍历。

| 操作 | 写法 | 返回值 / 副作用 | 避坑 |
| --- | --- | --- | --- |
| 创建 | `std::stack<T> st;` | 初始化空栈（底层默认基于 `std::deque<T>`）。 | 不能用 `for (auto x : st)` 遍历。 |
| 入栈 | `st.push(x)` | 将元素压入栈顶，返回 `void`。 | — |
| 原地构造入栈 | `st.emplace(args...)` | 用参数直接在栈顶构造元素，返回 `void`。 | — |
| 看栈顶 | `st.top()` | 返回栈顶元素的引用 `T&`。 | 空栈调用是 UB，调用前必判 `!st.empty()`。 |
| 出栈 | `st.pop()` | 原地弹出栈顶元素，返回 `void`。 | **不返回值**，要先 `st.top()` 接住再 `st.pop()`；空栈调用是 UB。 |
| 取大小 | `st.size()` | 返回栈内元素个数。 | — |
| 判空 | `st.empty()` | 栈空返回 `true`，否则 `false`。 | 任何 `top()`/`pop()` 前（包括 `while` 条件左侧短路）先判 `!st.empty()`。 |

> **实战提示**：若最后需要把栈内元素按底到顶遍历或作为 `vector` 返回（如路径简化、单调栈存结果），直接用 `std::vector<T>` 配合 `push_back`、`back`、`pop_back` 模拟栈会更省事。

## queue 队列

头文件：`<queue>`，先进先出（FIFO）容器适配器，常用于 BFS，不支持下标和迭代器遍历。

| 操作 | 写法 | 返回值 / 副作用 | 避坑 |
| --- | --- | --- | --- |
| 创建 | `std::queue<T> q;` | 初始化空队列。 | 不能用范围 `for` 遍历。 |
| 入队 | `q.push(x)` | 将 `x` 插入队尾，返回 `void`。 | — |
| 原地构造入队 | `q.emplace(args...)` | 直接在队尾构造元素（如 `q.emplace(r, c)`），返回 `void`。 | — |
| 看队首 | `q.front()` | 返回队首元素引用 `T&`。 | 队列看队首是 `front()` 不是 `top()`；空队调用是 UB。 |
| 看队尾 | `q.back()` | 返回队尾元素引用 `T&`。 | 空队调用是 UB。 |
| 出队 | `q.pop()` | 原地弹出队首元素，返回 `void`。 | **不返回值**，需先 `q.front()` 接住再 `q.pop()`；空队调用是 UB。 |
| 取大小 | `q.size()` | 返回队列长度（多源 BFS 分批时用来快照当前层节点数 `int sz = q.size();`）。 | 写分批循环时必须先把 `q.size()` 存进局部变量，不能在循环条件里实时读 `q.size()`。 |
| 判空 | `q.empty()` | 队空返回 `true`，否则 `false`。 | 访问/出队前必判 `!q.empty()`。 |

## deque 双端队列

头文件：`<deque>`，首尾均可 $O(1)$ 增删，且支持随机下标访问，常用于**单调队列**（如滑动窗口最大值）。

| 操作 | 写法 | 返回值 / 副作用 | 避坑 |
| --- | --- | --- | --- |
| 创建 | `std::deque<T> dq;` | 初始化空双端队列。 | — |
| 队尾插入 | `dq.push_back(x)` | 在队尾插入 `x`，返回 `void`。 | — |
| 队首插入 | `dq.push_front(x)` | 在队首插入 `x`，返回 `void`。 | — |
| 队尾删除 | `dq.pop_back()` | 原地弹出队尾元素，返回 `void`。 | 空队列调用是 UB，且不返回值。 |
| 队首删除 | `dq.pop_front()` | 原地弹出队首元素，返回 `void`。 | 空队列调用是 UB，且不返回值。 |
| 看队首 | `dq.front()` | 返回队首元素引用。 | 空队列调用是 UB。 |
| 看队尾 | `dq.back()` | 返回队尾元素引用。 | 空队列调用是 UB。 |
| 下标访问 | `dq[i]` | 返回第 `i` 个元素的引用，复杂度 $O(1)$。 | 不做越界检查；底层是分段连续内存，不保证全部元素连续。 |
| 取大小 | `dq.size()` | 返回元素个数。 | — |
| 判空 | `dq.empty()` | 队空返回 `true`，否则 `false`。 | — |

## priority_queue 堆

头文件：`<queue>`；写小顶堆或自定义堆需补全底层容器，另需 `<vector>`、`<functional>`。

| 操作 | 写法 | 返回值 / 副作用 | 避坑 |
| --- | --- | --- | --- |
| 创建最大堆 | `std::priority_queue<T> pq;` | 初始化空大顶堆，堆顶为最大值。 | 仅写 1 个模板参数时默认底层用 `vector<T>`、比较器用 `less<T>`。 |
| 创建最小堆 | `std::priority_queue<T, std::vector<T>, std::greater<T>> pq;` | 初始化空小顶堆，堆顶为最小值。 | 想改第 3 个比较器参数时，**第 2 个底层容器参数不能跳过**。 |
| 区间建堆 | `std::priority_queue<T> pq(v.begin(), v.end());` | 用现有区间以 $O(n)$ 原地堆化建堆。 | 若指定自定义比较器，需把 3 个模板参数补全；循环 `push` 建堆则是 $O(n \log n)$。 |
| 仿函数自定义堆 | `std::priority_queue<T, std::vector<T>, Cmp> pq;` | 用自定义结构体 `Cmp` 作为比较器建堆。 | 尖括号里填类型名 `Cmp`；其 `operator()` 建议加尾置 `const`。 |
| Lambda 自定义堆 | `std::priority_queue<T, std::vector<T>, decltype(cmp)> pq(cmp);` | 用 `decltype(cmp)` 提取 lambda 类型，并在构造括号里传入 `cmp` 对象。 | 尖括号里要的是**类型**不是变量，末尾小括号 `(cmp)` 不能漏。 |
| 入堆 | `pq.push(x)` | 插入元素并上浮调整堆，复杂度 $O(\log n)$，返回 `void`。 | — |
| 原地构造入堆 | `pq.emplace(args...)` | 直接构造元素并调整堆，复杂度 $O(\log n)$。 | — |
| 看堆顶 | `pq.top()` | 返回堆顶元素的**常引用 `const T&`**，复杂度 $O(1)$。 | 返回的是只读常引用，不能修改堆顶元素；空堆调用是 UB。 |
| 弹出堆顶 | `pq.pop()` | 弹出堆顶并下沉重构堆，复杂度 $O(\log n)$，返回 `void`。 | **不返回值**，先 `pq.top()` 接住再 `pq.pop()`；空堆调用是 UB。 |
| 取大小 | `pq.size()` | 返回堆中元素个数。 | Top-K 维护固定大小 `k` 时常用 `if (pq.size() > k) pq.pop();`。 |
| 判空 | `pq.empty()` | 堆空返回 `true`，否则 `false`。 | — |

### 自定义比较器速记

1. **沉底口诀**：`cmp(a, b)` 返回 `true` → **左参数 `a` 优先级更低、往下沉（`b` 浮在上面）**。
   - **小顶堆**（想让更大的值沉下去）→ 写 `a > b`。
   - **大顶堆**（想让更小的值沉下去）→ 写 `a < b`。
2. **严格弱序红线**：相等时（平局）必须返回 `false`，因此只能写 `<` 或 `>`，**绝对不能写 `<=` 或 `>=`**（否则可能触发越界崩溃）。
3. **与 Python `sorted(key=...)` 的区别**：Python 的 `key` 只收**单个**元素返回排序键；C++ 的比较器收**两个**元素返回 `bool`，且模板尖括号里填**类型**。

```cpp
// 写法一：仿函数 struct（最稳妥，无需额外传构造参数）
struct CmpSecond {
    bool operator()(const std::pair<int, int>& a, const std::pair<int, int>& b) const {
        return a.second > b.second; // 左边频次更大时返回 true，让大值下沉 -> 小顶堆
    }
};

std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, CmpSecond> pq1;

// 写法二：Lambda + decltype（适合局部临时写）
auto cmp = [](const std::pair<int, int>& a, const std::pair<int, int>& b) {
    return a.second > b.second;
};

std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, decltype(cmp)> pq2(cmp);
```

## 迭代器和标准算法

头文件：`<algorithm>`（`accumulate` 用 `<numeric>`）。`v.begin()` 为首元素，`v.end()` 为末元素之后；`[first, last)` 均为左闭右开区间。

| 操作 | 写法 | 返回值 / 副作用 | 避坑 |
| --- | --- | --- | --- |
| 默认升序排序 | `std::sort(first, last)` | 原地按升序排序，返回 `void`，复杂度 $O(n \log n)$。 | 只能用于支持随机访问的容器（`vector`、`string`、`deque`），链表 `list` 不能用。 |
| 自定义排序 | `std::sort(first, last, comp)` | 原地按 `comp` 规则排序，返回 `void`。 | 与堆相反：`comp(a, b)` 返回 `true` 表示 **`a` 排在 `b` 前面**；同样严禁 `<=`/`>=`。 |
| 线性查找 | `std::find(first, last, x)` | 返回首个等于 `x` 的迭代器；未找到返回 `last`，复杂度 $O(n)$。 | `last`（如 `v.end()`）不能解引用，使用前先判 `it != last`。 |
| 二分下界 | `std::lower_bound(first, last, x)` | 返回升序区间中首个 `>= x` 的迭代器（可能为 `last`）。 | 仅适用于**已升序**区间；转下标用 `it - v.begin()`。 |
| 二分上界 | `std::upper_bound(first, last, x)` | 返回升序区间中首个 `> x` 的迭代器（可能为 `last`）。 | 注意与 `lower_bound` 的 `>=` / `>` 区别。 |
| 区间反转 | `std::reverse(first, last)` | 原地反转 `[first, last)` 元素，返回 `void`。 | 没有返回值，不能写成 `s = std::reverse(...)`。 |
| 区间填充 | `std::fill(first, last, val)` | 原地将区间全部覆写为 `val`，返回 `void`。 | 只覆写已有元素，不会改变容器大小。 |
| 区间累加 | `std::accumulate(first, last, init)` | 返回以 `init` 为初值的累加和（不改原区间，需 `<numeric>`）。 | 返回类型由 `init` 决定，防 `int` 溢出必须传 `0LL` 而非 `0`。 |
| 找最大元素 | `std::max_element(first, last)` | 返回指向区间最大元素的迭代器。 | 空区间返回 `last`，解引用 `*it` 前必判非空。 |
| 找最小元素 | `std::min_element(first, last)` | 返回指向区间最小元素的迭代器。 | 同上。 |
| 交换两值 | `std::swap(a, b)` | 原地交换 `a` 和 `b` 的值，返回 `void`。 | 对 `vector`/`string` 等大容器也是 $O(1)$ 交换内部指针，无深拷贝。 |
| 取较大值 | `std::max(a, b)` | 返回 `a` 和 `b` 中的较大者（多值比较可写 `std::max({a, b, c})`）。 | `a` 和 `b` 必须是同类型（如 `int` 和 `v.size()` 的 `size_t` 混写会编译报错）。 |
| 取较小值 | `std::min(a, b)` | 返回 `a` 和 `b` 中的较小者（多值可写 `std::min({a, b, c})`）。 | 同上。 |

## 链表和树的指针

`ListNode` 和 `TreeNode` 通常由题目提供，`p`、`q` 为节点指针。

| 操作 | 写法 | 返回值 / 副作用 | 避坑 |
| --- | --- | --- | --- |
| 声明空指针 | `ListNode* p = nullptr;` | 将指针初始化为空指针。 | 裸指针不初始化会变成野指针，声明时顺手赋 `nullptr`。 |
| 判空 | `p == nullptr` | 指针为空返回 `true`（也可简写 `!p`）。 | 解引用或访问成员前必须判空。 |
| 判非空 | `p != nullptr` | 指针非空返回 `true`（也可简写 `p`）。 | — |
| 新建节点 | `ListNode* node = new ListNode(val);` | 在堆上分配并构造一个节点，返回其指针。 | 做题常用虚拟头节点 `ListNode* dummy = new ListNode(0, head);` 省掉头节点特判。 |
| 访问节点值 | `p->val` | 读取或修改节点的值。 | `p` 为 `nullptr` 时用 `->` 直接崩溃。 |
| 访问链表下一节点 | `p->next` | 获取或修改 `next` 指针。 | 访问 `p->next->val` 前须同时保证 `p != nullptr && p->next != nullptr`。 |
| 访问左孩子 | `p->left` | 获取或修改左子节点指针。 | 同上，判空后再解引用。 |
| 访问右孩子 | `p->right` | 获取或修改右子节点指针。 | 同上。 |
| 移动指针变量 | `p = p->next` | 只改变变量 `p` 自己的指向，不改动链表/树结构。 | — |
| 修改节点连接 | `p->next = q` | 原地把 `p` 的后继指针改为指向 `q`（`left`/`right` 同理）。 | 断开旧连接前，若后续还需访问原节点必须先用临时指针保存旧地址。 |

## pair 二元组

头文件：`<utility>`（被 `<vector>`、`<unordered_map>` 等常用头间接包含，但显式引用最稳妥）。

| 操作 | 写法 | 返回值 / 副作用 | 避坑 |
| --- | --- | --- | --- |
| 创建初始化 | `std::pair<A, B> p = {a, b};` | 打包两个值成一个二元组。 | — |
| 自动推导创建 | `std::make_pair(a, b)` | 自动推导类型并返回 `std::pair`。 | 传参给函数时也常直接写花括号 `{a, b}` 触发隐式构造。 |
| 访问第一个元素 | `p.first` | 访问或修改第一个成员。 | 注意是成员**属性** `.first`，后面**不加括号**。 |
| 访问第二个元素 | `p.second` | 访问或修改第二个成员。 | 同样不加括号。 |
| 默认比较 | `p1 < p2` | 支持 `<`、`>`、`==` 默认字典序比较：先比 `first`，相等再比 `second`。 | 若把 `(次数, 元素)` 放进 `pair`，可直接用默认 `greater<pair<int, int>>` 建小顶堆，免写比较器。 |
| 按值解包 | `auto [a, b] = p;` | C++17 结构化绑定，将 `first`、`second` 拷贝到 `a`、`b`。 | 仅 C++17 及以上可用。 |
| 只读引用解包 | `const auto& [a, b] = p;` | C++17 只读零拷贝解包 `pair`。 | 修改 `a`/`b` 会被编译器拦截，安全省拷贝。 |

## 遍历与 auto 和 const

| 用法 | 写法 | 机制 / 作用 | 避坑 |
| --- | --- | --- | --- |
| 按值遍历 | `for (auto x : v)` | 自动推导类型，每次迭代调用元素**拷贝构造函数**复制一份给 `x`。 | 对 `string`/`vector` 等 STL 容器是**深拷贝**（申请新堆内存并复制全部数据，不同于 Python 仅绑引用），改 `x` 不影响原容器，且开销大。 |
| 可变引用遍历 | `for (auto& x : v)` | 直接绑定原容器元素内存，**零拷贝**，可原地修改原容器内的元素。 | 遍历期间不要对容器做 `push_back`/`erase` 等增删操作（会导致迭代器失效）。 |
| 只读引用遍历 | `for (const auto& x : v)` | **零拷贝 + 只读**，防止遍历时意外改坏原数据。 | 遍历 `pair`、`string`、`vector`、结构体时的**默认首选**。 |
| 哈希表解包遍历 | `for (const auto& [k, v] : m)` | C++17 结构化绑定只读遍历 `map`/`unordered_map`，零拷贝解包 `pair<const K, V>`。 | 若要原地修改 `value`，去掉 `const` 写成 `for (auto& [k, v] : m)`（此时 `k` 依然是只读）。 |
| 函数入参 `const` | `const std::pair<int, int>& a` | 传引用避免拷贝，并承诺函数体内部不修改传入的实参 `a`。 | 还能让引用绑定到临时对象或只读变量（非 `const` 引用绑不住临时值）。 |
| 函数尾置 `const` | `bool operator()(...) const` | **常成员函数**，修饰隐藏的 `this` 指针，承诺调用时**不修改当前结构体自身的任何成员**。 | 在 C++ 中 `const` 对象只能调用常成员函数；STL 容器内部常以 `const` 引用调比较器，漏写尾置 `const` 极易编译失败。 |
| 结构体声明 | `struct Cmp { ... };` | 定义类型 `Cmp`，C++ 中结构体名本身就是类型名。 | 不需要 C 语言风格的 `typedef struct Cmp { ... };`（不写别名时 `typedef` 多余）。 |
