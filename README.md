# 自习室计费单

姓名：杨秀芝
学号：202614870222

第六章扩展任务：从一条记录扩展到一组记录，用**对象数组 + 指针查找**完成保存、结算、批量统计。

## 功能

沿用第四章的 `Time` 与 `StudySession` 类，加入姓名与数组操作：

- `Time`：只有合法的 24 小时制数据，非法值（如 `Time(25, 70)`）规整为 `00:00`，`toMinutes()` 换算成当天第几分钟，便于比较先后、计算时长。
- `StudySession`：新增 `std::string name` 成员和 `getId()` / `getName()` / `setName()`；保留 `finish()`、`isFinished()`、`durationMinutes()`、`feeYuan()`、`show()`。
- 计费规则沿用第四章：标准座 2 元 / 30 分钟，安静座 3 元 / 30 分钟，不足 30 分钟也按一段计费，`总费用 = 段数 × 单价`。初始状态“使用中”，时长与费用均为 0。
- `finish(Time)`：首次调用且结束时间晚于开始时间时返回 `true` 并结算；重复结算、或结束时间不晚于开始时间时返回 `false`，记录状态不变。
- 三个数组函数（数组长度通过 `n` 传入，循环条件一律 `i < n`，统计函数只读不改）：

  | 函数 | 作用 |
  |---|---|
  | `StudySession* findById(StudySession* a, int n, int id)` | 遍历前 n 个元素，匹配编号返回 `&a[i]`，未找到返回 `nullptr` |
  | `int countFinished(const StudySession* a, int n)` | 统计已结束的记录数量 |
  | `int totalFee(const StudySession* a, int n)` | 累加前 n 条记录的费用 |

- 演示数据（任务书第 5 页）：101/张同学 标准座 08:10–09:05、202/李同学 安静座 09:00–10:31、303/Chen Ming 标准座 10:00 起未结束；结算通过 `findById` 取得地址后用 `p->finish(...)` 完成，汇总为**已结束 2 条、使用中 1 条、总费用 16 元**。

## 文件结构

```
cpp-chapter6-study-session/
├── main.cpp                  # 演示数据 + 必做测试 1~11 + 三个数组函数
├── study_session.h           # Time、SeatType、StudySession 类定义
├── extension/
│   └── 拓展C_动态内存.cpp     # 拓展方向 C：new[] / delete[] / unique_ptr
├── design.pdf                # 对象数组与指针关系图 + 四问回答（1 页）
├── README.md
└── .gitignore
```

## 编译与运行

需要支持 C++11 的编译器（测试环境 g++ 11.4，`-Wall -Wextra` 无警告）。

```bash
# 主程序
g++ -std=c++11 main.cpp -o study_session
./study_session

# 拓展 C（在仓库根目录执行，需要 -I. 找到头文件）
g++ -std=c++11 -I. "extension/拓展C_动态内存.cpp" -o ext_c
./ext_c
```

主程序返回 0 表示全部检查通过，返回 1 表示存在未通过项。

## 测试结果摘要

实际运行 `./study_session` 的输出摘要，11 组必做测试共 36 项检查**全部通过**：

| 编号 | 场景 | 预期 | 实测 |
|---|---|---|---|
| 1 | 默认 `Time`；`Time(8,10)` | 00:00 / 0 分钟；08:10 / 490 分钟 | 一致 |
| 2 | 新记录尚未结束 | `isFinished` 为 false，时长与费用为 0 | 一致 |
| 3 | 标准座 55 分钟；安静座 91 分钟 | 4 元；12 元 | 一致 |
| 4 | 标准座 30 分钟；31 分钟 | 2 元；4 元 | 一致 |
| 5 | 结束时间等于、早于开始时间；再给合法时间 | false、false；合法时 true | 一致 |
| 6 | 再次结束已完成的记录 | false，费用与结束时间保持不变 | 一致（仍 4 元、仍 09:05） |
| 7 | 查找首、末、缺失编号 | 101→`&records[0]`、303→`&records[2]`，999→`nullptr` | 一致（地址完全相同） |
| 8 | 通过 101 号记录的指针结算 | `records[0]` 变为已结束，其余不变 | 一致 |
| 9 | 按演示数据汇总；n 为 0 | 已结束 2 条、16 元；n = 0 时两项均为 0 | 一致 |
| 10 | 复制未结束记录为 backup，原记录 55 分钟、backup 30 分钟 | 原记录 4 元、backup 2 元，backup 不进数组汇总 | 一致（汇总仍 4 元） |
| 11 | 姓名设为 `Chen Ming` 后读取与显示 | 空格保留、姓名完整 | 一致（长度 9，含 1 个空格） |

