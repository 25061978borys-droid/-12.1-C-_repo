#include <stdio.h>
#include <stdlib.h>
#include "program.h"

// ------------------------------------------------------
// Допоміжна функція: створити тестовий файл з символами
// ------------------------------------------------------
void WriteTestData(const char* fname, const char* data)
{
    FILE* f = fopen(fname, "wb");
    for (int i = 0; data[i] != '\0'; i++)
        fwrite(&data[i], 1, 1, f);
    fclose(f);
}

// ------------------------------------------------------
// Допоміжна: прочитати 2 double з файла
// ------------------------------------------------------
int ReadResult(const char* fname, double* even, double* odd)
{
    FILE* f = fopen(fname, "rb");
    if (!f) return 0;

    fread(even, sizeof(double), 1, f);
    fread(odd, sizeof(double), 1, f);

    fclose(f);
    return 1;
}

// ------------------------------------------------------
// Test 1: Файл містить цифри: 1 2 3 4 5
// ------------------------------------------------------
void TestSimpleDigits()
{
    const char* input = "test1.bin";
    const char* output = "out1.bin";

    WriteTestData(input, "12345");

    ProcessBIN(input, output);

    double even, odd;
    ReadResult(output, &even, &odd);

    double expectedEven = (2 + 4) / 2.0; // 3.0
    double expectedOdd = (1 + 3 + 5) / 3.0; // 3.0

    printf("TestSimpleDigits: ");

    if (even == expectedEven && odd == expectedOdd)
        printf("PASSED\n");
    else
        printf("FAILED (even=%.2f odd=%.2f)\n", even, odd);
}

// ------------------------------------------------------
// Test 2: Файл містить нецифрові символи
// ------------------------------------------------------
void TestNonDigits()
{
    const char* input = "test2.bin";
    const char* output = "out2.bin";

    WriteTestData(input, "abc2x4z");

    ProcessBIN(input, output);

    double even, odd;
    ReadResult(output, &even, &odd);

    printf("TestNonDigits: ");

    if (even == 3.0 && odd == 0.0)
        printf("PASSED\n");
    else
        printf("FAILED (even=%.2f odd=%.2f)\n", even, odd);
}

// ------------------------------------------------------
// Test 3: Файл не містить жодної цифри
// ------------------------------------------------------
void TestNoDigits()
{
    const char* input = "test3.bin";
    const char* output = "out3.bin";

    WriteTestData(input, "abcdef!");

    ProcessBIN(input, output);

    double even, odd;
    ReadResult(output, &even, &odd);

    printf("TestNoDigits: ");

    if (even == 0.0 && odd == 0.0)
        printf("PASSED\n");
    else
        printf("FAILED (even=%.2f odd=%.2f)\n", even, odd);
}

// ------------------------------------------------------
// Запуск усіх тестів
// ------------------------------------------------------
void RunAllTests()
{
    TestSimpleDigits();
    TestNonDigits();
    TestNoDigits();
}
