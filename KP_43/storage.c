#define _CRT_SECURE_NO_WARNINGS
#include "storage.h"
#include "events.h"
#include <stdio.h>

int writeEventsToFile(Event* arr, int n, Stats* st)
{
    FILE* file = fopen("dns_cache.txt", "w");
    if (file == NULL)
    {
        printf("Ошибка открытия файла для записи.\n");
        return 0;
    }

    for (int i = 0; i < n; i++)
    {
        fprintf(file, "%02d:%02d %s %d %d\n",
            arr[i].h, arr[i].m, arr[i].node,
            arr[i].hits, arr[i].misses);
    }
    fclose(file);

    if (st != NULL)
        st->added = n;
    printf("Информация успешно записана в файл 'dns_cache.txt'.\n");
    return 1;
}

int readEventsFromFile(Event* arr, int capacity, Stats* st)
{
    FILE* file = fopen("dns_cache.txt", "r");
    if (file == NULL)
    {
        printf("Ошибка открытия файла для чтения.\n");
        return 0;
    }

    char line[MAX_LINE_LEN];
    int loaded = 0;

    while (fgets(line, sizeof(line), file))
    {
        if (line[0] == '\n' || line[0] == '\0') continue;
        Event ev;
        if (!parseEvent(line, &ev)) continue;
        addEvent(arr, &loaded, capacity, &ev, st);
    }

    fclose(file);
    return loaded;
}