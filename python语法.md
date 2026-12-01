# 常用方法

## "  ".join(iterable)->str

"  ".join() 传入的参数是一个==**可迭代的对象(iterable)**==，将这个列表中的所有元素用 " " 中的内容连接在一起并返回一个==**字符串**== 

- 参数：**可迭代对象**，其中每个元素都必须是**字符串**（`str`）。
- 返回值：把这些元素用 `" "` 作为分隔符拼接起来的**字符串**。
- 若可迭代对象为空，返回 `""`（空字符串）。

````python
"+".join(["a", "b", "c"])      # 列表 → "a+b+c"
"--".join(("a", "b", "c"))      # 元组 → "a--b--c"
"".join({"a", "b", "c"})      # 集合 → 顺序不定，如 "acb"
"-".join("abc")                # 字符串本身也是可迭代 → "a-b-c"
"  ".join(c for c in "abc")     # 生成器 → "a  b  c"
"  ".join({"a": 1, "b": 2})     # 字典迭代的是键 → "a  b"
"  ".join([])                   # 空列表 → ""
````



## sort() 和 sorted()

list.sort(key)->None：

sort是list的方法之一，只能对列表使用，sort对列表进行原地排序，最后返回None



sorted(iterable , key=lamda:... , reverse:False)->list

- 参数：**可迭代对象**，key:排序方法，reverse:False为升序排列。
- 返回值：按key排完序后的新列表



两者的key和reverse都相同

- **原列表可以改、且只关心排序结果** → 用 `list.sort()`（省内存，尤其大列表）。
- **不想动原数据 / 对象不是 list / 需要链式使用返回值** → 用 `sorted()`。
- **永远不要写 `x = list.sort()`**，要写 `x = sorted(list)` 或 `list.sort()` 后直接用 `list`。



# 字典

## 增删改查

````Python
# 增/改
d[key] = value              # 存在则更新，不存在则插入

# 查存在
key in d                    # True/False，O(1)
key not in d

# 取值
d[key]                      # 不存在 → KeyError
d.get(key)                  # 不存在 → None
d.get(key, default)         # 不存在 → default

# 判断值相等（先保证 key 存在）
if key in d and d[key] == x:
    ...

# 初始化 + 追加（分组）
d.setdefault(key, []).append(x)

# 计数
d[key] = d.get(key, 0) + 1
# 或
from collections import defaultdict
cnt = defaultdict(int); cnt[key] += 1

# 删除
d.pop(key)                  # 不存在 → KeyError
d.pop(key, None)            # 不存在 → 返回 None，不报错
del d[key]                  # 不存在 → KeyError
````





# 双端队列

## 基础操作

````python
from collections import deque

# 1. 传入多个元素（列表、元组、range 均可）
q1 = deque([1, 2, 3])        # deque([1, 2, 3])
q2 = deque((10, 20))         # deque([10, 20])
q3 = deque(range(4))         # deque([0, 1, 2, 3])

# 2. 字符串的常见坑：字符串本身是可迭代对象！
q4 = deque("abc")            # deque(['a', 'b', 'c']) -> 会被拆成单个字符
q5 = deque(["abc"])          # deque(['abc'])         -> 想存整个字符串必须套中括号

# 3. 定长队列 maxlen（做滑动窗口、日志缓冲、历史记录极好用）
q6 = deque([1, 2, 3], maxlen=3)
q6.append(4)                 # 队列已满，自动从左侧挤掉 1 -> deque([2, 3, 4])
q6.appendleft(0)             # 从左侧塞入，自动从右侧挤掉 4 -> deque([0, 2, 3])
````



### 写题时最容易踩的 4 个坑

