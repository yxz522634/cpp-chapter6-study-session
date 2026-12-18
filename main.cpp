/ ============================================================================
//  自习室计费单  ——  第六章扩展任务
//  学号：202614870302        姓名：梁婧瑶
//
//  内容：Time / StudySession 两个类 + 对象数组 + 指针查找 + 批量统计 + 11 项测试
//  编译：g++ -std=c++11 main.cpp -o main
// ============================================================================

#include <iostream>
#include <string>
#include <iomanip>

#ifdef _WIN32
#include <cstdlib>
#endif

using namespace std;

// ----------------------------------------------------------------------------
//  0. 测试计分用的全局变量
// ----------------------------------------------------------------------------
static int g_total = 0;   // 检查项总数
static int g_fail  = 0;   // 不通过项数

// ----------------------------------------------------------------------------
//  1. Time 类（沿用第四章）
// ----------------------------------------------------------------------------
class Time {
private:
    int hour;
    int minute;

public:
    Time() : hour(0), minute(0) {}                 // 默认 00:00
    Time(int h, int m) : hour(0), minute(0) { setTime(h, m); }

    int getHour()   const { return hour; }
    int getMinute() const { return minute; }

    // 24 小时制合法性检查：不合法则不修改并返回 false
    bool setTime(int h, int m) {
        if (h < 0 || h > 23 || m < 0 || m > 59) return false;
        hour = h;
        minute = m;
        return true;
    }

    // 换算成"从 00:00 起过了多少分钟"，方便做减法
    int toMinutes() const { return hour * 60 + minute; }

    void show() const {
        cout << setfill('0') << setw(2) << hour << ':'
             << setw(2) << minute << setfill(' ');
    }
};

// ----------------------------------------------------------------------------
//  2. StudySession 类（新增 name 与 getId / getName / setName）
// ----------------------------------------------------------------------------
class StudySession {
public:
    static const int SEGMENT_MINUTES = 30;   // 每 30 分钟算一段
    static const int PRICE_STANDARD  = 2;    // 标准座 2 元/段
    static const int PRICE_QUIET     = 3;    // 安静座 3 元/段

private:
    int    id;          // 编号
    string name;        // 姓名（内部可含空格）
    string seatType;    // "Standard" 标准座 / "Quiet" 安静座
    Time   startTime;   // 开始时间
    Time   endTime;     // 结束时间（未结束时无意义）
    bool   finished;    // 是否已结算
    int    minutes;     // 时长（分钟）
    int    fee;         // 费用（元）

public:
    // 默认构造：编号 0、姓名空、标准座、00:00 开始、使用中、时长与费用为 0
    StudySession()
        : id(0), name(""), seatType("Standard"),
          finished(false), minutes(0), fee(0) {}

    // 带参构造：编号、座位类型、开始时间、姓名（初始状态一定是"使用中"）
    StudySession(int id_, const string& name_, const string& seat_,
                 const Time& start_)
        : id(id_), name(name_), seatType(seat_), startTime(start_),
          finished(false), minutes(0), fee(0) {}

    // ---- 访问接口 ----
    int    getId()       const { return id; }
    string getName()     const { return name; }
    string getSeatType() const { return seatType; }
    Time   getStartTime()const { return startTime; }
    Time   getEndTime()  const { return endTime; }
    void   setName(const string& n) { name = n; }   // 姓名可修改

    // 座位单价（每 30 分钟）
    int unitPrice() const {
        return (seatType == "Quiet") ? PRICE_QUIET : PRICE_STANDARD;
    }

    // 中文座位名，仅用于显示
    string seatName() const {
        return (seatType == "Quiet") ? "安静座" : "标准座";
    }

    // --------------------------------------------------------------
    //  结算：首次、且结束时间晚于开始时间时成功
    //  返回 true  —— 结算成功，时长与费用被写入
    //  返回 false —— 已结算过，或结束时间不晚于开始时间（状态不变）
    // --------------------------------------------------------------
    bool finish(const Time& end) {
        if (finished) return false;                        // 重复结算
        int d = end.toMinutes() - startTime.toMinutes();   // 当天内相减
        if (d <= 0) return false;                          // 不晚于开始时间
        endTime  = end;
        minutes  = d;
        // 不足 30 分钟按一段计费 —— 向上取整
        int segment = (d + SEGMENT_MINUTES - 1) / SEGMENT_MINUTES;
        fee      = segment * unitPrice();
        finished = true;
        return true;
    }

    bool isFinished()      const { return finished; }
    int  durationMinutes() const { return minutes; }
    int  feeYuan()         const { return fee; }

