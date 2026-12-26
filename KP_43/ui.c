#define _CRT_SECURE_NO_WARNINGS
#include "ui.h"
#include "events.h"
#include <stdio.h>

void inputEventsManually(Event* arr, int* n, int capacity, Stats* st)
{
    int count = 0;
    printf("Сколько записей хотите ввести? ");
    if (scanf("%d", &count) != 1 || count <= 0)
    {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        printf("Некорректное количество.\n");
        return;
    }
    getchar();

    for (int i = 0; i < count; i++)
    {
        char line[MAX_LINE_LEN];
        printf("Запись №%d (формат чч:мм node hits misses): ", i + 1);
        if (!fgets(line, sizeof(line), stdin)) break;

        Event ev;
        if (!parseEvent(line, &ev))
        {
            printf("Ошибка формата. Запись пропущена.\n");
            continue;
        }
        if (!addEvent(arr, n, capacity, &ev, st))
        {
            printf("Запись не добавлена (дубликат или нет свободного места).\n");
        }
    }
    printf("Ввод завершён. Всего в кэше: %d\n", *n);
}

void outputEvents(Event* arr, int n)
{
    if (arr == NULL || n <= 0)
    {
        printf("Кэш пуст.\n");
        return;
    }
    printf("\nЗаписи DNS-кэша (%d):\n", n);
    for (int i = 0; i < n; i++)
    {
        printf("  %d) %02d:%02d %s hits=%d misses=%d\n",
            i + 1, arr[i].h, arr[i].m, arr[i].node,
            arr[i].hits, arr[i].misses);
    }
}

void printStats(const Stats* st)
{
    if (st == NULL) return;
    printf("Получено записей:        %d\n", st->received);
    printf("Отброшено как дубликаты: %d\n", st->dropped);
    printf("Записано в архив:        %d\n", st->added);
}