1. **初始化漏掉中括号**： `deque()` 的参数必须是一个**可迭代对象**。如果你直接写 `q = deque(root)`，会立刻报错 `TypeError: 'TreeNode' object is not iterable`。必须写成 `q = deque([root])`，或者先建空队列再 `q.append(root)`。
2. **手滑写成 `q.pop()`**： `deque` 是双端队列，右侧也能弹出。`q.pop()` 弹出的是队尾元素（后进先出，直接退化成栈/DFS 了），写 BFS 队列时一定要盯紧写 **`q.popleft()`**。
3. **坐标初始化漏掉中括号（不报错，更隐蔽）**：`deque((r, c))` 会把元组拆开，队列变成 `deque([r, c])`，即**两个散开的整数**，到 `popleft()` 解包时才炸。必须写 `deque([(r, c)])`。
4. **把初始化的 `[]` 带进了 `append`**（994 腐烂的橘子踩过）：`q.append([(r, c)])` 放进去的是"装着一个元组的列表"，`r, c = q.popleft()` 报 `ValueError: not enough values to unpack (expected 2, got 1)`。

## `deque(...)` 与 `append(...)` 的区别

| 操作 | 参数含义 | 只有一个起点时 |
|---|---|---|
| `deque(x)` | **一堆**元素（会遍历 `x`，每个元素各自入队） | 包一层：`deque([root])`、`deque([(r, c)])` |
| `q.append(x)` | **一个**元素（原样放进去） | 不包：`q.append(node)`、`q.append((nr, nc))` |

> 和"指针/引用"无关：Python 变量全是引用，`root` 和 `(r, c)` 没区别。加不加 `[]` 只看函数要的是"一堆"还是"一个"。

````python
q = deque()
q.append((1, 2))     # deque([(1, 2)])        ✅ 元组
q.append([1, 2])     # 放进列表 [1, 2]         ⚠️ 能跑，但不推荐
q.append([(1, 2)])   # 放进 [(1, 2)]          ❌ 多套了一层

# 解包只看"里面是不是正好 2 个元素"，列表/元组都行
r, c = (1, 2)        # ✅
r, c = [1, 2]        # ✅
r, c = [(1, 2)]      # ❌ 只有 1 个元素 → not enough values to unpack
````

**坐标统一用元组 `q.append((nr, nc))`**：外层括号是函数调用，内层是元组。
- 坐标不该被修改，元组不可变，语义更准
- 元组可哈希，能放进 `visited = set()` 或当字典 key；列表会报 `unhashable type: 'list'`





# 闭包（Closure）

## 什么是闭包？

一句话定义：**内层函数 + 它所引用的外层函数局部变量（环境）**，合起来就是一个闭包。

### 常见误区：一定要“返回内层函数”才算闭包吗？

**不一定。** 只要内层函数引用了外层函数的局部变量，Python 在创建这个内层函数对象时就会把引用的外层变量打包进它的 `__closure__` 属性里——**无论外层函数有没有 `return` 它，它本质上都是闭包**。

教材里常强调“外层函数返回内层函数”，是因为这样才能体现闭包最核心的能力：**延长外层变量的生命周期**。对比两种常见形态：

| 形态 | 写法特征 | 典型用途 |
| --- | --- | --- |
| **局部闭包（不返回）** | 外层函数内定义并直接调用内层函数（如刷题时 `numIslands` 里写 `dfs`） | 省去把 `m, n, grid` 当参数层层透传 |
| **经典闭包（返回函数对象）** | 外层函数 `return inner`，外层调用结束后仍保留状态 | 工厂函数、计数器、**装饰器** |

```python
# 经典闭包：外层函数执行完后，count 不会销毁，被 inner 的 __closure__ 持续持有
def make_counter():
    count = 0

    def inc():
        nonlocal count
        count += 1
        return count

    return inc  # 返回的是函数对象本身，不加括号


c = make_counter()
print(c())  # 1
print(c())  # 2（记住了上次的状态）
print(c.__closure__[0].cell_contents)  # 2
```

## 访问与修改外层变量的 3 条规则（高频踩坑）

1. **只读外层变量**（如读 `m, n`）：直接读即可，不需要 `nonlocal`。
2. **修改可变对象的内容**（如 `grid[r][c] = '#'`、`res.append(x)`）：没有重新绑定变量名，不需要 `nonlocal`。
3. **重新赋值外层变量**（如 `count += 1`、`ans = max(ans, cur)`）：**必须加 `nonlocal 变量名`**，否则 Python 会把它当成内层局部变量，直接报 `UnboundLocalError`。

