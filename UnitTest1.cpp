#include "pch.h"
#include <iostream>
#include <fstream>
#include <stdexcept>
#include "CppUnitTest.h"
#include "../UnitTest1/pch.h"

using namespace std;
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

template <typename T>
void checkValidInput(T& value) {
    if (!(cin >> value)) {
        cin.clear();
        cin.ignore(10000, '\n');
        throw invalid_argument("Invalid input");
    }
}

void checkValidParams(int n) {
    if (n <= 4) {
        throw invalid_argument("n must be greater than 4");
    }
}

double Calculate(double x, int n) {
    double y = 0;
    if (x <= 0) {
        for (int i = 0; i <= n; i++) {
            y += (x - i) * (x - i);
        }
    }
    else {
        double prod = 1;
        for (int i = 1; i <= n; i++) {
            for (int j = 0; j <= n - 1; j++) {
                prod *= (x - i - 2 * j);
            }
        }
        y = prod;
    }
    return y;
}

int main() {
    double a, b, h;
    int n;

    try {
        cout << "Enter a: ";
        checkValidInput(a);
        cout << "Enter b: ";
        checkValidInput(b);
        cout << "Enter h: ";
        checkValidInput(h);
        cout << "Enter n: ";
        checkValidInput(n);

        if (a > b || h <= 0) {
            throw invalid_argument("Wrong input: a must be <= b and h > 0");
        }

        checkValidParams(n);

        char answer;
        cout << "Save results in results.txt? (Y/N - default N): ";
        cin >> answer;
        bool save_to_file = (answer == 'Y' || answer == 'y');
        ofstream fout;

        if (save_to_file) {
            fout.open("results.txt", ios::app | ios::trunc);
            if (!fout.is_open()) {
                throw runtime_error("Error opening file results.txt");
            }
        }

        for (double x = a; x <= b; x += h) {
            double y = Calculate(x, n);
            cout << "x = " << x << ", y = " << y << endl;
            if (save_to_file) {
                fout << "n: " << n << ", x: " << x << ", y: " << y << endl;
            }
        }

        if (save_to_file) {
            fout.close();
            cout << "Results saved in results.txt" << endl;
        }
    }
    catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}

namespace UnitTests
{
    TEST_CLASS(calculate_Tests)
    {
    public:

        TEST_METHOD(calculate_negativeX_sumReturned)
        {
            int n = 2;
            double x = -3;
            double expected = 50;

            double actual = Calculate(x, n);
            Assert::AreEqual(expected, actual, 1e-9);
        }

        TEST_METHOD(calculate_positiveX_zeroDueToZeroMultiplier)
        {
            int n = 3;
            double x = 2;
            double expected = 0;

            double actual = Calculate(x, n);
            Assert::AreEqual(expected, actual, 1e-9);
        }

        TEST_METHOD(calculate_negativeX_bigN_sumReturned)
        {
            int n = 5;
            double x = -1;
            double expected = 91;

            double actual = Calculate(x, n);
            Assert::AreEqual(expected, actual, 1e-9);
        }

        TEST_METHOD(calculate_positiveX_productReturned)
        {
            int n = 2;
            double x = 5;
            double expected = 24;

            double actual = Calculate(x, n);
            Assert::AreEqual(expected, actual, 1e-9);
        }

        TEST_METHOD(checkValidParams_throwsOnSmallN)
        {
            auto func = []() { checkValidParams(4); };
            Assert::ExpectException<std::invalid_argument>(func);
        }

        TEST_METHOD(checkValidInput_throwsOnInvalidInput)
        {
            std::istringstream input("abc");
            cin.rdbuf(input.rdbuf());

            double x;
            auto func = [&]() { checkValidInput(x); };

            Assert::ExpectException<std::invalid_argument>(func);
        }
    };
}
