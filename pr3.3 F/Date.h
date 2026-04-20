#pragma once
#include "Object.h"
#include <iostream>
#include <string>
#include <sstream>

using namespace std;

class Date : public Object {
private:
    unsigned int year;
    unsigned int month;
    unsigned int day;

    bool isLeap(unsigned int y) const;
    unsigned int daysInMonth(unsigned int y, unsigned int m) const;

public:
    unsigned int getYear() const { return year; }
    unsigned int getMonth() const { return month; }
    unsigned int getDay() const { return day; }

    void setYear(unsigned int y) { year = y; }
    void setMonth(unsigned int m);
    void setDay(unsigned int d);

    void Init(unsigned int y, unsigned int m, unsigned int d);
    void Read();
    void Display() const;
    string toString() const;

    Date();
    Date(unsigned int y, unsigned int m, unsigned int d);
    Date(const string& dateStr); 
    Date(const Date& d);

    Date& operator=(const Date& d);
    operator string() const;

    Date& operator++();   
    Date operator++(int);  
    Date& operator--();
    Date operator--(int);

    Date& operator+=(int days);
    Date& operator-=(int days);

    friend Date operator+(const Date& d, int days);
    friend Date operator-(const Date& d, int days);
    friend int operator-(const Date& d1, const Date& d2); 
    friend bool operator==(const Date& d1, const Date& d2);
    friend bool operator<(const Date& d1, const Date& d2);
    friend bool operator>(const Date& d1, const Date& d2);

    friend ostream& operator<<(ostream& out, const Date& d);
    friend istream& operator>>(istream& in, Date& d);

    ~Date() {}
};