### 闭包的经典坑：循环延迟绑定

```python
# ❌ 坑：3 个函数共享同一个变量 i，循环结束后 i 变成 2，调用时全返回 2
funcs = [lambda: i for i in range(3)]
[f() for f in funcs]  # [2, 2, 2]

# ✅ 修法：用默认参数在定义当下把值固定住
funcs = [lambda i=i: i for i in range(3)]
[f() for f in funcs]  # [0, 1, 2]
```




# 装饰器（Decorator）

## 本质：闭包的语法糖

装饰器就是一个**接收函数、返回新函数**的经典闭包。它的外层变量首先就是**被传进来的原函数 `func` 本身**（还可以加上计数器等状态变量），内层 `wrapper` 把原函数包在中间加料后，返回 `wrapper` **顶替原来的函数名**。

### 最简裸装版（剥离所有语法糖）

```python
# 1. 定义装饰器（本质就是一个普通闭包）
def my_decorator(func):      # 外层变量 1：接住你手上的原函数 func
    count = 0                # 外层变量 2：装饰器自己的状态变量

    def wrapper():           # 内层函数：引用了外层的 func 和 count -> 触发闭包！
        nonlocal count
        count += 1
        print(f"--- 第 {count} 次调用前：洗手 ---")
        func()               # 执行你原本的函数
        print("--- 调用后：擦嘴 ---")

    return wrapper           # 把包好新逻辑的函数对象返回出去


# 2. 手上原有的普通函数
def eat():
    print("吃饭！")


# 3. 手动装饰（偷梁换柱：把 eat 这个名字指向返回的 wrapper）
eat = my_decorator(eat)

eat()
# --- 第 1 次调用前：洗手 ---
# 吃饭！
# --- 调用后：擦嘴 ---

eat()
# --- 第 2 次调用前：洗手 ---
# 吃饭！
# --- 调用后：擦嘴 ---
```

而 Python 的 `@` 符号，仅仅是省去写 `eat = my_decorator(eat)` 的语法糖：

```python
@my_decorator   # 完全等价于在定义完 eat 后自动执行 eat = my_decorator(eat)
def eat():
    print("吃饭！")
```

## 标准工程模板（记住这 4 点）

```python
import time
from functools import wraps


def timer(func):
    @wraps(func)  # 1. 保留原函数的 __name__、__doc__ 等元信息（工程必写）
    def wrapper(*args, **kwargs):  # 2. 用 *args, **kwargs 兼容任意参数
        start = time.perf_counter()
        result = func(*args, **kwargs)  # 3. 执行原函数并接住返回值
        cost = time.perf_counter() - start
        print(f"{func.__name__} 耗时: {cost:.4f}s")
        return result  # 4. 把原函数的返回值原样返回，否则外部拿到 None
    return wrapper


@timer
def add(a, b):
    return a + b


print(add(1, 2))  # 输出耗时并打印 3
```

## 带参数的装饰器（三层嵌套）

当装饰器本身需要传参（如 `@retry(times=3)`）时，只需在外面再套一层函数用来接收装饰器参数：

- 第 1 层 `retry(times)`：接收装饰器配置参数，返回真正的装饰器 `decorator`
- 第 2 层 `decorator(func)`：接收被装饰函数，返回 `wrapper`
- 第 3 层 `wrapper(*args, **kwargs)`：执行增强逻辑与原函数

```python
from functools import wraps


def retry(times=3):
    def decorator(func):
        @wraps(func)
        def wrapper(*args, **kwargs):
            for i in range(times):
                try:
                    return func(*args, **kwargs)
                except Exception as e:
                    if i == times - 1:
                        raise e
        return wrapper
    return decorator


@retry(times=3)
def fetch_data():
    ...
```

## 常用内置装饰器速查

- `@functools.cache` / `@functools.lru_cache(maxsize=None)`：自动记忆化缓存，刷递归/DP 题神器。
- `@property`：把方法伪装成只读属性访问（`obj.area` 而非 `obj.area()`）。
- `@staticmethod` / `@classmethod`：静态方法（不传 `self`）/ 类方法（传 `cls`）。
