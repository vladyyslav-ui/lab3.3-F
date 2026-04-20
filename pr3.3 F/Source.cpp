#include <iostream>
#include "Account.h"

#pragma pack(push, 1)
class AccountPacked : public Date {
    string ownerName;
    string accountNumber;
    double interestRate;
    double amountUAH;
};
#pragma pack(pop)

using namespace std;

int main() {
    system("chcp 65001 > nul"); 

    cout << "=== Демонстрація створення об'єктів ===" << endl;
    Account acc1("Шевченко", "UA12345", 5.0, 1992.28, 2024, 1, 10);
    cout << acc1 << endl;

    cout << "\nКількість об'єктів у пам'яті (Object::Count): " << Object::Count() << endl;

    cout << "\n=== Тестування методів Account ===" << endl;
    acc1.deposit(500.50);
    cout << "Після поповнення: " << acc1.getAmountUAH() << " грн" << endl;

    acc1.withdraw(200.0);
    cout << "Після зняття: " << acc1.getAmountUAH() << " грн" << endl;

    acc1.accrueInterest();
    cout << "Після нарахування відсотків: " << acc1.getAmountUAH() << " грн" << endl;

    cout << "Сума в USD (курс 39.5): " << acc1.toUSD(39.5) << "$" << endl;
    cout << "Сума прописом: " << acc1.getAmountInWords() << endl;

    cout << "\n=== Тестування методів базового Date та інкрементів ===" << endl;
    Date today(2024, 4, 16);
    acc1.updateInterestByDaysPassed(today);
    cout << "Відсоток після оновлення за кількістю днів: " << acc1.getInterestRate() << "%" << endl;

    acc1++; 
    ++acc1; 
    cout << "Після двох інкрементів суми: " << acc1.getAmountUAH() << " грн" << endl;

    Date d1 = today;
    d1++; 
    cout << "Дата після інкременту: " << d1 << endl;

    cout << "\n=== Масив об'єктів ===" << endl;
    {
        Account arr[2];
        arr[0].Init("Франко", "UA00001", 3.5, 1000, 2023, 5, 20);
        arr[1] = acc1;  
        cout << "Масив[0]: " << arr[0] << endl;
        cout << "Масив[1]: " << arr[1] << endl;
        cout << "Кількість об'єктів у блоці: " << Object::Count() << endl;
    }
    cout << "Кількість об'єктів після виходу з блоку (знищення масиву): " << Object::Count() << endl;

    cout << "\n=== Демонстрація #pragma pack(1) ===" << endl;
    cout << "Розмір Account (без pack): " << sizeof(Account) << " байт" << endl;
    cout << "Розмір AccountPacked (з pack(1)): " << sizeof(AccountPacked) << " байт" << endl;

    return 0;
}