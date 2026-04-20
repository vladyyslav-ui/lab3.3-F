#pragma once
#include "Date.h"

class Account : public Date { 
private:
    string ownerName;
    string accountNumber;
    double interestRate;
    double amountUAH;

    string numberToWordsWords(long long n) const;

public:
    string getOwnerName() const { return ownerName; }
    string getAccountNumber() const { return accountNumber; }
    double getInterestRate() const { return interestRate; }
    double getAmountUAH() const { return amountUAH; }

    void setOwnerName(const string& name) { ownerName = name; }
    void setAccountNumber(const string& acc) { accountNumber = acc; }
    void setInterestRate(double rate) { if (rate >= 0) interestRate = rate; }
    void setAmountUAH(double amount) { if (amount >= 0) amountUAH = amount; }

    void Init(const string& name, const string& accNum, double rate, double amount, unsigned int y, unsigned int m, unsigned int d);
    void Read();
    void Display() const;
    string toString() const;

    Account();
    Account(const string& name, const string& accNum, double rate, double amount, unsigned int y, unsigned int m, unsigned int d);
    Account(const Account& a);

    Account& operator=(const Account& a);
    operator string() const;

    Account& operator++();
    Account operator++(int);
    Account& operator--();
    Account operator--(int);

    friend ostream& operator<<(ostream& out, const Account& a);
    friend istream& operator>>(istream& in, Account& a);

    void changeOwner(const string& newOwner);
    void withdraw(double sum);
    void deposit(double sum);
    void accrueInterest();
    double toUSD(double exchangeRate) const;
    double toEUR(double exchangeRate) const;
    string getAmountInWords() const;
    void updateInterestByDaysPassed(const Date& currentDate);
};

class PrivateAccount : private Date {
private:
    string ownerName;
    double amountUAH;
public:
    
    using Date::getYear;
    using Date::getMonth;
    using Date::getDay;

    PrivateAccount(string name, double amt, int y, int m, int d) : Date(y, m, d), ownerName(name), amountUAH(amt) {}
    void Display() const {
        cout << "Власник: " << ownerName << " Відкрито: " << Date::toString() << endl;
    }
};