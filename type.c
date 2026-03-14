#include "type.h"
#include <wctype.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>

static void CharPrint(const void* data) {
    printf("%c", *(char*)data);
}

static int CharCompare(const void* compare, const void* with) {
    return *(char*)compare - *(char*)with;
}

static void CharCopy(void* to, const void* copy) {
    *(char*)to = *(char*)copy;
}

static int CharCompareIgnoreCase(const void* compare, const void* with) {
    return tolower(*(unsigned char*)compare) - tolower(*(unsigned char*)with);
}

static Fieldinfo* CharFieldInfo = NULL;

Fieldinfo* GetCharFieldInfo() {
    if (!CharFieldInfo) {
        CharFieldInfo = (Fieldinfo*)malloc(sizeof(Fieldinfo));
        CharFieldInfo->size = sizeof(char);
        CharFieldInfo->print = CharPrint;
        CharFieldInfo->compare = CharCompare;
        CharFieldInfo->copy = CharCopy;
        CharFieldInfo->compare_ignore_case = CharCompareIgnoreCase;
    }
    return CharFieldInfo;
}


static void WcharPrint(const void* data) {
    wprintf(L"%lc", *(wchar_t*)data);
}

static int WcharCompare(const void* compare, const void* with) {
    return *(wchar_t*)compare - *(wchar_t*)with;
}

static void WcharCopy(void* to, const void* copy) {
    *(wchar_t*)to = *(wchar_t*)copy;
}

static int WcharCompareIgnoreCase(const void* compare, const void* with) {
    return towlower(*(wchar_t*)compare) - towlower(*(wchar_t*)with);
}

static Fieldinfo* WCharFieldInfo = NULL;

Fieldinfo* GetWCharFieldInfo() {
    if (!WCharFieldInfo) {
        WCharFieldInfo = (Fieldinfo*)malloc(sizeof(Fieldinfo));
        WCharFieldInfo->size = sizeof(wchar_t);
        WCharFieldInfo->print = WcharPrint;
        WCharFieldInfo->compare = WcharCompare;
        WCharFieldInfo->copy = WcharCopy;
        WCharFieldInfo->compare_ignore_case = WcharCompareIgnoreCase;
    }
    return WCharFieldInfo;
}