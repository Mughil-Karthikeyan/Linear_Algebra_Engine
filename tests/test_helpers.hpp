#pragma once

#include "Matrix.hpp"
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>
#include <sstream>

using namespace std;

// Each test file is compiled as a separate program.
int passed = 0;
int failed = 0;

void reportTest(bool condition, const string& name)
{
    if (condition)
    {
        passed++;
        cout << "PASS: " << name << "\n";
    }
    else
    {
        failed++;
        cerr << "FAIL: " << name << "\n";
    }
}

bool equalValue(double actual, double expected, double tolerance = 1e-10)
{
    return isfinite(actual) && abs(actual - expected) <= tolerance;
}

// Compare entries independently of the engine's isEqual function.
bool equalMatrix(const Matrix& actual, const Matrix& expected)
{
    if (actual.size() != expected.size()) return false;
    for (size_t i = 0; i < expected.size(); i++)
    {
        if (actual[i].size() != expected[i].size()) return false;
        for (size_t j = 0; j < expected[i].size(); j++)
            if (!equalValue(actual[i][j], expected[i][j])) return false;
    }
    return true;
}

void reportException(const string& name, const string& message)
{
    failed++;
    cerr << "FAIL: " << name << ": " << message << "\n";
}

int testSummary()
{
    cout << passed << " passed, " << failed << " failed\n";
    if (failed == 0) return 0;
    return 1;
}
