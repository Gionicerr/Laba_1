#include "string.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

static bool IsSeparator(void* CurrentElement, String* GivenString){
    for(size_t i=0; i<GivenString->Length; i++){
        void* NeededElement = (char*)GivenString->Data + i * GivenString->TypeInfo->size;
        if(GivenString->TypeInfo->compare(CurrentElement, NeededElement)==0){
            return true;
        }
    }
    return false;
}

static void Resize(String* GivenString) {
    size_t NewCopacity = GivenString->Copacity *= 2;
    void* TempData = realloc(GivenString->Data, NewCopacity * GivenString->TypeInfo->size);
    if(!TempData){
        printf("ERROR, failed to resize string\n\n");
        return;
    }
    GivenString->Data = TempData;
    GivenString->Copacity = NewCopacity;
}

String* StringCreate(size_t Copacity, Fieldinfo* Type) {
    if (!Type) return NULL;
    String* CreatedString = (String*)malloc(sizeof(String));
    if (!CreatedString) return NULL;
    CreatedString->Length = 0;
    CreatedString->TypeInfo = Type;
    CreatedString->Copacity = Copacity;
    CreatedString->Data = malloc(Copacity * Type->size);
    if (!CreatedString->Data) {
        free(CreatedString);
        return NULL;
    }
    return CreatedString;
}

void StringDestroy(String* GivenString) {
    if (GivenString) {
        free(GivenString->Data);
        free(GivenString);
    }
}

void StringAppend(String* GivenString, void* Value) {
    if (!GivenString || !Value) return;
    if (GivenString->Length == GivenString->Copacity) {
        Resize(GivenString);
    }
    void* ToAppend=(char*)GivenString->Data+GivenString->Length * GivenString->TypeInfo->size;
    GivenString->TypeInfo->copy(ToAppend, Value);
    GivenString->Length++;
}

void StringPrint(String* GivenString) {
    if (!GivenString){
        printf("No string\n");
        return;
    };
    for (size_t i = 0; i < GivenString->Length; i++){
        void* ElemPrt = (char*)GivenString->Data + i * GivenString->TypeInfo->size;
        GivenString->TypeInfo->print(ElemPrt);
        }
    printf("\n");
} 


String* StringConcat(String* GivenString1, String* GivenString2) {
    if (!GivenString1 || !GivenString2){
        printf("No string\n");
        return NULL;
    };
    if (GivenString1->TypeInfo!=GivenString2->TypeInfo){
        printf("Types unmatched\n");
        return NULL;
    };
    String* Result = StringCreate(GivenString1->Length + GivenString2->Length, GivenString1->TypeInfo);
    if (!Result){
        printf("Couldn't create\n");
        return NULL;
    }
    size_t TypeSize=GivenString1->TypeInfo->size;
    for (size_t i = 0; i < GivenString1->Length; i++) {
        void* TempString = (char*)GivenString1->Data + i * TypeSize;
        StringAppend(Result, TempString);
    }
    for (size_t i = 0; i < GivenString2->Length; i++) {
        void* TempString = (char*)GivenString2->Data + i * TypeSize;
        StringAppend(Result, TempString);
    }
    return Result;
}

String* StringSubstring(String* GivenString, size_t SubsFrom, size_t SubsTo) {
    if (!GivenString){
        printf("No string\n");
        return NULL;
    }
    if (SubsFrom>SubsTo || SubsTo>=GivenString->Length){
        printf("Wrong asnwer, try again ;)\n");
        return NULL;
    }
    String* Result=StringCreate(SubsTo - SubsFrom + 1, GivenString->TypeInfo);
    if (!Result){
        printf("unexpected ERROR, failed to make the operation\n");
        return NULL;
    }
    size_t TypeSize = GivenString->TypeInfo->size;
    for (size_t i = SubsFrom; i <= SubsTo; i++){
        void* ElemFromSubs = (char*)GivenString->Data + i * TypeSize;
        StringAppend(Result, ElemFromSubs);
    }
    return Result;
}

