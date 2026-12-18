// ============================================================
// 自习室计费单 —— 第六章扩展任务
// 姓名：杨秀芝    学号：202614870222
// 仓库：https://github.com/yxz522634/cpp-chapter6-study-session
//
// 编译：g++ -std=c++11 main.cpp -o study_session
// 运行：./study_session
// ============================================================
#include <iostream>
#include <iomanip>
#include <string>

#include "study_session.h"

using std::cout;
using std::endl;

// ============================================================
// 三个数组函数
// 数组长度通过 n 传入，循环条件一律用 i < n
// ============================================================

// 按编号查找：返回值是数组元素的地址，不是元素副本
StudySession* findById(StudySession* a, int n, int id) {
    for (int i = 0; i < n; ++i) {
        if (a[i].getId() == id) {
            return &a[i];          // 命中：返回这个元素的地址
        }
    }
    return nullptr;                // 未找到
}

// 统计已结束的记录数量（只读，不修改记录）
int countFinished(const StudySession* a, int n) {
    int count = 0;
    for (int i = 0; i < n; ++i) {
        if (a[i].isFinished()) {
            ++count;
        }
    }
    return count;
}

// 累加前 n 条记录的费用（只读，不修改记录）
int totalFee(const StudySession* a, int n) {
    int sum = 0;
    for (int i = 0; i < n; ++i) {
        sum += a[i].feeYuan();
    }
    return sum;
}

// ============================================================
// 极简检查工具：打印“通过 / 失败”，方便逐项对照任务书
// ============================================================
static int gPass = 0;
static int gFail = 0;
static bool gAllOk = true;

static void check(bool ok, const std::string& what) {
    cout << "    [" << (ok ? "通过" : "失败") << "] " << what << endl;
    if (ok) {
        ++gPass;
    } else {
        ++gFail;
        gAllOk = false;
    }
}

static void printAddress(const char* label, const void* p) {
    cout << "    " << label << " = " << p << endl;
}

// ============================================================
// 一、任务书规定的演示数据
// 101/张同学 标准座 08:10-09:05 → 55 分钟 / 4 元
// 202/李同学 安静座 09:00-10:31 → 91 分钟 / 12 元
// 303/Chen Ming 标准座 10:00 开始，未结束 → 使用中 / 0 元
// ============================================================
static void demoFromTaskBook() {
    cout << "==== 一、任务书规定的演示数据 ====" << endl;
    cout << "步骤：先画出对象数组，再用 findById 取得地址，最后通过指针 p 结算。" << endl
         << endl;

    StudySession records[3] = {
        StudySession(101, "张同学", STANDARD, Time(8, 10)),
        StudySession(202, "李同学", QUIET, Time(9, 0)),
        StudySession(303, "Chen Ming", STANDARD, Time(10, 0))
    };
    const int n = 3;

    // 通过指针查找 + 结算，303 号故意不结算
    StudySession* p = findById(records, n, 101);
    if (p != nullptr) {
        p->finish(Time(9, 5));
        cout << "findById(101) 命中，p 指向编号 " << p->getId() << "，已结算。" << endl;
    }
    p = findById(records, n, 202);
    if (p != nullptr) {
        p->finish(Time(10, 31));
        cout << "findById(202) 命中，p 指向编号 " << p->getId() << "，已结算。" << endl;
    }
    p = findById(records, n, 303);
    if (p != nullptr) {
        cout << "findById(303) 命中，p 指向编号 " << p->getId() << "，保持使用中。" << endl;
    }
    cout << endl;

    cout << "数组中的全部记录：" << endl;
    for (int i = 0; i < n; ++i) {
        cout << "  records[" << i << "] ";
        records[i].show();
    }

    int done = countFinished(records, n);
    int fee = totalFee(records, n);
    cout << "  汇总：已结束 " << done << " 条，使用中 " << n - done
         << " 条，总费用 " << fee << " 元" << endl;

    check(done == 2, "已结束 2 条");
    check(n - done == 1, "使用中 1 条");
    check(fee == 16, "总费用 16 元");
    cout << endl;
}