    void show() const {
        cout << "编号 " << id
             << " | 姓名 " << name
             << " | " << seatName() << " | ";
        startTime.show();
        cout << "-";
        if (finished) endTime.show();
        else          cout << "--:--";
        cout << " | " << (finished ? "已结束" : "使用中")
             << " | " << minutes << " 分钟"
             << " | " << fee << " 元\n";
    }
};

// ----------------------------------------------------------------------------
//  3. 三个数组函数（长度一律通过 n 传入，循环用 i < n）
// ----------------------------------------------------------------------------

// 按编号查找：找到返回 &a[i]（元素本身的地址），找不到返回 nullptr
StudySession* findById(StudySession* a, int n, int id) {
    for (int i = 0; i < n; ++i) {
        if (a[i].getId() == id) return &a[i];   // 只保存地址，不复制对象
    }
    return nullptr;
}

// 统计已结束的记录条数（只读，不修改记录）
int countFinished(const StudySession* a, int n) {
    int c = 0;
    for (int i = 0; i < n; ++i) {
        if (a[i].isFinished()) ++c;
    }
    return c;
}

// 累加前 n 条记录的费用（只读，不修改记录）
int totalFee(const StudySession* a, int n) {
    int sum = 0;
    for (int i = 0; i < n; ++i) {
        sum += a[i].feeYuan();
    }
    return sum;
}

// 显示全部记录
void showAll(const StudySession* a, int n) {
    for (int i = 0; i < n; ++i) {
        cout << "records[" << i << "]  ";
        a[i].show();
    }
}

// ----------------------------------------------------------------------------
//  4. 测试辅助
// ----------------------------------------------------------------------------
void checkBool(const string& label, bool actual, bool expect) {
    ++g_total;
    bool ok = (actual == expect);
    if (!ok) ++g_fail;
    cout << "    " << label << "：预期 " << (expect ? "true" : "false")
         << "，实际 " << (actual ? "true" : "false")
         << (ok ? "  [通过]" : "  [不通过]") << "\n";
}

void checkInt(const string& label, int actual, int expect) {
    ++g_total;
    bool ok = (actual == expect);
    if (!ok) ++g_fail;
    cout << "    " << label << "：预期 " << expect
         << "，实际 " << actual
         << (ok ? "  [通过]" : "  [不通过]") << "\n";
}

void checkStr(const string& label, const string& actual, const string& expect) {
    ++g_total;
    bool ok = (actual == expect);
    if (!ok) ++g_fail;
    cout << "    " << label << "：预期 \"" << expect
         << "\"，实际 \"" << actual << "\""
         << (ok ? "  [通过]" : "  [不通过]") << "\n";
}

// ----------------------------------------------------------------------------
//  5. 11 项测试
// ----------------------------------------------------------------------------

// 测试1　默认 Time；Time(8,10)
void test1() {
    cout << "\n[测试1] 默认 Time 与 Time(8,10)\n";
    Time t0;
    cout << "    默认 Time = ";
    t0.show();
    cout << "，共 " << t0.toMinutes() << " 分钟\n";
    checkInt("默认 Time 分钟数", t0.toMinutes(), 0);

    Time t1(8, 10);
    cout << "    Time(8,10) = ";
    t1.show();
    cout << "，共 " << t1.toMinutes() << " 分钟\n";
    checkInt("Time(8,10) 分钟数", t1.toMinutes(), 490);
    checkInt("Time(8,10) 小时", t1.getHour(), 8);
    checkInt("Time(8,10) 分钟", t1.getMinute(), 10);
}

// 测试2　新记录尚未结束
void test2() {
    cout << "\n[测试2] 新记录尚未结束\n";
    StudySession s(101, "张同学", "Standard", Time(8, 10));
    s.show();
    checkBool("isFinished()", s.isFinished(), false);
    checkInt("durationMinutes()", s.durationMinutes(), 0);
    checkInt("feeYuan()", s.feeYuan(), 0);
}

// 测试3　标准座 55 分钟 = 4 元；安静座 91 分钟 = 12 元
void test3() {
    cout << "\n[测试3] 标准座 55 分钟 / 安静座 91 分钟\n";

    StudySession a(101, "张同学", "Standard", Time(8, 10));
    bool ok = a.finish(Time(9, 5));
    a.show();
    checkBool("标准座 finish 返回值", ok, true);
    checkInt("标准座时长", a.durationMinutes(), 55);
    checkInt("标准座费用（2 段 x 2 元）", a.feeYuan(), 4);

    StudySession b(202, "李同学", "Quiet", Time(9, 0));
    bool ok2 = b.finish(Time(10, 31));
    b.show();
    checkBool("安静座 finish 返回值", ok2, true);
    checkInt("安静座时长", b.durationMinutes(), 91);
    checkInt("安静座费用（4 段 x 3 元）", b.feeYuan(), 12);
}

