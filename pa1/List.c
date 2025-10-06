//name: Sherry Lau 
//cruzID: slau15
//assignment: Pa1
//List.c

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>
#include "List.h"

typedef struct NodeObj{
   int data;
   struct NodeObj* next;
   struct NodeObj* prev;
} NodeObj;

typedef NodeObj* Node;

typedef struct ListObj{
    Node front;
    Node back;
    Node cursor;
    int listIndex;
    int length;
} ListObj;

int length(List L) {
    if (L == NULL) {
        fprintf(stderr, "List Error: calling length() on NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    return L->length;
}
Node newNode(int data){
   Node N = malloc(sizeof(NodeObj));
   assert(N!=NULL);
   N->data = data;
   N->next = NULL;
   N->prev = NULL;
   return N;
}

void freeNode(Node* pN){
   if(pN!=NULL && *pN!=NULL){
      free(*pN);
      *pN = NULL;
   }
}

List newList(void){
    List L = malloc(sizeof(ListObj));
    assert(L!=NULL);
    L->front = NULL;
    L->back = NULL;
    L->cursor = NULL;
    L->length = 0;
    L->listIndex = -1;
    return L;
}

void freeList(List* pL){
   if(pL!=NULL && *pL!=NULL){
      while(length(*pL)>0){
         deleteFront(*pL);
      }
      free(*pL);
      *pL = NULL;
   }
}

int listIndex(List L){
   if(L==NULL){
      fprintf(stderr, "List Error: calling listIndex() on NULL List reference\n");
      exit(EXIT_FAILURE);
   }
   return L->listIndex;
}

int front(List L){
   if(L==NULL){
      fprintf(stderr, "List Error: calling front() on NULL List reference\n");
      exit(EXIT_FAILURE);
   }
   if(length(L)<=0){
      fprintf(stderr, "List Error: calling front() on an empty List\n");
      exit(EXIT_FAILURE);
   }
   return L->front->data;
}

int back(List L){
   if(L==NULL){
      fprintf(stderr, "List Error: calling back() on NULL List reference\n");
      exit(EXIT_FAILURE);
   }
   if(length(L)<=0){
      fprintf(stderr, "List Error: calling back() on an empty List\n");
      exit(EXIT_FAILURE);
   }
   return L->back->data;
}

int get(List L){
   if(L==NULL){
      fprintf(stderr, "List Error: calling get() on NULL List reference\n");
      exit(EXIT_FAILURE);
   }
   if(length(L)<=0){
      fprintf(stderr, "List Error: calling get() on an empty List\n");
      exit(EXIT_FAILURE);
   }
   if(listIndex(L)<0){
      fprintf(stderr, "List Error: calling get() with an undefined cursor\n");
      exit(EXIT_FAILURE);
   }
   return L->cursor->data;
}

bool equals(List A, List B){
   if(A==NULL || B==NULL){
      fprintf(stderr, "List Error: calling equals() on NULL List reference\n");
      exit(EXIT_FAILURE);
   }
   if(length(A)!=length(B)){
      return false;
   }
   Node N = A->front;
   Node M = B->front;
   while(N!=NULL){
      if(N->data!=M->data){
         return false;
      }
      N = N->next;
      M = M->next;
   }
   return true;
}

void clear(List L){
   if(L==NULL){
      fprintf(stderr, "List Error: calling clear() on NULL List reference\n");
      exit(EXIT_FAILURE);
   }
   while(length(L)>0){
      deleteFront(L);
   }
   L->cursor = NULL;
   L->listIndex = -1;
}

void set(List L, int x){
   if(L==NULL){
      fprintf(stderr, "List Error: calling set() on NULL List reference\n");
      exit(EXIT_FAILURE);
   }
   if(length(L)<=0){
      fprintf(stderr, "List Error: calling set() on an empty List\n");
      exit(EXIT_FAILURE);
   }
   if(listIndex(L)<0){
      fprintf(stderr, "List Error: calling set() with an undefined cursor\n");
      exit(EXIT_FAILURE);
   }
   L->cursor->data = x;
}

void moveFront(List L){
   if(L==NULL){
      fprintf(stderr, "List Error: calling moveFront() on NULL List reference\n");
      exit(EXIT_FAILURE);
   }
   if(length(L)>0){
      L->cursor = L->front;
      L->listIndex = 0;
   }
}
 void moveBack(List L){
   if(L==NULL){
      fprintf(stderr, "List Error: calling moveBack() on NULL List reference\n");
      exit(EXIT_FAILURE);
   }
   if(length(L)>0){
      L->cursor = L->back;
      L->listIndex = L->length - 1;
   }
 }

    void movePrev(List L){
    if(L==NULL){
        fprintf(stderr, "List Error: calling movePrev() on NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    if(L->cursor!=NULL){
        if(L->cursor==L->front){
            L->cursor = NULL;
            L->listIndex = -1;
        }else{
            L->cursor = L->cursor->prev;
            L->listIndex--;
        }
    }
    }
    void moveNext(List L){
    if(L==NULL){
        fprintf(stderr, "List Error: calling moveNext() on NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    if(L->cursor!=NULL){
        if(L->cursor==L->back){
            L->cursor = NULL;
            L->listIndex = -1;
        }else{
            L->cursor = L->cursor->next;
            L->listIndex++;
        }
    }
    }  
    void prepend(List L, int x){
    if(L==NULL){
        fprintf(stderr, "List Error: calling prepend() on NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    Node N = newNode(x);
    if(L->length == 0){
        L->front = N;
        L->back = N;
    }else{
        N->next = L->front;
        L->front->prev = N;
        L->front = N;
    }
    L->length++;
    if(L->cursor != NULL){
        L->listIndex++;
    }
    }   
    void append(List L, int x){
    if(L==NULL){
        fprintf(stderr, "List Error: calling append() on NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    Node N = newNode(x);
    if(L->length == 0){
        L->front = N;
        L->back = N;
    }else{
        L->back->next = N;
        N->prev = L->back;
        L->back = N;
    }
    L->length++;
    if(L->cursor != NULL){
        L->listIndex++;
    }
}
    void insertBefore(List L, int x){
    if(L==NULL){
        fprintf(stderr, "List Error: calling insertBefore() on NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    if(L->length<=0){
        fprintf(stderr, "List Error: calling insertBefore() on an empty List\n");
        exit(EXIT_FAILURE);
    }
    if(L->listIndex<0){
        fprintf(stderr, "List Error: calling insertBefore() with an undefined cursor\n");
        exit(EXIT_FAILURE);
    }
    Node N = newNode(x);
    if(L->cursor == L->front){
        N->next = L->front;
        L->front->prev = N;
        L->front = N;
    }else{
        N->next = L->cursor;
        N->prev = L->cursor->prev;
        L->cursor->prev->next = N;
        L->cursor->prev = N;
    }
    L->length++;
    L->listIndex++;
    }   

    void insertAfter(List L, int x){
    if(L==NULL){
        fprintf(stderr, "List Error: calling insertAfter() on NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    if(L->length<=0){
        fprintf(stderr, "List Error: calling insertAfter() on an empty List\n");
        exit(EXIT_FAILURE);
    }
    if(L->listIndex<0){
        fprintf(stderr, "List Error: calling insertAfter() with an undefined cursor\n");
        exit(EXIT_FAILURE);
    }
    Node N = newNode(x);
    if(L->cursor == L->back){
        L->back->next = N;
        N->prev = L->back;
        L->back = N;
    }else{
        N->prev = L->cursor;
        N->next = L->cursor->next;
        L->cursor->next->prev = N;
        L->cursor->next = N;
    }
    L->length++;
    }   

    void deleteFront(List L){
    if(L==NULL){
        fprintf(stderr, "List Error: calling deleteFront() on NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    if(L->length<=0){
        fprintf(stderr, "List Error: calling deleteFront() on an empty List\n");
        exit(EXIT_FAILURE);
    }
    Node N = L->front;
    if(L->length == 1){
        L->front = NULL;
        L->back = NULL;
        L->cursor = NULL;
        L->listIndex = -1;
        L->length--;
        freeNode(&N);
    }else{
        L->front = L->front->next;
        L->front->prev = NULL;
        if(L->cursor == N){
            L->cursor = NULL;
            L->listIndex = -1;
        }else if(L->listIndex != -1){
            L->listIndex--;
        }
        L->length--;
        freeNode(&N);
    }
}
    

void deleteBack(List L) {
    if (L == NULL) {
        printf("List Error: calling deleteBack() on NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    if (L->length <= 0) {
        printf("List Error: calling deleteBack() on empty List\n");
        exit(EXIT_FAILURE);
    }
    
    Node temp = L->back;
    
    if (L->cursor == L->back) {
        L->cursor = NULL;
        L->listIndex = -1;
    }
    
    if (L->length == 1) {
        L->front = L->back = NULL;
    } else {
        L->back = L->back->prev;
        L->back->next = NULL;
    }
    
    freeNode(&temp);
    L->length--;
}

void delete(List L) {
    if (L == NULL) {
        printf("List Error: calling delete() on NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    if (L->length <= 0) {
        printf("List Error: calling delete() on empty List\n");
        exit(EXIT_FAILURE);
    }
    if (L->listIndex < 0) {
        printf("List Error: calling delete() with undefined cursor\n");
        exit(EXIT_FAILURE);
    }
    
    Node temp = L->cursor;
    
    if (L->cursor == L->front) {
        deleteFront(L);
    } else if (L->cursor == L->back) {
        deleteBack(L);
    } else {
        L->cursor->prev->next = L->cursor->next;
        L->cursor->next->prev = L->cursor->prev;
        freeNode(&temp);
        L->length--;
    }
    
    L->cursor = NULL;
    L->listIndex = -1;
    }


void printList(FILE* out, List L) {
    if (L == NULL) {
        printf("List Error: calling printList() on NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    
    Node current = L->front;
    fprintf(out, "(");
    while (current != NULL) {
        fprintf(out, "%d", current->data);
        if (current->next != NULL) {
            fprintf(out, ", ");
        }
        current = current->next;
    }
    fprintf(out, ")");
}

List copyList(List L) {
    if (L == NULL) {
        printf("List Error: calling copyList() on NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    List copy = newList();
    Node current = L->front;
    
    while (current != NULL) {
        append(copy, current->data);
        current = current->next;
    }
    
    return copy;
}