#include "pch.h"
#include "CppUnitTest.h"
#include "../pr3.3 F/Account.h"
#include <string>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace AccountUnitTests
{
    TEST_CLASS(AccountTests)
    {
    public:

        TEST_METHOD(TestDateConstructorAndGetters)
        {
            Date d(2024, 4, 16);

            Assert::AreEqual(2024u, d.getYear());
            Assert::AreEqual(4u, d.getMonth());
            Assert::AreEqual(16u, d.getDay());
        }

        TEST_METHOD(TestAccountConstructorAndGetters)
        {
            Account acc("Шевченко", "UA12345", 5.0, 1000.0, 2024, 1, 10);

            Assert::AreEqual(string("Шевченко"), acc.getOwnerName());
            Assert::AreEqual(string("UA12345"), acc.getAccountNumber());
            Assert::AreEqual(5.0, acc.getInterestRate(), 0.0001);
            Assert::AreEqual(1000.0, acc.getAmountUAH(), 0.0001);
            Assert::AreEqual(2024u, acc.getYear()); 
        }

        TEST_METHOD(TestDepositAndWithdraw)
        {
            Account acc("Шевченко", "UA123", 5.0, 1000.0, 2024, 1, 10);

            acc.deposit(500.0);
            Assert::AreEqual(1500.0, acc.getAmountUAH(), 0.0001);

            acc.withdraw(200.0);
            Assert::AreEqual(1300.0, acc.getAmountUAH(), 0.0001);

            acc.withdraw(5000.0);
            Assert::AreEqual(1300.0, acc.getAmountUAH(), 0.0001);
        }

        TEST_METHOD(TestAccrueInterest)
        {
            Account acc("Шевченко", "UA123", 10.0, 1000.0, 2024, 1, 10);
            acc.accrueInterest();

            Assert::AreEqual(1100.0, acc.getAmountUAH(), 0.0001);
        }

        TEST_METHOD(TestPrefixIncrement)
        {
            Account a("Шевченко", "UA123", 5.0, 1000.0, 2024, 1, 10);
            Account result = ++a;

            Assert::AreEqual(1001.0, a.getAmountUAH(), 0.0001);
            Assert::AreEqual(1001.0, result.getAmountUAH(), 0.0001);
        }

        TEST_METHOD(TestPostfixIncrement)
        {
            Account a("Шевченко", "UA123", 5.0, 1000.0, 2024, 1, 10);
            Account result = a++;

            Assert::AreEqual(1001.0, a.getAmountUAH(), 0.0001); 
            Assert::AreEqual(1000.0, result.getAmountUAH(), 0.0001); 
        }

        TEST_METHOD(TestValidationLogic)
        {
            Date d;
            d.Init(2024, 15, 40); 

            Assert::AreEqual(1u, d.getMonth());
            Assert::AreEqual(1u, d.getDay());
        }

        TEST_METHOD(TestDateDifference)
        {
            Date d1(2024, 1, 10);
            Date d2(2024, 1, 5);

            int diff = d1 - d2;
            Assert::AreEqual(5, diff);
        }
    };
}