关键输出片段：

```
  records[0] 编号 101 | 姓名 张同学 | 标准座 | 08:10-09:05 | 55 分钟 | 4 元 | 已结束
  records[1] 编号 202 | 姓名 李同学 | 安静座 | 09:00-10:31 | 91 分钟 | 12 元 | 已结束
  records[2] 编号 303 | 姓名 Chen Ming | 标准座 | 10:00-使用中 | 0 分钟 | 0 元 | 使用中
  汇总：已结束 2 条，使用中 1 条，总费用 16 元
```

```
 检查结果：通过 36 项，失败 0 项
 全部测试通过，与任务书预期一致。
```

## 拓展方向

**选择 C · 动态内存**（`extension/拓展C_动态内存.cpp`），在三条已结算记录（4 元、12 元、2 元）的费用上演示三件事：

1. 用 `new[]` 在堆上申请费用数组 `int* fees = new int[n]`，逐项写入各条记录的费用。
2. **复制地址**：`int* alias = fees;` 只复制了地址，两个指针指向同一块内存。执行 `alias[0] = 100` 后 `fees[0]` 也变成 100 —— 一个数组、两个名字。
3. **逐项复制内容**：`int* copy = new int[n]` 后逐个 `copy[i] = fees[i]`，地址不同、内存不同。执行 `copy[0] = 999` 后 `fees[0]` 仍为 4 —— 互不影响。
4. 各自 `delete[]` 释放并置空：`delete[] copy; delete[] fees;`，而 `alias` 只是保存地址、从未申请内存，只能置空不能 delete。
5. 另用 `std::unique_ptr<Fee>` 管理一个“费用对象”，离开作用域时自动调用析构函数，不需要手写 `delete`：

```
    [构造] Fee(18, 三条记录合计)
    unique_ptr 管理的费用对象：三条记录合计 = 18 元
    [析构] Fee 自动释放：三条记录合计 的费用对象
```

结论：复制地址和复制内容看起来都是一行赋值，但前者得到的是同一块内存的第二个入口，后者才是真正的数据副本 —— 这也正是测试 10 里 `StudySession backup = records[0];` 属于内容复制、而 `StudySession* p` 属于地址复制的原因。

## 设计与说明

`design.pdf`（1 页）画出 `records[0]`、`records[1]`、`records[2]` 与指针 `p`、备份对象 `backup` 的关系，并回答四个问题：

1. `findById` 返回的地址属于数组里编号命中的那个元素本身，指向 `records[i]` 这块内存，不是新对象。
2. `p->finish(...)` 等价于 `(*p).finish(...)`，直接改 p 所指对象，所以数组元素随之改变。
3. `backup` 复制内容（默认拷贝构造，逐成员按值复制，另一块内存）；`p` 复制地址（同一个对象）。
4. 姓名用 `std::string` 保存，空格是普通字符不会被截断；读取带空格的姓名要用 `getline(cin, name)`，`cin >> name` 会在空白处截断。

## GitHub

仓库地址：https://github.com/yxz522634/cpp-chapter6-study-session

本次提交（按时间顺序）：

| 提交哈希 | 提交信息 | 内容 |
|---|---|---|
| `27db8fa` | feat: Time 与 StudySession 增加姓名接口 | `study_session.h`：`string name`、`getId/getName/setName`，保留原有计费与 `finish` 规则 |
| `d139336` | feat: 对象数组、指针查找与批量统计 | `main.cpp`：`findById/countFinished/totalFee`，任务书演示数据与测试 1~11 |
| `1e5dd14` | feat: 拓展 C 动态内存 | `extension/拓展C_动态内存.cpp`：`new[]`、复制地址 vs 逐项复制、`delete[]`、`unique_ptr` |
| 本次提交 | docs: 关系图与 README | `design.pdf`（1 页关系图 + 四问回答）、`README.md` |
