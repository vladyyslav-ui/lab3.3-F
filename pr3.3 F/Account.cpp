#include "Account.h"
#include <cmath>
#include <iomanip> 


void Account::Init(const string& name, const string& accNum, double rate, double amount, unsigned int y, unsigned int m, unsigned int d) {
    Date::Init(y, m, d);
    setOwnerName(name);
    setAccountNumber(accNum);
    setInterestRate(rate);
    setAmountUAH(amount);
}

void Account::Read() {
    cout << "Введіть дані рахунку:\n";
    cout << "Прізвище: "; cin >> ownerName;
    cout << "Номер: "; cin >> accountNumber;
    cout << "Відсоток: "; cin >> interestRate;
    cout << "Сума (грн): "; cin >> amountUAH;
    cout << "Дата відкриття:\n";
    Date::Read();
}

void Account::Display() const { cout << toString() << endl; }

string Account::toString() const {
    stringstream ss;
    ss << "Рахунок: " << accountNumber << " | Власник: " << ownerName
        << " | Баланс: " << fixed << setprecision(2) << amountUAH << " грн | Відсоток: " << interestRate << "%"
        << " | Відкрито: " << Date::toString();
    return ss.str();
}

Account::Account() : Date(), ownerName(""), accountNumber(""), interestRate(0.0), amountUAH(0.0) {}

Account::Account(const string& name, const string& accNum, double rate, double amount, unsigned int y, unsigned int m, unsigned int d)
    : Date(y, m, d) {
    setOwnerName(name);
    setAccountNumber(accNum);
    setInterestRate(rate);
    setAmountUAH(amount);
}

Account::Account(const Account& a) : Date(a), ownerName(a.ownerName), accountNumber(a.accountNumber), interestRate(a.interestRate), amountUAH(a.amountUAH) {}

Account& Account::operator=(const Account& a) {
    if (this != &a) {
        Date::operator=(a);
        ownerName = a.ownerName;
        accountNumber = a.accountNumber;
        interestRate = a.interestRate;
        amountUAH = a.amountUAH;
    }
    return *this;
}

Account::operator string() const { return toString(); }

Account& Account::operator++() { amountUAH += 1.0; return *this; }
Account Account::operator++(int) { Account t(*this); amountUAH += 1.0; return t; }
Account& Account::operator--() { if (amountUAH >= 1.0) amountUAH -= 1.0; return *this; }
Account Account::operator--(int) { Account t(*this); if (amountUAH >= 1.0) amountUAH -= 1.0; return t; }

ostream& operator<<(ostream& out, const Account& a) { out << string(a); return out; }
istream& operator>>(istream& in, Account& a) { a.Read(); return in; }

void Account::changeOwner(const string& newOwner) { ownerName = newOwner; }
void Account::withdraw(double sum) { if (sum > 0 && amountUAH >= sum) amountUAH -= sum; }
void Account::deposit(double sum) { if (sum > 0) amountUAH += sum; }
void Account::accrueInterest() { amountUAH += amountUAH * (interestRate / 100.0); }
double Account::toUSD(double exchangeRate) const { return amountUAH / exchangeRate; }
double Account::toEUR(double exchangeRate) const { return amountUAH / exchangeRate; }

void Account::updateInterestByDaysPassed(const Date& currentDate) {
    int daysPassed = currentDate - *this;
    if (daysPassed > 0) {
        interestRate += (daysPassed * 0.01);
    }
}

string Account::numberToWordsWords(long long n) const {
    if (n == 0) return "нуль";
    string ones[] = { "", "одна", "дві", "три", "чотири", "п'ять", "шість", "сім", "вісім", "дев'ять" };
    string teens[] = { "десять", "одинадцять", "дванадцять", "тринадцять", "чотирнадцять", "п'ятнадцять", "шістнадцять", "сімнадцять", "вісімнадцять", "дев'ятнадцять" };
    string tens[] = { "", "десять", "двадцять", "тридцять", "сорок", "п'ятдесят", "шістдесят", "сімдесят", "вісімдесят", "дев'яносто" };
    string hundreds[] = { "", "сто", "двісті", "триста", "чотириста", "п'ятсот", "шістсот", "сімсот", "вісімсот", "дев'ятсот" };

    string result = "";
    if (n >= 1000) {
        int th = n / 1000;
        result += hundreds[th / 100] + " ";
        int th_rem = th % 100;
        if (th_rem >= 10 && th_rem <= 19) { result += teens[th_rem - 10] + " тисяч "; }
        else {
            result += tens[th_rem / 10] + " ";
            result += ones[th_rem % 10] + " ";
            if (th_rem % 10 == 1) result += "тисяча ";
            else if (th_rem % 10 >= 2 && th_rem % 10 <= 4) result += "тисячі ";
            else if (th_rem > 0) result += "тисяч ";
        }
        n %= 1000;
    }
    result += hundreds[n / 100] + " ";
    int rem = n % 100;
    if (rem >= 10 && rem <= 19) { result += teens[rem - 10] + " "; }
    else {
        result += tens[rem / 10] + " ";
        if (rem % 10 == 1) result += "одна ";
        else if (rem % 10 == 2) result += "дві ";
        else if (rem % 10 > 0) {
            string m_ones[] = { "", "один", "два", "три", "чотири", "п'ять", "шість", "сім", "вісім", "дев'ять" };
            result += m_ones[rem % 10] + " ";
        }
    }
    // Видалення зайвих пробілів
    string cleanRes = "";
    bool lastSpace = true;
    for (char c : result) {
        if (c == ' ' && lastSpace) continue;
        if (c == ' ') lastSpace = true; else lastSpace = false;
        cleanRes += c;
    }
    if (!cleanRes.empty() && cleanRes.back() == ' ') cleanRes.pop_back();
    return cleanRes;
}

string Account::getAmountInWords() const {
    long long uah = floor(amountUAH);
    int kop = round((amountUAH - uah) * 100);
    stringstream ss;
    ss << numberToWordsWords(uah) << " грн. " << setfill('0') << setw(2) << kop << " коп.";
    return ss.str();
}