// 测试4　标准座 30 分钟 = 2 元；31 分钟 = 4 元（不足一段按一段）
void test4() {
    cout << "\n[测试4] 30 分钟与 31 分钟的段数取整\n";

    StudySession a(101, "张同学", "Standard", Time(8, 10));
    a.finish(Time(8, 40));
    a.show();
    checkInt("30 分钟费用（1 段）", a.feeYuan(), 2);

    StudySession b(101, "张同学", "Standard", Time(8, 10));
    b.finish(Time(8, 41));
    b.show();
    checkInt("31 分钟费用（2 段，向上取整）", b.feeYuan(), 4);
}

// 测试5　结束时间等于或早于开始时间 → false；再给合法时间 → true
void test5() {
    cout << "\n[测试5] 非法结束时间不结算\n";
    StudySession s(101, "张同学", "Standard", Time(8, 10));

    checkBool("结束时间 = 开始时间(08:10)", s.finish(Time(8, 10)), false);
    checkBool("结束时间早于开始(08:00)",   s.finish(Time(8, 0)),  false);
    checkBool("两次失败后仍为使用中",       s.isFinished(),        false);
    checkInt("两次失败后时长仍为 0",        s.durationMinutes(),   0);
    checkInt("两次失败后费用仍为 0",        s.feeYuan(),           0);

    checkBool("合法结束时间(09:05)",        s.finish(Time(9, 5)),  true);
    checkInt("合法结算后费用",              s.feeYuan(),           4);
    s.show();
}

// 测试6　再次结束已完成的记录 → false，原费用与结束时间不变
void test6() {
    cout << "\n[测试6] 重复结算被拒绝\n";
    StudySession s(101, "张同学", "Standard", Time(8, 10));
    s.finish(Time(9, 5));                       // 第一次：4 元，结束 09:05

    bool again = s.finish(Time(10, 0));         // 第二次：应被拒绝
    checkBool("再次 finish 返回值", again, false);
    checkInt("费用保持不变", s.feeYuan(), 4);
    checkInt("结束时间保持不变（仍是 09:05）",
             s.getEndTime().toMinutes(), 9 * 60 + 5);
    s.show();
}

// 测试11　姓名中的空格保留
void test11() {
    cout << "\n[测试11] 姓名中的空格\n";
    StudySession s(303, "Chen Ming", "Standard", Time(10, 0));
    checkStr("构造后 getName()", s.getName(), "Chen Ming");

    s.setName("Chen  Ming");                    // 两个空格也要保留
    checkStr("setName 后 getName()", s.getName(), "Chen  Ming");
    s.show();
}

// 测试7　查找数组首、末、缺失编号
void test7(StudySession* records, int n) {
    cout << "\n[测试7] 按编号查找（首 / 末 / 缺失）\n";

    StudySession* p1 = findById(records, n, 101);
    checkBool("101 找到", p1 != nullptr, true);
    if (p1) {
        cout << "    101 命中的是：";
        p1->show();
        checkBool("101 返回的地址就是 records[0]", p1 == &records[0], true);
        checkInt("101 的编号", p1->getId(), 101);
    }

    StudySession* p3 = findById(records, n, 303);
    checkBool("303 找到", p3 != nullptr, true);
    if (p3) {
        cout << "    303 命中的是：";
        p3->show();
        checkBool("303 返回的地址就是 records[2]", p3 == &records[2], true);
    }

    StudySession* pNone = findById(records, n, 999);
    checkBool("999 返回 nullptr", pNone == nullptr, true);
}

// 测试8　通过指针结算 101，其余记录不变
void test8() {
    cout << "\n[测试8] 通过指针结算 records[0]\n";
    StudySession records[3] = {
        StudySession(101, "张同学", "Standard", Time(8, 10)),
        StudySession(202, "李同学", "Quiet",    Time(9, 0)),
        StudySession(303, "Chen Ming", "Standard", Time(10, 0))
    };
    int n = 3;

    int feeBefore1 = records[1].feeYuan();
    int feeBefore2 = records[2].feeYuan();

    StudySession* p = findById(records, n, 101);
    if (p != nullptr) {
        bool ok = p->finish(Time(9, 5));        // 通过指针结算
        checkBool("p->finish 返回值", ok, true);
    } else {
        checkBool("101 应该被找到", false, true);
    }

    checkBool("records[0] 已结束", records[0].isFinished(), true);
    checkInt("records[0] 费用",  records[0].feeYuan(), 4);
    checkBool("records[1] 仍在使用中", records[1].isFinished(), false);
    checkBool("records[2] 仍在使用中", records[2].isFinished(), false);
    checkInt("records[1] 费用未变", records[1].feeYuan(), feeBefore1);
    checkInt("records[2] 费用未变", records[2].feeYuan(), feeBefore2);
}

