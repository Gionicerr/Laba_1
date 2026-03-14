#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <wctype.h>
#include <stdbool.h>
#include "type.h"
#include "string.h"


String** Strings=NULL;
Fieldinfo* WcharType=NULL;
Fieldinfo* CharType=NULL;

int StringsCount=0;
int StringsCopacity=0;
int AddNewStringToExisting(String* GivenString){
    if(StringsCount>=StringsCopacity){
        int NewStringsCopacity;
        if(StringsCopacity==0){
            NewStringsCopacity=4;
        }
        else{
            NewStringsCopacity=StringsCopacity * 2;
        }
        String** NewStrings=(String**)realloc(Strings, NewStringsCopacity * sizeof(String*));
        if(!NewStrings){
            printf("Unexpected Error, failed to realloc new string\n\n");
            return -1;
        }
        StringsCopacity=NewStringsCopacity;
        Strings=NewStrings;
    }
    Strings[StringsCount]=GivenString;
    return StringsCount++;
}

void ClearInput() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int GetStringIndex(const char* Prompt){
    int Index;
    printf("%s",Prompt);
    scanf("%d",&Index);
    ClearInput();
    if(Index<0 || Index>StringsCount || Strings[Index]==0){
        printf("ERROR, check if your Index is correct\n\n");
        return -1;
    }
    return Index;
}

void CreateString(){
    int Choice;
    printf("Choose type\n 1)Char    |     2)Wchar\n\n");
    scanf("%d",&Choice);
    ClearInput();
    Fieldinfo* Type=NULL;
    if(Choice==1){
        Type=CharType;
    }
    else if(Choice==2){
        Type=WcharType;
    }
    else{
        printf("ERROR, Unexpected choice\n\n");
        return;
    }
    int CopacityCrSt;
    printf("Input string cap: ");
    scanf("%d",&CopacityCrSt);
    ClearInput();
    printf("\n");
    String* GivenString=StringCreate(CopacityCrSt,Type);
    if(Type==CharType){
        char Buffer[4096];
        fgets(Buffer, 4096, stdin);
        for(size_t i=0; Buffer[i] && Buffer[i]!='\n';i++){
            StringAppend(GivenString,&Buffer[i]);
        }
    }
    else if(Type==WcharType){
        wchar_t WBuffer[9112];
        fgetws(WBuffer, sizeof(WBuffer), stdin);
        for(size_t i=0; WBuffer[i] && WBuffer[i]!='\n';i++){
            StringAppend(GivenString,&WBuffer[i]);
        }
    }
    int Index=AddNewStringToExisting(GivenString);
    if(Index>=0){
        printf("Success, created in Idx: %d\n",Index);
    }
    else{
        StringDestroy(GivenString);
        printf("ERROR, failed to create newe string\n\n");
    }
}

void DeleteString(){
    int Index=GetStringIndex("Index of string \n");
    if(Index<0) return;
    StringDestroy(Strings[Index]);
    for (int i=Index; i<StringsCount - 1; i++) {
        Strings[i] = Strings[i + 1];
    }
    Strings[StringsCount-1]=NULL;
    StringsCount--;
}

void AppendString(){
    int Index=GetStringIndex("Index of string \n");
    if(Index<0) return;
    String* GivenString=Strings[Index];
    if(GivenString->TypeInfo->size==1){
        printf("Input what you input: \n");
        char Buffer[4096];
        fgets(Buffer,4096,stdin);
        for(size_t i=0; Buffer[i] && Buffer[i]!='\n';i++){
            StringAppend(GivenString,&Buffer[i]);
        }
    }
    else{
        wchar_t WBuffer[9112];
        fgetws(WBuffer, sizeof(WBuffer), stdin);
        for(size_t i=0; WBuffer[i] && WBuffer[i]!='\n';i++){
            StringAppend(GivenString,&WBuffer[i]);
        }
    }
    printf("Done\n\n");
}

void PrintString(){
    int Index=GetStringIndex("Index of string \n");
    if(Index<0) return;
    StringPrint(Strings[Index]);
}

