#ifndef TYPE_H
#define TYPE_H

#include <stddef.h>

typedef struct Fieldinfo {
    size_t size;
    void (*print)(const void*);
    int (*compare)(const void*, const void*);
    void (*copy)(void*, const void*);
    int (*compare_ignore_case)(const void*, const void*);
} Fieldinfo;

Fieldinfo* GetCharFieldInfo();
Fieldinfo* GetWCharFieldInfo();

#endif