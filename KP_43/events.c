#define _CRT_SECURE_NO_WARNINGS
#include "events.h"
#include <stdio.h>
#include <string.h>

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

int isDuplicate(const Event* a, const Event* b)
{
    if (a == NULL || b == NULL) return 0;
    if (strcmp(a->node, b->node) != 0) return 0;
    if (a->hits != b->hits) return 0;
    long long diff = (long long)a->misses - b->misses;
    if (diff < 0) diff = -diff;
    return diff <= 1;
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

int shouldArchive(int count, int capacity, int minutes)
{
    int c1 = (minutes >= 30);
    int c2 = (count >= 50);
    int c3 = (capacity > 0 && (double)count / capacity >= 0.70);
    return (c1 + c2 + c3) >= 2;
}