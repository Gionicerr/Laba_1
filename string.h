#ifndef STRING_H
#define STRING_H

#include "type.h"
#include <stddef.h>

typedef struct String {
    size_t Length;       
    void* Data;
    size_t Copacity;
    Fieldinfo* TypeInfo;
} String;

String* StringCreate(size_t copasity, Fieldinfo* type);
void StringDestroy(String* str);
void StringAppend(String* str, void* value);
void StringPrint(String* str);
String* StringConcat(String* str1, String* str2);
String* StringSubstring(String* src, size_t from, size_t to);
int StringFind(String* searchin, String* issearched);
int StringFindIgnoreRegister(String* searchin, String* issearched);
String** StringParsing(String* str, String* divider, size_t* count);
void StringParsingDestroy(String** str, size_t count);

#endif