// ============================================================
// 二、必做测试 1~11
// ============================================================

// 测试 1：Time 的默认构造与带参构造
static void test1() {
    cout << "---- 测试 1：默认 Time；Time(8,10) ----" << endl;

    Time t0;
    cout << "    默认 Time：";
    t0.show();
    cout << " / " << t0.toMinutes() << " 分钟" << endl;
    check(t0.toMinutes() == 0, "默认 Time 为 00:00 / 0 分钟");

    Time t1(8, 10);
    cout << "    Time(8,10)：";
    t1.show();
    cout << " / " << t1.toMinutes() << " 分钟" << endl;
    check(t1.toMinutes() == 490, "Time(8,10) 为 08:10 / 490 分钟");

    Time bad(25, 70);   // 非法数据被规整为 00:00
    cout << "    Time(25,70) 被规整为 ";
    bad.show();
    cout << endl;
    check(bad.toMinutes() == 0, "非法时间被规整为 00:00");
    cout << endl;
}

// 测试 2：新记录尚未结束
static void test2() {
    cout << "---- 测试 2：新记录尚未结束 ----" << endl;

    StudySession s(101, "张同学", STANDARD, Time(8, 10));
    cout << "    ";
    s.show();
    check(!s.isFinished(), "isFinished 为 false");
    check(s.durationMinutes() == 0, "时长为 0 分钟");
    check(s.feeYuan() == 0, "费用为 0 元");
    cout << endl;
}

// 测试 3：标准座 55 分钟；安静座 91 分钟
static void test3() {
    cout << "---- 测试 3：标准座 55 分钟；安静座 91 分钟 ----" << endl;

    StudySession a(101, "张同学", STANDARD, Time(8, 10));
    a.finish(Time(9, 5));
    cout << "    ";
    a.show();
    check(a.durationMinutes() == 55, "时长为 55 分钟");
    check(a.feeYuan() == 4, "标准座 55 分钟收费 4 元（2 段 × 2 元）");

    StudySession b(202, "李同学", QUIET, Time(9, 0));
    b.finish(Time(10, 31));
    cout << "    ";
    b.show();
    check(b.durationMinutes() == 91, "时长为 91 分钟");
    check(b.feeYuan() == 12, "安静座 91 分钟收费 12 元（4 段 × 3 元）");
    cout << endl;
}

// 测试 4：30 分钟与 31 分钟的边界
static void test4() {
    cout << "---- 测试 4：标准座 30 分钟；31 分钟 ----" << endl;

    StudySession a(111, "王同学", STANDARD, Time(13, 0));
    a.finish(Time(13, 30));
    cout << "    30 分钟：";
    a.show();
    check(a.feeYuan() == 2, "30 分钟恰好 1 段，收费 2 元");

    StudySession b(112, "赵同学", STANDARD, Time(13, 0));
    b.finish(Time(13, 31));
    cout << "    31 分钟：";
    b.show();
    check(b.feeYuan() == 4, "31 分钟进入第 2 段，收费 4 元");
    cout << endl;
}

// 测试 5：结束时间等于或早于开始时间
static void test5() {
    cout << "---- 测试 5：结束时间等于或早于开始；再给合法时间 ----" << endl;

    StudySession s(101, "张同学", STANDARD, Time(8, 10));

    bool r1 = s.finish(Time(8, 10));   // 等于开始时间
    cout << "    finish(08:10) 返回 " << (r1 ? "true" : "false")
         << "，状态 " << (s.isFinished() ? "已结束" : "使用中") << endl;
    check(r1 == false, "结束时间等于开始时间返回 false");
    check(!s.isFinished() && s.feeYuan() == 0, "状态不变，仍为使用中、0 元");

    bool r2 = s.finish(Time(8, 5));    // 早于开始时间
    cout << "    finish(08:05) 返回 " << (r2 ? "true" : "false")
         << "，状态 " << (s.isFinished() ? "已结束" : "使用中") << endl;
    check(r2 == false, "结束时间早于开始时间返回 false");

    bool r3 = s.finish(Time(9, 0));    // 合法时间
    cout << "    finish(09:00) 返回 " << (r3 ? "true" : "false") << "，";
    s.show();
    check(r3 == true, "合法结束时间返回 true");
    check(s.durationMinutes() == 50 && s.feeYuan() == 4, "结算为 50 分钟 / 4 元");
    cout << endl;
}

