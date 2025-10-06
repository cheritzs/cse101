//name: Sherry Lau
//cruzID: slau15
//assignment: Pa1
//List.h

#ifndef LIST_H
#define LIST_H

#include <stdbool.h>
#include <stdio.h>

typedef struct ListObj* List;

//forward declaration
struct ListObj;

List newList(void);
void freeList(List* pL);

//functions 
int length(List L);
int listIndex(List L); //changed index to listIndex because index is a reserved word in C. had conflicts when compiling.
int front(List L);
int back(List L);
int get(List L);
bool equals(List A, List B);

void clear(List L);
void set(List L, int x);
void moveFront(List L);
void moveBack(List L);
void movePrev(List L);
void moveNext(List L);
void prepend(List L, int x);
void append(List L, int x);
void insertBefore(List L, int x);
void insertAfter(List L, int x);
void deleteFront(List L);
void deleteBack(List L);
void delete(List L);



void printList(FILE* out, List L);
List copyList(List L);

#endif
