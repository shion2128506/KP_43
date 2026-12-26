#define _CRT_SECURE_NO_DEPRECATE
#define _USE_MATH_DEFINES
#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>

#include "types.h"
#include "events.h"
#include "storage.h"
#include "ui.h"

int main(void)
{
    setlocale(LC_ALL, "RUS");

    int choice = 0;
    int n = 0;
    Event cache[CAPACITY];
    Stats st = { 0, 0, 0 };
    time_t t0 = time(NULL);

    char continued;

    while (choice != 7)
    {
        system("cls");
        printf("****************** Главное меню *****************\n");
        printf("1. Ввести записи DNS-кэша вручную;\n");
        printf("2. Вывести все записи;\n");
        printf("3. Найти запись с минимальным основным показателем (hits);\n");
        printf("4. Считать данные из файла;\n");
        printf("5. Записать информацию в файл (архив);\n");
        printf("6. Сортировать записи по hits (по убыванию);\n");
        printf("7. Завершение работы программы;\n");
        printf("*************************************************\n");

        printf("Выберите действие: \n");
        if (scanf("%d", &choice) != 1)
        {
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            choice = -1;
        }
        else
        {
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
        }

        switch (choice)
        {
        case 1:
            inputEventsManually(cache, &n, CAPACITY, &st);
            break;

        case 2:
            if (n == 0)
                printf("Нет данных. Сначала введите записи (пункт 1).\n");
            else
            {
                outputEvents(cache, n);
                printf("\n");
                printStats(&st);
            }
            break;

        case 3:
            if (n == 0)
                printf("Нет данных. Сначала введите записи (пункт 1) или считайте из файла (пункт 4).\n");
            else
            {
                int idx = findMinMain(cache, n);
                if (idx >= 0)
                {
                    printf("\nЗапись с минимальным основным показателем (hits):\n");
                    printf("  %02d:%02d %s hits=%d misses=%d\n",
                        cache[idx].h, cache[idx].m, cache[idx].node,
                        cache[idx].hits, cache[idx].misses);
                }
            }
            break;

        case 4:
        {
            int loaded = readEventsFromFile(cache, CAPACITY, &st);
            if (loaded > 0)
            {
                n = loaded;
                printf("Успешно считаны данные о %d записях из файла.\n", loaded);
            }
            else
                printf("Не удалось считать данные из файла.\n");
            break;
        }

        case 5:
            if (n == 0)
            {
                printf("Нет данных. Сначала введите записи (пункт 1) или считайте из файла (пункт 4).\n");
                break;
            }
            sortByMainDesc(cache, n);
            writeEventsToFile(cache, n, &st);
            break;

        case 6:
            if (n == 0)
                printf("Нет данных. Сначала введите записи (пункт 1) или считайте из файла (пункт 4).\n");
            else
            {
                sortByMainDesc(cache, n);
                printf("Отсортировано по hits (по убыванию).\n");
                outputEvents(cache, n);
            }
            break;

        case 7:
            printf("Завершение работы программы. До свидания!\n");
            break;

        default:
            printf("Вы ввели некорректные данные, повторите попытку!\n");
            break;
        }

        if (choice == 7)
            break;

        printf("\n");
        printf("\tПродолжить? (Да-введите любой символ, нет - n)\n");
        scanf("%c", &continued);
        printf("\n");
        if (continued == 'n' || continued == 'N')
        {
            printf("\n");
            puts("   *********************************************************");
            break;
        }
    }

    int minutes = (int)((time(NULL) - t0) / 60);
    if (shouldArchive(n, CAPACITY, minutes))
    {
        sortByMainDesc(cache, n);
        writeEventsToFile(cache, n, &st);
    }
    else
    {
        printf("\nУсловия архивации не выполнены (нужно 2 из 3: 30 мин / 50 записей / 70%%).\n");
    }

    return 0;
}