#define _CRT_SECURE_NO_DEPRECATE
#define _USE_MATH_DEFINES
#include <stdio.h>
#include <locale.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NODE_LEN 64
#define MAX_LINE_LEN 256
#define CAPACITY     100

// СТРУКТУРЫ

typedef struct 
{
    int  h;
    int  m;
    char node[MAX_NODE_LEN];
    int  hits;
    int  misses;
} Event;

typedef struct 
{
    int received;
    int dropped;
    int added;
} Stats;

// ОБЪЯВЛЕНИЯ ФУНКЦИЙ
int  shouldArchive(int count, int capacity, int minutes);
int  parseEvent(const char* line, Event* ev);
void inputEventsManually(Event* arr, int* n, int capacity, Stats* st);
int  isDuplicate(const Event* a, const Event* b);
int  addEvent(Event* arr, int* n, int capacity, const Event* ev, Stats* st);
void printStats(const Stats* st);
void outputEvents(Event* arr, int n);
int  findMinMain(const Event* arr, int n);
void sortByMainDesc(Event* arr, int n);
int  writeEventsToFile(Event* arr, int n, Stats* st);
int  readEventsFromFile(Event* arr, int capacity, Stats* st);

int main() 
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
        {
            inputEventsManually(cache, &n, CAPACITY, &st);
            break;
        }
        case 2:
        {
            if (n == 0) 
            {
                printf("Нет данных. Сначала введите записи (пункт 1).\n");
            }
            else 
            {
                outputEvents(cache, n);
                printf("\n");
                printStats(&st);
            }
            break;
        }
        case 3:
        {
            if (n == 0) 
            {
                printf("Нет данных. Сначала введите записи (пункт 1) или считайте из файла (пункт 4).\n");
            }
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
        }
        case 4:
        {
            int loaded = readEventsFromFile(cache, CAPACITY, &st);
            if (loaded > 0) 
            {
                n = loaded;
                printf("Успешно считаны данные о %d записях из файла.\n", loaded);
            }
            else 
            {
                printf("Не удалось считать данные из файла.\n");
            }
            break;
        }
        case 5:
        {
            if (n == 0) 
            {
                printf("Нет данных. Сначала введите записи (пункт 1) или считайте из файла (пункт 4).\n");
                break;
            }
            sortByMainDesc(cache, n);
            writeEventsToFile(cache, n, &st);
            break;
        }
        case 6:
        {
            if (n == 0) 
            {
                printf("Нет данных. Сначала введите записи (пункт 1) или считайте из файла (пункт 4).\n");
            }
            else 
            {
                sortByMainDesc(cache, n);
                printf("Отсортировано по hits (по убыванию).\n");
                outputEvents(cache, n);
            }
            break;
        }
        case 7:
        {
            printf("Завершение работы программы. До свидания!\n");
            break;
        }
        default:
        {
            printf("Вы ввели некорректные данные, повторите попытку!\n");
            break;
        }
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
// ОПРЕДЕЛЕНИЯ ФУНКЦИЙ
int parseEvent(const char* line, Event* ev) 
{
    if (line == NULL || ev == NULL) return 0;

    char node[MAX_NODE_LEN];
    int  h, m, hits, misses;

    int rc = sscanf(line, "%d:%d %63s %d %d", &h, &m, node, &hits, &misses);
    if (rc != 5) return 0;
    if (h < 0 || h > 23) return 0;
    if (m < 0 || m > 59) return 0;
    if (hits < 0 || misses < 0) return 0;

    ev->h = h;
    ev->m = m;
    strncpy(ev->node, node, MAX_NODE_LEN - 1);
    ev->node[MAX_NODE_LEN - 1] = '\0';
    ev->hits = hits;
    ev->misses = misses;
    return 1;
}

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

int addEvent(Event* arr, int* n, int capacity, const Event* ev, Stats* st) 
{
    if (arr == NULL || n == NULL || ev == NULL || st == NULL) return 0;

    st->received++;
    for (int i = 0; i < *n; i++) 
    {
        if (isDuplicate(&arr[i], ev)) 
        {
            st->dropped++;
            return 0;
        }
    }
    if (*n >= capacity) 
    {
        st->dropped++;
        return 0;
    }

    arr[*n] = *ev;
    (*n)++;
    return 1;
}

void printStats(const Stats* st) 
{
    if (st == NULL) return;
    printf("Получено записей:        %d\n", st->received);
    printf("Отброшено как дубликаты: %d\n", st->dropped);
    printf("Записано в архив:        %d\n", st->added);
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

int isDuplicate(const Event* a, const Event* b) 
{
    if (a == NULL || b == NULL) return 0;
    if (strcmp(a->node, b->node) != 0) return 0;
    if (a->hits != b->hits) return 0;
    long long diff = (long long)a->misses - b->misses;
    if (diff < 0) diff = -diff;
    return diff <= 1;
}

int findMinMain(const Event* arr, int n) 
{
    if (arr == NULL || n <= 0) return -1;
    int idx = 0;
    for (int i = 1; i < n; i++) 
    {
        if (arr[i].hits < arr[idx].hits) idx = i;
    }
    return idx;
}

void sortByMainDesc(Event* arr, int n) 
{
    if (arr == NULL || n <= 1) return;
    for (int i = 1; i < n; i++) 
    {
        Event key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j].hits < key.hits) 
        {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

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
        if (addEvent(arr, &loaded, capacity, &ev, st)) 
        {
           
        }
    }

    fclose(file);
    return loaded;
}

int shouldArchive(int count, int capacity, int minutes) 
{
    int c1 = (minutes >= 30);
    int c2 = (count >= 50);
    int c3 = (capacity > 0 && (double)count / capacity >= 0.70);
    return (c1 + c2 + c3) >= 2;
}