// 测试 6：重复结算已完成的记录
static void test6() {
    cout << "---- 测试 6：再次结束已完成的记录 ----" << endl;

    StudySession s(101, "张同学", STANDARD, Time(8, 10));
    s.finish(Time(9, 5));
    int feeBefore = s.feeYuan();
    std::string periodBefore = s.periodText();
    cout << "    首次结算后：";
    s.show();

    bool again = s.finish(Time(10, 0));
    cout << "    再次 finish(10:00) 返回 " << (again ? "true" : "false") << "，";
    s.show();
    check(again == false, "重复结算返回 false");
    check(s.feeYuan() == feeBefore, "费用仍为 4 元，未被改写");
    check(s.periodText() == periodBefore, "结束时间仍为 09:05，未被改写");
    cout << endl;
}

// 测试 7：查找数组首、末、缺失编号
static void test7() {
    cout << "---- 测试 7：查找首、末、缺失编号 ----" << endl;

    StudySession records[3] = {
        StudySession(101, "张同学", STANDARD, Time(8, 10)),
        StudySession(202, "李同学", QUIET, Time(9, 0)),
        StudySession(303, "Chen Ming", STANDARD, Time(10, 0))
    };
    const int n = 3;

    StudySession* p1 = findById(records, n, 101);
    StudySession* p2 = findById(records, n, 303);
    StudySession* p3 = findById(records, n, 999);

    printAddress("&records[0]", &records[0]);
    printAddress("findById(101)", p1);
    printAddress("&records[2]", &records[2]);
    printAddress("findById(303)", p2);
    printAddress("findById(999)", p3);

    check(p1 == &records[0], "101 返回 records[0] 的地址（与 &records[0] 相同）");
    check(p2 == &records[2], "303 返回 records[2] 的地址（与 &records[2] 相同）");
    check(p3 == nullptr, "999 返回 nullptr");
    cout << endl;
}

// 测试 8：通过 101 号记录的指针结算
static void test8() {
    cout << "---- 测试 8：通过 101 号记录的指针结算 ----" << endl;

    StudySession records[3] = {
        StudySession(101, "张同学", STANDARD, Time(8, 10)),
        StudySession(202, "李同学", QUIET, Time(9, 0)),
        StudySession(303, "Chen Ming", STANDARD, Time(10, 0))
    };
    const int n = 3;

    cout << "    结算前：" << endl;
    for (int i = 0; i < n; ++i) {
        cout << "      records[" << i << "] ";
        records[i].show();
    }

    StudySession* p = findById(records, n, 101);
    if (p != nullptr) {
        printAddress("p", p);
        printAddress("&records[0]", &records[0]);
        p->finish(Time(9, 5));   // 通过指针修改数组元素
    }

    cout << "    结算后：" << endl;
    for (int i = 0; i < n; ++i) {
        cout << "      records[" << i << "] ";
        records[i].show();
    }
    check(records[0].isFinished() && records[0].feeYuan() == 4,
          "records[0] 变为已结束，55 分钟 / 4 元");
    check(!records[1].isFinished() && !records[2].isFinished(),
          "records[1]、records[2] 状态不变");
    cout << endl;
}

