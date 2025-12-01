#include <stdio.h>
#include <string.h>

// ------------------------------------
// Створення бінарного файлу символів
// ------------------------------------
void CreateBIN(const char* fname)
{
    FILE* f = fopen(fname, "wb");
    if (!f) {
        printf("Error opening file for writing.\n");
        return;
    }

    char ch;
    char s[256];

    do {
        printf("enter line: ");
        getchar();               // очищення буфера
        fgets(s, sizeof(s), stdin);

        // записуємо всі символи рядка у файл
        for (int i = 0; i < (int)strlen(s); i++)
            fwrite(&s[i], sizeof(char), 1, f);

        printf("continue? (y/n): ");
        scanf(" %c", &ch);

    } while (ch == 'y' || ch == 'Y');

    fclose(f);
}

// ------------------------------------
// Друк вмісту бінарного файлу
// ------------------------------------
void PrintBIN(const char* fname)
{
    FILE* f = fopen(fname, "rb");
    if (!f) {
        printf("Error opening file for reading.\n");
        return;
    }

    char ch;

    while (fread(&ch, sizeof(char), 1, f) == 1)
        putchar(ch);

    printf("\n");
    fclose(f);
}

// ------------------------------------
// Обробка: середнє парних та непарних цифр
// ------------------------------------
void ProcessBIN(const char* fname, const char* gname)
{
    FILE* fin = fopen(fname, "rb");
    FILE* fout = fopen(gname, "wb");

    if (!fin || !fout) {
        printf("Error opening files.\n");
        if (fin) fclose(fin);
        if (fout) fclose(fout);
        return;
    }

    char ch;
    int sumEven = 0, sumOdd = 0;
    int countEven = 0, countOdd = 0;

    // читаємо послідовно, без масивів
    while (fread(&ch, sizeof(char), 1, fin) == 1)
    {
        if (ch >= '0' && ch <= '9')
        {
            int digit = ch - '0';

            if (digit % 2 == 0) {
                sumEven += digit;
                countEven++;
            }
            else {
                sumOdd += digit;
                countOdd++;
            }
        }
    }

    double avgEven = (countEven == 0 ? 0 : (double)sumEven / countEven);
    double avgOdd = (countOdd == 0 ? 0 : (double)sumOdd / countOdd);

    fwrite(&avgEven, sizeof(double), 1, fout);
    fwrite(&avgOdd, sizeof(double), 1, fout);

    fclose(fin);
    fclose(fout);
}

// ------------------------------------
// MAIN
// ------------------------------------
int main()
{
    char fname[100], gname[100];

    printf("Enter source file name: ");
    scanf("%s", fname);

    CreateBIN(fname);
    PrintBIN(fname);

    printf("Enter result file name: ");
    scanf("%s", gname);

    ProcessBIN(fname, gname);
    PrintBIN(gname);

    return 0;
}
