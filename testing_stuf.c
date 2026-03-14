#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <wctype.h>
#include <assert.h>
#include "type.h"
#include "string.h"

Fieldinfo* CharType = NULL;
Fieldinfo* WcharType = NULL;



void TestCreateCharString() {
    printf("TestCreateCharString\n");
    
    String* CreatedString = StringCreate(10, CharType);
    assert(CreatedString != NULL);
    assert(CreatedString->Length == 0);
    assert(CreatedString->Copacity == 10);
    assert(CreatedString->TypeInfo == CharType);
    
    StringDestroy(CreatedString);
    printf("PASSED\n");
}

void TestCreateWcharString() {
    printf("TestCreateWcharString\n");
    
    String* CreatedString = StringCreate(10, WcharType);
    assert(CreatedString != NULL);
    assert(CreatedString->TypeInfo == WcharType);
    
    StringDestroy(CreatedString);
    printf("PASSED\n");
}

void TestCreateStringNullType() {
    printf("TestCreateStringNullType\n");
    
    String* CreatedString = StringCreate(10, NULL);
    assert(CreatedString == NULL);
    
    printf("PASSED\n");
}

void TestAppendChars() {
    printf("TestAppendChars\n");
    
    String* GivenString = StringCreate(10, CharType);
    char Buffer[] = "Hello";
    for (size_t i = 0; Buffer[i] != '\0'; i++) {
        StringAppend(GivenString, &Buffer[i]);
    }
    assert(GivenString->Length == 5);
    
    StringDestroy(GivenString);
    printf("PASSED\n");
}

void TestAppendBeyondCapacity() {
    printf("TestAppendBeyondCapacity\n");
    
    String* GivenString = StringCreate(2, CharType);
    char Buffer[] = "Hello World";
    for (size_t i = 0; Buffer[i] != '\0'; i++) {
        StringAppend(GivenString, &Buffer[i]);
    }
    assert(GivenString->Length == 11);
    assert(GivenString->Copacity >= 11);
    
    StringDestroy(GivenString);
    printf("PASSED\n");
}

void TestConcatStrings() {
    printf("TestConcatStrings\n");
    
    String* GivenString1 = StringCreate(10, CharType);
    String* GivenString2 = StringCreate(10, CharType);
    char Buffer1[] = "Hi", Buffer2[] = "!";
    
    for (size_t i = 0; Buffer1[i]; i++) StringAppend(GivenString1, &Buffer1[i]);
    for (size_t i = 0; Buffer2[i]; i++) StringAppend(GivenString2, &Buffer2[i]);
    
    String* Result = StringConcat(GivenString1, GivenString2);
    assert(Result != NULL);
    assert(Result->Length == 3);
    
    StringDestroy(GivenString1);
    StringDestroy(GivenString2);
    StringDestroy(Result);
    printf("PASSED\n");
}

void TestConcatMismatchedTypes() {
    printf("TestConcatMismatchedTypes\n");
    
    String* GivenString1 = StringCreate(10, CharType);
    String* GivenString2 = StringCreate(10, WcharType);
    
    String* Result = StringConcat(GivenString1, GivenString2);
    assert(Result == NULL);
    
    StringDestroy(GivenString1);
    StringDestroy(GivenString2);
    printf("PASSED\n");
}

void TestSubstringString() {
    printf("TestSubstringString\n");
    
    String* GivenString = StringCreate(20, CharType);
    char Buffer[] = "Hello World";
    for (size_t i = 0; Buffer[i]; i++) StringAppend(GivenString, &Buffer[i]);
    
    String* Result = StringSubstring(GivenString, 0, 4);
    assert(Result != NULL);
    assert(Result->Length == 5);
    
    StringDestroy(GivenString);
    StringDestroy(Result);
    printf("PASSED\n");
}

void TestSubstringInvalid() {
    printf("TestSubstringInvalid\n");
    
    String* GivenString = StringCreate(10, CharType);
    char Buffer[] = "Hello";
    for (size_t i = 0; Buffer[i]; i++) StringAppend(GivenString, &Buffer[i]);
    
    String* Result = StringSubstring(GivenString, 5, 3);
    assert(Result == NULL);
    
    StringDestroy(GivenString);
    printf("PASSED\n");
}