int StringFind(String* SearchIn, String* IsSearched) {
    if (!SearchIn || !IsSearched){
        printf("No string\n");    
        return -1;
    }
    if (SearchIn->TypeInfo!=IsSearched->TypeInfo){
        printf("Types not matching\n");
        return -1;
    }
    if (IsSearched->Length > SearchIn->Length){
        printf("Incorrect Length\n");
        return -1;}
    if (IsSearched->Length == 0){
        printf("ib\n");
        return 0;}
    
    size_t TypeSize = SearchIn->TypeInfo->size;
    for (size_t i = 0; i <= SearchIn->Length - IsSearched->Length; i++) {
        int match = 1;
        for (size_t j = 0; j < IsSearched->Length; j++) {
            void* Searched = (char*)IsSearched->Data + j * TypeSize;
            void* In = (char*)SearchIn->Data + (i + j) * TypeSize;
            if (SearchIn->TypeInfo->compare(In, Searched) != 0) {
                match = 0;
                break;
            }
        }
        if (match) return (int)i;
    }
    return -1;
}

int StringFindIgnoreRegister(String* SearchIn, String* IsSearched) {
    if (!SearchIn || !IsSearched){
        printf("No string\n");    
        return -1;
    }
    if (SearchIn->TypeInfo!=IsSearched->TypeInfo){
        printf("Types not matching\n");
        return -1;
    }
    if (IsSearched->Length > SearchIn->Length){
        printf("Incorrect Length\n");
        return -1;}
    if (IsSearched->Length == 0){
        printf("Zero length\n");
        return 0;}
    
    size_t TypeSize = SearchIn->TypeInfo->size;
    for (size_t i = 0; i <= SearchIn->Length - IsSearched->Length; i++) {
        int match = 1;
        for (size_t j = 0; j < IsSearched->Length; j++) {
            void* Searched = (char*)IsSearched->Data + j * TypeSize;
            void* In = (char*)SearchIn->Data + (i + j) * TypeSize;
            if (SearchIn->TypeInfo->compare_ignore_case(In, Searched) != 0) {
                match = 0;
                break;
            }
        }
        if (match) return (int)i;
    }
    return -1;
}

String** StringParsing(String* GivenString, String* Separator, size_t* StringsCount){
    *StringsCount = 0;
    if(!GivenString || GivenString->Length==0 || !Separator->Length){
        printf("ERROR, check your string or Separator string\n\n");
        return NULL;
    }
    size_t DevidCount = 1;
    for(size_t CharIdx=0; CharIdx<GivenString->Length; CharIdx++){
        void* CurrentElem = (char*)GivenString->Data + CharIdx * GivenString->TypeInfo->size;
        if(IsSeparator(CurrentElem, Separator)){
            DevidCount += 2;
        }
    }
    size_t Start = 0;
    String** Result = malloc(DevidCount * sizeof(String*));
    if(!Result){
        printf("Unexpected ERROR, failed to malloc\n\n");
        return NULL;
    }
    for(size_t CharIdx=0; CharIdx<GivenString->Length; CharIdx++){
        void* CurrentElem = (char*)GivenString->Data + CharIdx * GivenString->TypeInfo->size;
        if(IsSeparator(CurrentElem, Separator)){
            if(CharIdx > Start){
                String* Token = StringSubstring(GivenString, Start, CharIdx - 1);
                if(Token){
                    Result[(*StringsCount)++] = Token;
                }
                else{
                    printf("Unexpected ERROR, failed to substring\n\n");
                    StringParsingDestroy(Result, *StringsCount);
                    return NULL;
                }
            }
            String* SaveSpeartor = StringCreate(1, GivenString->TypeInfo);
            if(SaveSpeartor){
                StringAppend(SaveSpeartor, CurrentElem);
                Result[(*StringsCount)++] = SaveSpeartor;
            }
            else{
                printf("Unexpected ERROR, failed to substring\n\n");
                StringParsingDestroy(Result, *StringsCount);
                return NULL;
            }
            Start = CharIdx + 1;
        }
    }
    if(Start < GivenString->Length){
        String* Token = StringSubstring(GivenString, Start, GivenString->Length - 1);
        if(Token){
            Result[(*StringsCount)++] = Token;
        }
        else{
            printf("Unexpected ERROR, failed to substring\n\n");
            StringParsingDestroy(Result, *StringsCount);
            return NULL;
        }
    }
    return Result;
}

void StringParsingDestroy(String** GivenStrings, size_t StringsCount){
    for(size_t i=0; i<StringsCount; i++){
        if(GivenStrings[i]){
            StringDestroy(GivenStrings[i]);
        }
    }
    free (GivenStrings);
}

