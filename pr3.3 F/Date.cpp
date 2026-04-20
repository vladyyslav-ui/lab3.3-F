#include "Date.h"
#include <cmath>
#include <iomanip>

bool Date::isLeap(unsigned int y) const {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

unsigned int Date::daysInMonth(unsigned int y, unsigned int m) const {
    unsigned int days[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (m == 2 && isLeap(y)) return 29;
    return days[m];
}

void Date::setMonth(unsigned int m) {
    if (m >= 1 && m <= 12) month = m;
    else month = 1; 
}

void Date::setDay(unsigned int d) {
    if (d >= 1 && d <= daysInMonth(year, month)) day = d;
    else day = 1; 
}

void Date::Init(unsigned int y, unsigned int m, unsigned int d) {
    setYear(y);
    setMonth(m);
    setDay(d);
}

void Date::Read() {
    unsigned int y, m, d;
    cout << "Рік: "; cin >> y;
    cout << "Місяць: "; cin >> m;
    cout << "День: "; cin >> d;
    Init(y, m, d);
}

void Date::Display() const { cout << toString() << endl; }

string Date::toString() const {
    stringstream ss;
    ss << year << "." << setfill('0') << setw(2) << month << "." << setw(2) << day;
    return ss.str();
}

Date::Date() : year(2000), month(1), day(1) {}

Date::Date(unsigned int y, unsigned int m, unsigned int d) { Init(y, m, d); }

Date::Date(const string& dateStr) {
    char dot1, dot2;
    stringstream ss(dateStr);
    unsigned int y, m, d;
    ss >> y >> dot1 >> m >> dot2 >> d;
    if (dot1 == '.' && dot2 == '.') Init(y, m, d);
    else Init(2000, 1, 1);
}

Date::Date(const Date& d) : year(d.year), month(d.month), day(d.day) {}

Date& Date::operator=(const Date& d) {
    if (this != &d) { year = d.year; month = d.month; day = d.day; }
    return *this;
}

Date::operator string() const { return toString(); }

Date& Date::operator++() { *this += 1; return *this; }
Date Date::operator++(int) { Date t(*this); *this += 1; return t; }
Date& Date::operator--() { *this -= 1; return *this; }
Date Date::operator--(int) { Date t(*this); *this -= 1; return t; }

Date& Date::operator+=(int days) {
    while (days > 0) {
        unsigned int dim = daysInMonth(year, month);
        if (day + days <= dim) { day += days; days = 0; }
        else {
            days -= (dim - day + 1);
            day = 1;
            if (++month > 12) { month = 1; year++; }
        }
    }
    return *this;
}

Date& Date::operator-=(int days) {
    while (days > 0) {
        if (day > days) { day -= days; days = 0; }
        else {
            days -= day;
            if (--month < 1) { month = 12; year--; }
            day = daysInMonth(year, month);
        }
    }
    return *this;
}

Date operator+(const Date& d, int days) { Date tmp(d); tmp += days; return tmp; }
Date operator-(const Date& d, int days) { Date tmp(d); tmp -= days; return tmp; }

int dateToDays(const Date& d) {
    int y = d.getYear(), m = d.getMonth();
    if (m < 3) { y--; m += 12; }
    return 365 * y + y / 4 - y / 100 + y / 400 + (153 * m - 457) / 5 + d.getDay() - 306;
}

int operator-(const Date& d1, const Date& d2) {
    return dateToDays(d1) - dateToDays(d2);
}

bool operator==(const Date& d1, const Date& d2) {
    return d1.getYear() == d2.getYear() && d1.getMonth() == d2.getMonth() && d1.getDay() == d2.getDay();
}

bool operator<(const Date& d1, const Date& d2) { return dateToDays(d1) < dateToDays(d2); }
bool operator>(const Date& d1, const Date& d2) { return dateToDays(d1) > dateToDays(d2); }

ostream& operator<<(ostream& out, const Date& d) { out << string(d); return out; }
istream& operator>>(istream& in, Date& d) { d.Read(); return in; }