// 测试 9：按第 2 页数据汇总；n 为 0
static void test9() {
    cout << "---- 测试 9：按演示数据汇总；n 为 0 ----" << endl;

    StudySession records[3] = {
        StudySession(101, "张同学", STANDARD, Time(8, 10)),
        StudySession(202, "李同学", QUIET, Time(9, 0)),
        StudySession(303, "Chen Ming", STANDARD, Time(10, 0))
    };
    const int n = 3;
    StudySession* p = findById(records, n, 101);
    if (p != nullptr) p->finish(Time(9, 5));
    p = findById(records, n, 202);
    if (p != nullptr) p->finish(Time(10, 31));

    int done = countFinished(records, n);
    int fee = totalFee(records, n);
    cout << "    n = 3：已结束 " << done << " 条，总费用 " << fee << " 元" << endl;
    check(done == 2 && fee == 16, "已结束 2 条、总费用 16 元");

    int done0 = countFinished(records, 0);
    int fee0 = totalFee(records, 0);
    cout << "    n = 0：已结束 " << done0 << " 条，总费用 " << fee0 << " 元" << endl;
    check(done0 == 0 && fee0 == 0, "n 为 0 时两项均为 0（循环不执行）");
    cout << endl;
}

// 测试 10：复制未结束的 101 号记录为 backup
static void test10() {
    cout << "---- 测试 10：复制未结束的 101 号记录为 backup ----" << endl;

    StudySession records[3] = {
        StudySession(101, "张同学", STANDARD, Time(8, 10)),
        StudySession(202, "李同学", QUIET, Time(9, 0)),
        StudySession(303, "Chen Ming", STANDARD, Time(10, 0))
    };
    const int n = 3;

    StudySession backup = records[0];     // 对象复制：内容相同，另一块内存
    printAddress("&records[0]", &records[0]);
    printAddress("&backup", &backup);

    records[0].finish(Time(9, 5));        // 原记录 55 分钟
    backup.finish(Time(8, 40));           // 副本 30 分钟

    cout << "    原记录：";
    records[0].show();
    cout << "    backup：";
    backup.show();

    check(records[0].durationMinutes() == 55 && records[0].feeYuan() == 4,
          "原记录 55 分钟 / 4 元");
    check(backup.durationMinutes() == 30 && backup.feeYuan() == 2,
          "backup 30 分钟 / 2 元（两次结算互不影响）");

    int fee = totalFee(records, n);
    cout << "    原数组汇总（n = 3）：总费用 " << fee << " 元" << endl;
    check(fee == 4, "backup 不加入原数组汇总，仍为 4 元");
    cout << "    说明：4 元（原数组）+ 2 元（backup）= 6 元，但汇总只算数组里的 3 条。" << endl;
    cout << endl;
}

// 测试 11：姓名设为 Chen Ming，再读取和显示
static void test11() {
    cout << "---- 测试 11：姓名设为 Chen Ming，再读取和显示 ----" << endl;

    StudySession s(303, "临时", STANDARD, Time(10, 0));
    s.setName("Chen Ming");

    std::string got = s.getName();
    cout << "    getName() 返回 [" << got << "]，长度 " << got.size() << " 个字符" << endl;
    cout << "    ";
    s.show();

    check(got == "Chen Ming", "姓名完整读出为 Chen Ming");
    check(got.find(' ') != std::string::npos, "姓名中间的 1 个空格被保留");
    check(got.size() == 9, "长度 9（含空格）");
    cout << endl;
}

// ============================================================
// main
// ============================================================
int main() {
    cout << "============================================================" << endl;
    cout << " 自习室计费单 · 第六章 对象数组 / 指针查找 / 批量统计" << endl;
    cout << " 杨秀芝  202614870222" << endl;
    cout << "============================================================" << endl
         << endl;

    demoFromTaskBook();

    cout << "==== 二、必做测试 1~11 ====" << endl << endl;
    test1();
    test2();
    test3();
    test4();
    test5();
    test6();
    test7();
    test8();
    test9();
    test10();
    test11();

    cout << "============================================================" << endl;
    cout << " 检查结果：通过 " << gPass << " 项，失败 " << gFail << " 项" << endl;
    cout << (gAllOk ? " 全部测试通过，与任务书预期一致。" : " 存在未通过项，请检查。") << endl;
    cout << " 对象数组与指针的关系图见 design.pdf。" << endl;
    cout << "============================================================" << endl;

    return gAllOk ? 0 : 1;
}
