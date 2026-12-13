#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <windows.h>

typedef struct {
    char filmname[20];
    char genre[20];
    int day;
    int month;
    int year;
    int hour;
    int minute;
    int budg;
} kinoseans;

int writefile(char *fname, kinoseans *kino, int size) {
    FILE *out;
    if ((out = fopen(fname, "wt")) == NULL) {
        printf("Ошибка открытия файла для записи\n");
        return 0;
    }

    for (int i = 0; i < size; i++) {
        fprintf(out, " Имя:%20s ; Жанр:%20s ; Дата:%2d:%2d:%4d; Время:%2d:%2d; Бюджет:%d\n",
                kino[i].filmname, kino[i].genre, kino[i].day, kino[i].month,
                kino[i].year, kino[i].hour, kino[i].minute, kino[i].budg);
    }

    fclose(out);
    return 1;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");

    int n;
    char fname[50] = "kinoseans.txt";

    printf("Введите количество записей: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Некорректное количество записей.\n");
        return 1;
    }

    kinoseans *kino = (kinoseans *)malloc(n * sizeof(kinoseans));
    if (kino == NULL) {
        printf("Ошибка выделения памяти.\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        printf("\n--- Запись №%d ---\n", i + 1);
        printf("Название фильма (без пробелов, например Домик_в_лесу): ");
        scanf("%19s", kino[i].filmname);

        printf("Жанр (без пробелов): ");
        scanf("%19s", kino[i].genre);

        printf("Дата (день месяц год через пробел): ");
        scanf("%d %d %d", &kino[i].day, &kino[i].month, &kino[i].year);

        printf("Время сеанса (часы минуты через пробел): ");
        scanf("%d %d", &kino[i].hour, &kino[i].minute);

        printf("Бюджет: ");
        scanf("%d", &kino[i].budg);
    }

    if (writefile(fname, kino, n)) {
        printf("\nДанные успешно записаны в файл %s\n", fname);
    }

    free(kino);
    return 0;
}
