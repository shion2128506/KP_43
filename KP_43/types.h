#ifndef TYPES_H
#define TYPES_H

#define MAX_NODE_LEN 64
#define MAX_LINE_LEN 256
#define CAPACITY     100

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

#endif