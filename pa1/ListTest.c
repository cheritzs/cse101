//name: Sherry Lau
//cruzID: slau15
//assignment: Pa1
//ListTest.c

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "List.h"

int main() {
    printf("=== Test 1: Basic List Operations ===\n");
    List L = newList();
    
    printf("Length: %d (expected: 0)\n", length(L));
    printf("Index: %d (expected: -1)\n", listIndex(L));
    
    append(L, 1);
    append(L, 2);
    append(L, 3);
    printf("After append 1,2,3: ");
    printList(stdout, L);
    printf(" (expected: (1, 2, 3))\n");
    
    prepend(L, 0);
    printf("After prepend 0: ");
    printList(stdout, L);
    printf(" (expected: (0, 1, 2, 3))\n");
    
    moveFront(L);
    printf("Cursor at front: %d (expected: 0)\n", get(L));
    
    moveNext(L);
    printf("After moveNext: %d (expected: 1)\n", get(L));
    
    insertBefore(L, 99);
    printf("After insertBefore 99: ");
    printList(stdout, L);
    printf(" (expected: (0, 99, 1, 2, 3))\n");
    
    insertAfter(L, 88);
    printf("After insertAfter 88: ");
    printList(stdout, L);
    printf(" (expected: (0, 99, 1, 88, 2, 3))\n");
    
    moveBack(L);
    printf("Cursor at back: %d (expected: 3)\n", get(L));
    movePrev(L);
    printf("After movePrev: %d (expected: 2)\n", get(L));
    
    set(L, 77);
    printf("After set to 77: ");
    printList(stdout, L);
    printf(" (expected: (0, 99, 1, 88, 77, 3))\n");
    
    delete(L);
    printf("After delete cursor: ");
    printList(stdout, L);
    printf(" (expected: (0, 99, 1, 88, 3))\n");
    printf("Index after delete: %d (expected: -1)\n", listIndex(L));
    
    deleteFront(L);
    printf("After deleteFront: ");
    printList(stdout, L);
    printf(" (expected: (99, 1, 88, 3))\n");
    
    deleteBack(L);
    printf("After deleteBack: ");
    printList(stdout, L);
    printf(" (expected: (99, 1, 88))\n");
    
    printf("\n=== Test 2: Copy and Equals ===\n");
    List L2 = copyList(L);
    printf("Original: ");
    printList(stdout, L);
    printf("\n");
    printf("Copy: ");
    printList(stdout, L2);
    printf("\n");
    printf("Equals: %s (expected: true)\n", equals(L, L2) ? "true" : "false");
    
    append(L2, 100);
    printf("After modifying copy, equals: %s (expected: false)\n", equals(L, L2) ? "true" : "false");
    
    printf("\n=== Test 3: Cursor Boundary Conditions ===\n");
    clear(L);
    append(L, 10);
    append(L, 20);
    append(L, 30);
    
    moveFront(L);
    movePrev(L); // this should make cursor undefined
    printf("After movePrev at front, index: %d (expected: -1)\n", listIndex(L));
    
    moveBack(L);
    moveNext(L); // this should make cursor undefined
    printf("After moveNext at back, index: %d (expected: -1)\n", listIndex(L));
    
    //clear and empty
    printf("\n=== Test 4: Clear List ===\n");
    clear(L);
    printf("After clear, length: %d (expected: 0)\n", length(L));
    printf("After clear, index: %d (expected: -1)\n", listIndex(L));
    
    freeList(&L);
    freeList(&L2);
    
    printf("\nAll tests completed successfully!\n");
    return 0;
}