// ============================================================================
//  拓展 A —— 用 vector<StudySession> 代替对象数组
//  学号：202614870302        姓名：梁婧瑶
//
//  要求：
//    ① 容器改成 vector<StudySession>
//    ② 用 push_back 增加第 4 条记录，再显示与统计
//    ③ 新增完成后再查找、取得元素地址
//
//  编译：g++ -std=c++11 extension_vector.cpp -o extension_vector
//  （与 main.cpp 是两套独立程序，分别编译运行）
// ============================================================================

#include <iostream>
#include <string>
#include <iomanip>
#include <vector>

#ifdef _WIN32
#include <cstdlib>
#endif

using namespace std;

// ----------------------------------------------------------------------------
//  Time 类（与 main.cpp 完全一致）
// ----------------------------------------------------------------------------
class Time {
private:
    int hour;
    int minute;
public:
    Time() : hour(0), minute(0) {}
    Time(int h, int m) : hour(0), minute(0) { setTime(h, m); }
    int getHour()   const { return hour; }
    int getMinute() const { return minute; }
    bool setTime(int h, int m) {
        if (h < 0 || h > 23 || m < 0 || m > 59) return false;
        hour = h; minute = m; return true;
    }
    int toMinutes() const { return hour * 60 + minute; }
    void show() const {
        cout << setfill('0') << setw(2) << hour << ':'
             << setw(2) << minute << setfill(' ');
    }
};

// ----------------------------------------------------------------------------
//  StudySession 类（与 main.cpp 完全一致）
// ----------------------------------------------------------------------------
class StudySession {
public:
    static const int SEGMENT_MINUTES = 30;
    static const int PRICE_STANDARD  = 2;
    static const int PRICE_QUIET     = 3;
private:
    int    id;
    string name;
    string seatType;
    Time   startTime;
    Time   endTime;
    bool   finished;
    int    minutes;
    int    fee;
public:
    StudySession()
        : id(0), name(""), seatType("Standard"),
          finished(false), minutes(0), fee(0) {}
    StudySession(int id_, const string& name_, const string& seat_,
                 const Time& start_)
        : id(id_), name(name_), seatType(seat_), startTime(start_),
          finished(false), minutes(0), fee(0) {}

    int    getId()       const { return id; }
    string getName()     const { return name; }
    string getSeatType() const { return seatType; }
    void   setName(const string& n) { name = n; }

    int unitPrice() const {
        return (seatType == "Quiet") ? PRICE_QUIET : PRICE_STANDARD;
    }
    string seatName() const {
        return (seatType == "Quiet") ? "安静座" : "标准座";
    }

    bool finish(const Time& end) {
        if (finished) return false;
        int d = end.toMinutes() - startTime.toMinutes();
        if (d <= 0) return false;
        endTime  = end;
        minutes  = d;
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
             << " | " << minutes << " 分钟 | " << fee << " 元";
    }
};

// ----------------------------------------------------------------------------
//  vector 版本的查找：返回元素的地址
//  注意：push_back 可能让 vector 重新分配内存，使之前的指针失效，
//        所以必须先 push_back 完，再取地址。
// ----------------------------------------------------------------------------
StudySession* findByIdInVector(vector<StudySession>& v, int id) {
    for (size_t i = 0; i < v.size(); ++i) {
        if (v[i].getId() == id) return &v[i];
    }
    return nullptr;
}

void showAll(const vector<StudySession>& v) {
    for (size_t i = 0; i < v.size(); ++i) {
        cout << "v[" << i << "]  ";
        v[i].show();
        cout << "\n";
    }
}

int countFinished(const vector<StudySession>& v) {
    int c = 0;
    for (size_t i = 0; i < v.size(); ++i)
        if (v[i].isFinished()) ++c;
    return c;
}

int totalFee(const vector<StudySession>& v) {
    int sum = 0;
    for (size_t i = 0; i < v.size(); ++i) sum += v[i].feeYuan();
    return sum;
}

int main() {
#ifdef _WIN32
    system("chcp 65001 > nul");
#endif

    cout << "================================================================\n";
    cout << "  拓展 A：vector<StudySession>\n";
    cout << "  学号：202614870302    姓名：梁婧瑶\n";
    cout << "================================================================\n\n";

    // ① 用 vector 代替对象数组，先装入 3 条记录
    vector<StudySession> v;
    v.push_back(StudySession(101, "张同学",    "Standard", Time(8, 10)));
    v.push_back(StudySession(202, "李同学",    "Quiet",    Time(9, 0)));
    v.push_back(StudySession(303, "Chen Ming", "Standard", Time(10, 0)));
    cout << "初始 3 条记录，size() = " << v.size() << "，capacity() = "
         << v.capacity() << "\n\n";

    // ② 用 push_back 增加第 4 条记录
    v.push_back(StudySession(404, "王同学", "Quiet", Time(11, 0)));
    cout << "push_back 之后，size() = " << v.size() << "，capacity() = "
         << v.capacity() << "\n";
    cout << "（若 size() 超过 capacity，vector 会重新分配内存并搬迁元素，此前保存的指针全部失效）\n\n";

    // 结算：101 → 55 分钟 4 元；202 → 91 分钟 12 元；404 → 45 分钟 6 元
    v[0].finish(Time(9, 5));
    v[1].finish(Time(10, 31));
    v[3].finish(Time(11, 45));

    cout << "---- 显示全部记录 ----\n";
    showAll(v);

    cout << "\n---- 统计 ----\n";
    cout << "记录条数：" << v.size() << "，已结束 " << countFinished(v)
         << " 条，总费用 " << totalFee(v) << " 元\n";

    // ③ 新增完成之后，再按编号查找、取得元素地址
    cout << "\n---- 新增完成后再查找（取地址） ----\n";
    StudySession* p = findByIdInVector(v, 404);
    if (p != nullptr) {
        cout << "找到 404：";
        p->show();
        cout << "\n";
        cout << "返回的地址是否等于 &v[3]：" << ((p == &v[3]) ? "是" : "否") << "\n";

        // 通过指针修改原对象：改名 + 让它保持已结算状态
        p->setName("王 小明");            // 姓名里的空格要保留
        cout << "通过指针 setName 之后：";
        p->show();
        cout << "\n";
    } else {
        cout << "未找到 404\n";
    }

    // 用 v.data() 取首元素地址，复用"指针 + 长度"的老接口思路
    cout << "\n---- 第二种取地址方式：v.data() ----\n";
    StudySession* base = v.data();
    cout << "v.data() 是否等于 &v[0]：" << ((base == &v[0]) ? "是" : "否") << "\n";
    for (size_t i = 0; i < v.size(); ++i) {
        if ((base + i)->getId() == 202) {
            cout << "用 base + " << i << " 访问到 202：";
            (base + i)->show();
            cout << "\n";
        }
    }

    cout << "\n---- 最终统计 ----\n";
    cout << "记录条数：" << v.size() << "，已结束 " << countFinished(v)
         << " 条，总费用 " << totalFee(v) << " 元\n";
    cout << "（4 条：4 + 12 + 0 + 6 = 22 元，已结束 3 条）\n";

    return 0;
}