void TestFindInString() {
    printf("TestFindInString\n");
    
    String* SearchIn = StringCreate(50, CharType);
    String* IsSearched = StringCreate(10, CharType);
    char TextBuffer[] = "Hello World", SearchBuffer[] = "World";
    
    for (size_t i = 0; TextBuffer[i]; i++) StringAppend(SearchIn, &TextBuffer[i]);
    for (size_t i = 0; SearchBuffer[i]; i++) StringAppend(IsSearched, &SearchBuffer[i]);
    
    int Position = StringFind(SearchIn, IsSearched);
    assert(Position == 6);
    
    StringDestroy(SearchIn);
    StringDestroy(IsSearched);
    printf("PASSED\n");
}

void TestFindInStringIgnoreCase() {
    printf("TestFindInStringIgnoreCase\n");
    
    String* SearchIn = StringCreate(50, CharType);
    String* IsSearched = StringCreate(10, CharType);
    char TextBuffer[] = "Hello World", SearchBuffer[] = "world";
    
    for (size_t i = 0; TextBuffer[i]; i++) StringAppend(SearchIn, &TextBuffer[i]);
    for (size_t i = 0; SearchBuffer[i]; i++) StringAppend(IsSearched, &SearchBuffer[i]);
    
    int Position = StringFindIgnoreRegister(SearchIn, IsSearched);
    assert(Position == 6);
    
    StringDestroy(SearchIn);
    StringDestroy(IsSearched);
    printf("PASSED\n");
}

void TestFindNotFound() {
    printf("TestFindNotFound\n");
    
    String* SearchIn = StringCreate(50, CharType);
    String* IsSearched = StringCreate(10, CharType);
    char TextBuffer[] = "Hello World", SearchBuffer[] = "XYZ";
    
    for (size_t i = 0; TextBuffer[i]; i++) StringAppend(SearchIn, &TextBuffer[i]);
    for (size_t i = 0; SearchBuffer[i]; i++) StringAppend(IsSearched, &SearchBuffer[i]);
    
    int Position = StringFind(SearchIn, IsSearched);
    assert(Position == -1);
    
    StringDestroy(SearchIn);
    StringDestroy(IsSearched);
    printf("PASSED\n");
}

void TestStringParcing() {
    printf("TestStringParcing\n");
    
    String* GivenString = StringCreate(50, CharType);
    String* SeparatorString = StringCreate(10, CharType);
    char TextBuffer[] = "A,B,C", SeparatorBuffer[] = ",";
    
    for (size_t i = 0; TextBuffer[i]; i++) StringAppend(GivenString, &TextBuffer[i]);
    for (size_t i = 0; SeparatorBuffer[i]; i++) StringAppend(SeparatorString, &SeparatorBuffer[i]);
    
    size_t Count = 0;
    String** Result = StringParcing(GivenString, SeparatorString, &Count);
    assert(Result != NULL);
    assert(Count >= 3);
    
    StringDestroy(GivenString);
    StringDestroy(SeparatorString);
    StringParcingDestroy(Result, Count);
    printf("PASSED\n");
}

void TestWcharAppend() {
    printf("TestWcharAppend\n");
    
    String* GivenString = StringCreate(10, WcharType);
    wchar_t CharToAppend = L'И';
    StringAppend(GivenString, &CharToAppend);
    assert(GivenString->Length == 1);
    
    StringDestroy(GivenString);
    printf("PASSED\n");
}

void TestDestroyNull() {
    printf("TestDestroyNull\n");
    
    StringDestroy(NULL);
    
    printf("PASSED\n");
}

void TestTypeInfo() {
    printf("TestTypeInfo\n");
    
    Fieldinfo* Info = GetCharFieldInfo();
    assert(Info != NULL);
    assert(Info->size == sizeof(char));
    assert(Info->print != NULL);
    assert(Info->compare != NULL);
    assert(Info->copy != NULL);
    
    printf("PASSED\n");
}


int main() {
    setlocale(LC_ALL, "");
    CharType = GetCharFieldInfo();
    WcharType = GetWCharFieldInfo();
    
    printf("Starting tests \n\n");
    
    TestCreateCharString();
    TestCreateWcharString();
    TestCreateStringNullType();
    TestAppendChars();
    TestAppendBeyondCapacity();
    TestConcatStrings();
    TestConcatMismatchedTypes();
    TestSubstringString();
    TestSubstringInvalid();
    TestFindInString();
    TestFindInStringIgnoreCase();
    TestFindNotFound();
    TestStringParcing();
    TestWcharAppend();
    TestDestroyNull();
    TestTypeInfo();
    
    printf("\nAll tests passed!\n");
    while(1){
        
    }
    return 0;
}