void ConcatStrings(){
    int Index1=GetStringIndex("Index of first string \n");
    if(Index1<0) return;
    int Index2=GetStringIndex("Index of second string \n");
    if(Index2<0) return;
    if(Strings[Index1]->TypeInfo==CharType)printf("Char\n");
    if(Strings[Index2]->TypeInfo==WcharType)printf("Whcar\n");
    String* result=StringConcat(Strings[Index1],Strings[Index2]);
    if(!result){
        printf("Unexpected ERROR, failed to Concat\n\n");
    }
    int Index=AddNewStringToExisting(result);
    if(Index>=0){
        printf("Success, string saved in %d index\n",Index);
    }
    else {
        StringDestroy(result);
        printf("Unexpected ERROR, failed to create Concated string\n\n");
    }
}

void SubstringString(){
    int Index=GetStringIndex("Index of first string \n");
    if(Index<0) return;
    size_t SubsFrom,SubsTo;
    printf("Substring from: \n");
    scanf("%zu",&SubsFrom);
    ClearInput();
    printf("Substring to: \n");
    scanf("%zu", &SubsTo);
    ClearInput();
    String* result=StringSubstring(Strings[Index],SubsFrom,SubsTo);
    if (!result) {
        printf("Unexpected ERROR, failed to Substring\n\n");
        return;
    }
    int Index2=AddNewStringToExisting(result);
    if(Index2>=0){
        printf("Success created in Index %d\n",Index2);
    }
    else{
        printf("Unexpected ERROR, failed to create Substring string\n\n");
        StringDestroy(result);
    }
}

void FindInString(){
    int IndexT=GetStringIndex("Index of text string \n");
    if(IndexT<0) return;
    int IndexS=GetStringIndex("Index of search string \n");
    if(IndexS<0) return;
    int Position = StringFind(Strings[IndexT],Strings[IndexS]);
    if(Position<0){
        printf("No such string in string detected\n\n");
    }
    else{
        printf("Found on %d.\n",Position);
    }
}

void FindInStringIgnoreCase(){
    int IndexT=GetStringIndex("Index of text string \n");
    if(IndexT<0) return;
    int IndexS=GetStringIndex("Index of search string \n");
    if(IndexS<0) return;
    int Position = StringFindIgnoreRegister(Strings[IndexT],Strings[IndexS]);
    if(Position<0){
        printf("No such string in string detected\n\n");
    }
    else{
        printf("Found on %d.\n",Position);
    }
}

void StringPars(){
    int IndexT = GetStringIndex("Index of text string \n");
    if(IndexT<0) return;
    int IndexS = GetStringIndex("Index of separator string \n");
    if(IndexS<0) return;
    String* GivenStrings = Strings[IndexT];
    String* DividerString = Strings[IndexS];
    size_t Count=0;
    String** Result = StringParsing(GivenStrings, DividerString, &Count);
    if(!Result){
        printf("Failed to find any Parsing cases \n\n");
    }
    else{
        for(size_t i=0; i<Count; i++){
            printf("Parsed \n");
            StringPrint(Result[i]);

            int NewIndex = AddNewStringToExisting(Result[i]);
            if(NewIndex>=0){
                printf("Saved at %d\n",NewIndex);
            }
        }
    }
    free(Result);
}

void menu(int Choice){
    switch(Choice){
        case 1:
            CreateString();
            break;
        case 2:
            DeleteString();
            break;
        case 3:
            AppendString();
            break;
        case 4:
            PrintString();
            break;
        case 5:
            ConcatStrings();
            break;
        case 6:
            SubstringString();
            break;
        case 7:
            FindInString();
            break;
        case 8:
            FindInStringIgnoreCase();
            break;
        case 9:
            StringPars();
            break;
        }
    }

int main(){
    WcharType=GetWCharFieldInfo();
    CharType=GetCharFieldInfo();
    setlocale(LC_ALL, "");
    int Choosing;
    while(true){
        printf("1) Create new String\n");
        printf("2) Delete String\n");
        printf("3) Append a String\n");
        printf("4) Print a String\n");
        printf("5) Concat Strings\n");
        printf("6) Subs Strings\n");
        printf("7) Find in String\n");
        printf("8) Find in String (no register oaoaioiaosoiooaio)\n");
        printf("9) Parsing\n");
        printf("0) EXIT\n");
        scanf("%d",&Choosing);
        ClearInput();
        menu(Choosing);
        if(Choosing==0) break;
    }
    for(size_t i=0; i<StringsCount; i++){
        if(Strings[i]!=NULL){
            StringDestroy(Strings[i]);
        }
    }
    free(Strings);
    return 0;
}