// 测试10　对象复制 backup
void test10() {
    cout << "\n[测试10] 复制未结束的 101 号为 backup\n";
    StudySession records[3] = {
        StudySession(101, "张同学", "Standard", Time(8, 10)),
        StudySession(202, "李同学", "Quiet",    Time(9, 0)),
        StudySession(303, "Chen Ming", "Standard", Time(10, 0))
    };
    int n = 3;

    StudySession backup = records[0];           // 值复制：独立的新对象
    checkBool("backup 是另一个对象（地址不同）", &backup != &records[0], true);

    backup.finish(Time(8, 40));                 // backup 结束：30 分钟
    records[0].finish(Time(9, 5));              // 原记录结束：55 分钟

    cout << "    原记录：";
    records[0].show();
    cout << "    backup：";
    backup.show();

    checkInt("原记录时长", records[0].durationMinutes(), 55);
    checkInt("原记录费用", records[0].feeYuan(), 4);
    checkInt("backup 时长", backup.durationMinutes(), 30);
    checkInt("backup 费用", backup.feeYuan(), 2);
    checkInt("数组汇总只算 3 条（backup 不算）", totalFee(records, n), 4 + 0 + 0);
}

// 测试9　汇总统计；n 为 0
void test9(StudySession* records, int n) {
    cout << "\n[测试9] 批量统计\n";
    int c = countFinished(records, n);
    int f = totalFee(records, n);
    cout << "    已结束 " << c << " 条，总费用 " << f << " 元\n";
    checkInt("已结束条数", c, 2);
    checkInt("总费用", f, 16);

    checkInt("n = 0 时已结束条数", countFinished(records, 0), 0);
    checkInt("n = 0 时总费用",     totalFee(records, 0),     0);
}

// ----------------------------------------------------------------------------
//  6. main
// ----------------------------------------------------------------------------
void setupConsole() {
#ifdef _WIN32
    system("chcp 65001 > nul");   // 让控制台按 UTF-8 输出，避免中文乱码
#endif
}

int main() {
    setupConsole();

    cout << "================================================================\n";
    cout << "  自习室计费单 —— 第六章扩展任务\n";
    cout << "  学号：202614870302    姓名：梁婧瑶\n";
    cout << "================================================================\n";

    // ---------- 一、类的基础测试 ----------
    cout << "\n========== 一、Time 与 StudySession ==========\n";
    test1();
    test2();
    test3();
    test4();
    test5();
    test6();
    test11();

    // ---------- 二、规定演示数据 ----------
    cout << "\n========== 二、规定演示数据（对象数组） ==========\n";
    StudySession records[3] = {
        StudySession(101, "张同学",    "Standard", Time(8, 10)),
        StudySession(202, "李同学",    "Quiet",    Time(9, 0)),
        StudySession(303, "Chen Ming", "Standard", Time(10, 0))
    };
    int n = 3;

    // 101 与 202 结算，303 保持使用中
    records[0].finish(Time(9, 5));      // 55 分钟 → 4 元
    records[1].finish(Time(10, 31));    // 91 分钟 → 12 元

    showAll(records, n);

    // ---------- 三、批量统计 ----------
    cout << "\n========== 三、批量统计 ==========\n";
    test9(records, n);

    // ---------- 四、指针查找 ----------
    cout << "\n========== 四、指针查找 ==========\n";
    test7(records, n);

    // ---------- 五、通过指针结算 ----------
    cout << "\n========== 五、通过指针结算 ==========\n";
    test8();

    // ---------- 六、对象复制 ----------
    cout << "\n========== 六、对象复制与独立副本 ==========\n";
    test10();

    // ---------- 汇总 ----------
    cout << "\n================================================================\n";
    if (g_fail == 0) {
        cout << "  全部 " << g_total << " 项检查通过。\n";
    } else {
        cout << "  共 " << g_total << " 项检查，" << g_fail << " 项不通过。\n";
    }
    cout << "================================================================\n";

    return (g_fail == 0) ? 0 : 1;
}
