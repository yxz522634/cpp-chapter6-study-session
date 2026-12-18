// ============================================================
// study_session.h  —— 第六章：Time 与 StudySession 类定义
// 姓名：杨秀芝    学号：202614870222
// 仓库：https://github.com/yxz522634/cpp-chapter6-study-session
// ============================================================
#ifndef STUDY_SESSION_H
#define STUDY_SESSION_H

#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>

// ------------------------------------------------------------
// Time：合法的 24 小时制时间（沿用第四章）
// ------------------------------------------------------------
class Time {
private:
    int hour;      // 0 ~ 23
    int minute;    // 0 ~ 59

public:
    Time() : hour(0), minute(0) {}

    Time(int h, int m) {
        hour = (h >= 0 && h <= 23) ? h : 0;
        minute = (m >= 0 && m <= 59) ? m : 0;
    }

    int getHour() const { return hour; }
    int getMinute() const { return minute; }

    // 换算成当天第几分钟，方便比较先后与求时长
    int toMinutes() const { return hour * 60 + minute; }

    void show() const {
        std::cout << std::setw(2) << std::setfill('0') << hour << ':'
                  << std::setw(2) << std::setfill('0') << minute
                  << std::setfill(' ');
    }
};

// ------------------------------------------------------------
// 座位类型：标准座 2 元 / 30 分钟，安静座 3 元 / 30 分钟
// ------------------------------------------------------------
enum SeatType { STANDARD = 0, QUIET = 1 };

// ------------------------------------------------------------
// StudySession：一条自习室使用记录
// ------------------------------------------------------------
class StudySession {
private:
    int id;             // 编号
    std::string name;   // 姓名（用 string 保存，姓名里的空格原样保留）
    SeatType seat;      // 座位类型
    Time start;         // 开始时间
    Time end;           // 结束时间（未结束时无意义）
    bool finished;      // 是否已结算
    int unitPrice;      // 每 30 分钟单价（元）

public:
    // 默认构造：编号 0、无姓名、标准座、00:00 开始、使用中
    StudySession()
        : id(0), name(""), seat(STANDARD), start(), end(),
          finished(false), unitPrice(2) {}

    // 主要构造：构造时设置编号、座位类型、开始时间和姓名
    StudySession(int id_, const std::string& name_, SeatType seat_, const Time& start_)
        : id(id_), name(name_), seat(seat_), start(start_), end(),
          finished(false), unitPrice(seat_ == QUIET ? 3 : 2) {}

    // ---- 新增的编号 / 姓名接口 ----
    int getId() const { return id; }
    std::string getName() const { return name; }
    void setName(const std::string& n) { name = n; }

    SeatType getSeat() const { return seat; }
    std::string seatName() const { return seat == QUIET ? "安静座" : "标准座"; }

    // ---- 计费规则（沿用第四章）----
    // 段数 = 分钟数按 30 分钟向上取整；不足 30 分钟也按一段算
    int segments() const {
        int m = durationMinutes();
        if (m <= 0) return 0;
        return (m + 29) / 30;
    }

    // 时长：未结束为 0
    int durationMinutes() const {
        if (!finished) return 0;
        return end.toMinutes() - start.toMinutes();
    }

    // 费用：段数 × 单价；未结束为 0
    int feeYuan() const {
        if (!finished) return 0;
        return segments() * unitPrice;
    }

    bool isFinished() const { return finished; }

    // 首次结算：结束时间晚于开始时间才成功
    bool finish(const Time& t) {
        if (finished) return false;                       // 重复结算
        if (t.toMinutes() <= start.toMinutes()) return false;  // 不晚于开始时间
        end = t;
        finished = true;
        return true;
    }

    // 起止时间文本：已结束显示 "08:10-09:05"，未结束显示 "10:00-使用中"
    std::string periodText() const {
        std::ostringstream os;
        os << std::setw(2) << std::setfill('0') << start.getHour() << ':'
           << std::setw(2) << std::setfill('0') << start.getMinute() << '-';
        if (finished) {
            os << std::setw(2) << std::setfill('0') << end.getHour() << ':'
               << std::setw(2) << std::setfill('0') << end.getMinute();
        } else {
            os << "使用中";
        }
        return os.str();
    }

    // 显示一条记录
    void show() const {
        std::cout << "编号 " << id
                  << " | 姓名 " << name
                  << " | " << seatName()
                  << " | " << periodText()
                  << " | " << durationMinutes() << " 分钟"
                  << " | " << feeYuan() << " 元"
                  << " | " << (finished ? "已结束" : "使用中")
                  << std::endl;
    }
};

#endif  // STUDY_SESSION_H
