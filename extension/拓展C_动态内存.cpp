// ============================================================
// 拓展方向 C · 动态内存（new[] / delete[] / unique_ptr）
// 姓名：杨秀芝    学号：202614870222
// 仓库：https://github.com/yxz522634/cpp-chapter6-study-session
//
// 编译（在仓库根目录执行）：
//   g++ -std=c++11 -I. "extension/拓展C_动态内存.cpp" -o ext_c
// 运行：./ext_c
//
// 本拓展沿用 main.cpp 的计费规则，回答一个问题：
// “把一组费用放进堆上的数组后，复制地址和复制内容到底差在哪里？”
// ============================================================
#include <iostream>
#include <memory>
#include <string>

#include "study_session.h"

using std::cout;
using std::endl;

// 用来演示 unique_ptr 自动释放的“费用对象”
class Fee {
private:
    int yuan;
    std::string owner;

public:
    Fee(int y, const std::string& who) : yuan(y), owner(who) {
        cout << "    [构造] Fee(" << yuan << ", " << owner << ")" << endl;
    }
    ~Fee() {
        cout << "    [析构] Fee 自动释放：" << owner << " 的费用对象" << endl;
    }
    int getYuan() const { return yuan; }
    void setYuan(int y) { yuan = y; }
    std::string getOwner() const { return owner; }
};

static void printArray(const char* label, const int* a, int n) {
    cout << "    " << label << " = { ";
    for (int i = 0; i < n; ++i) {
        cout << a[i] << (i + 1 < n ? ", " : " ");
    }
    cout << "}" << endl;
}

int main() {
    cout << "============================================================" << endl;
    cout << " 拓展 C · 动态内存：复制地址 vs 逐项复制内容" << endl;
    cout << "============================================================" << endl
         << endl;

    // ---------- 0. 先按第六章规则算出 3 条记录的费用 ----------
    StudySession records[3] = {
        StudySession(101, "张同学", STANDARD, Time(8, 10)),
        StudySession(202, "李同学", QUIET, Time(9, 0)),
        StudySession(303, "Chen Ming", STANDARD, Time(10, 0))
    };
    records[0].finish(Time(9, 5));      // 55 分钟 × 标准座 → 4 元
    records[1].finish(Time(10, 31));    // 91 分钟 × 安静座 → 12 元
    records[2].finish(Time(10, 30));    // 30 分钟 × 标准座 → 2 元

    const int n = 3;
    cout << "0. 三条记录的费用：" << endl;
    for (int i = 0; i < n; ++i) {
        cout << "    ";
        records[i].show();
    }
    cout << endl;

    // ---------- 1. 用 new[] 在堆上申请费用数组 ----------
    cout << "1. 用 new[] 申请费用数组：" << endl;
    int* fees = new int[n];
    for (int i = 0; i < n; ++i) {
        fees[i] = records[i].feeYuan();
    }
    printArray("fees", fees, n);
    cout << "    fees 本身是一个指针，存放堆上 3 个 int 的首地址：" << fees << endl
         << endl;

    // ---------- 2. 复制地址（浅拷贝）：两个指针共用一块内存 ----------
    cout << "2. 复制地址：int* alias = fees;" << endl;
    int* alias = fees;                     // 只复制了地址，没有新数组
    cout << "    alias = " << alias << "，fees = " << fees
         << "，两者完全相同 → 同一块内存" << endl;
    alias[0] = 100;                        // 通过 alias 修改
    cout << "    执行 alias[0] = 100 之后：" << endl;
    printArray("fees ", fees, n);
    printArray("alias", alias, n);
    cout << "    结论：改 alias[0] 时 fees[0] 也变成 100，因为它们是同一块内存的两个名字。"
         << endl;
    fees[0] = records[0].feeYuan();        // 复原，便于下一步演示
    cout << "    （为便于下一步演示，先把 fees[0] 复原为 " << fees[0] << "）" << endl
         << endl;

    // ---------- 3. 逐项复制内容（深拷贝）：两个数组互不影响 ----------
    cout << "3. 逐项复制内容：int* copy = new int[n]; 再逐项赋值" << endl;
    int* copy = new int[n];
    for (int i = 0; i < n; ++i) {
        copy[i] = fees[i];                 // 复制的是每个 int 的值
    }
    cout << "    copy = " << copy << "，fees = " << fees
         << "，地址不同 → 两块内存" << endl;
    printArray("fees（复制前）", fees, n);
    printArray("copy（复制前）", copy, n);

    copy[0] = 999;                         // 只改副本
    cout << "    执行 copy[0] = 999 之后：" << endl;
    printArray("fees（不受影响）", fees, n);
    printArray("copy（已修改）", copy, n);
    cout << "    结论：copy[0] 改成 " << copy[0] << "，fees[0] 仍是 " << fees[0]
         << "，两块内存各自独立。" << endl
         << endl;

    // ---------- 4. 对比小结 ----------
    cout << "4. 对比小结：" << endl;
    cout << "    复制地址 alias = fees   → 1 个数组，2 个指针；改一个两边都变，"
         << "重复 delete[] 会重复释放。" << endl;
    cout << "    复制内容 copy[i]=fees[i] → 2 个数组，2 个指针；改一个只影响自己，"
         << "各自 delete[] 才对。" << endl
         << endl;

    // ---------- 5. 用 delete[] 释放各自申请的数组 ----------
    cout << "5. 用 delete[] 释放各自用 new[] 申请的数组：" << endl;
    delete[] copy;      // copy 是自己申请的
    copy = nullptr;
    delete[] fees;      // fees 是 new[] 申请的
    fees = nullptr;
    alias = nullptr;    // alias 只是保存了 fees 的地址，绝不能 delete
    cout << "    delete[] copy; delete[] fees; 之后两个指针置空。" << endl;
    cout << "    alias 从未申请内存，只是保存地址，所以只置空、不 delete。" << endl
         << endl;

    // ---------- 6. unique_ptr 演示自动释放一个费用对象 ----------
    cout << "6. unique_ptr 演示自动释放一个费用对象：" << endl;
    {
        std::unique_ptr<Fee> total(new Fee(18, "三条记录合计"));
        cout << "    unique_ptr 管理的费用对象：" << total->getOwner()
             << " = " << total->getYuan() << " 元" << endl;
        cout << "    离开作用域，不需要写 delete：" << endl;
    }   // 作用域结束，unique_ptr 自动 delete
    cout << "    已回到 main，费用对象在离开作用域时被自动释放。" << endl
         << endl;

    cout << "============================================================" << endl;
    cout << " 拓展 C 演示结束" << endl;
    cout << "============================================================" << endl;
    return 0;
}
