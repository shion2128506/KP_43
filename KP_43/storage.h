#ifndef STORAGE_H
#define STORAGE_H

#include "types.h"

int writeEventsToFile(Event* arr, int n, Stats* st);
int readEventsFromFile(Event* arr, int capacity, Stats* st);

#endif