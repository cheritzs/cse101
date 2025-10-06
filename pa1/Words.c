//name: Sherry Lau
//cruzID: slau15
//assignment: Pa1
//Words.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "List.h"
#include <ctype.h>
#include <sys/types.h>

#define INITIAL_SIZE 10

int isDelimiter(char c) {
        char delimiters[] = " \t\n\r\\\"\',<.>/?;:[{]}|`~!@#$%^&*()-_=+0123456789";
        for (int i = 0; delimiters[i] != '\0'; i++){
            if (c == delimiters[i]) {
                return 1;
            }
        }
        return 0;
}   

char** extractWords(const char* line, int* wordCount) {
    if (line == NULL || wordCount == NULL) return NULL;
    
    int size = INITIAL_SIZE;
    char** words = malloc(size * sizeof(char*));
    *wordCount = 0;
    
    int lineLen = strlen(line);
    int start = -1;
    
    for (int i = 0; i <= lineLen; i++) {
        if (i < lineLen && !isDelimiter(line[i])) {
            if (start == -1) {
                start = i;
            }
        } else {
            if (start != -1) {
                int wordLen = i - start;
                if (wordLen > 0) {
                    char* word = malloc((wordLen + 1) * sizeof(char));
                    strncpy(word, line + start, wordLen);
                    word[wordLen] = '\0';
                    
                    if (*wordCount >= size) {
                        size *= 2;
                        words = realloc(words, size * sizeof(char*));
                    }
                    
                    words[*wordCount] = word;
                    (*wordCount)++;
                }
                start = -1;
            }
        }
    }
    
    return words;
}

int isDuplicate(char** uniqueWords, int count, const char* word) {
    for (int i = 0; i < count; i++) {
        if (strcmp(uniqueWords[i], word) == 0) {
            return 1;
        }
    }
    return 0;
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input file> <output file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    
    FILE* input = fopen(argv[1], "r");
    if (input == NULL) {
        fprintf(stderr, "Error: cannot open input file %s\n", argv[1]);
        exit(EXIT_FAILURE);
    }

    // first 1
    char** uniqueWords = NULL;
    int wordCount = 0;
    int arraySize = INITIAL_SIZE;
    
    uniqueWords = malloc(arraySize * sizeof(char*));
    
    char* line = NULL;
    size_t linecap = 0;
    ssize_t linelen;
    
    while ((linelen = getline(&line, &linecap, input)) > 0) {
        int wordsInLine = 0;
        char** words = extractWords(line, &wordsInLine);
        
        for (int i = 0; i < wordsInLine; i++) {
            if (!isDuplicate(uniqueWords, wordCount, words[i])) {
                if (wordCount >= arraySize) {
                    arraySize *= 2;
                    uniqueWords = realloc(uniqueWords, arraySize * sizeof(char*));
                }
                
                uniqueWords[wordCount] = malloc(strlen(words[i]) + 1);
                strcpy(uniqueWords[wordCount], words[i]);
                wordCount++;
            }
            free(words[i]); //frees temporary word
        }
        free(words);
    }
    
    free(line);
    fclose(input);
    
    // second 2
    List indexList = newList();
    
    if (wordCount > 0) {
        append(indexList, 0);
        
        for (int i = 1; i < wordCount; i++) {
            moveFront(indexList);
            int inserted = 0;
            
            while (index(indexList) >= 0 && !inserted) {
                int currentIndex = get(indexList);
                if (strcmp(uniqueWords[i], uniqueWords[currentIndex]) < 0) {
                    insertBefore(indexList, i);
                    inserted = 1;
                } else {
                    moveNext(indexList);
                }
            }
            
            if (!inserted) {
                append(indexList, i);
            }
        }
    }

     // third 3
    FILE* output = fopen(argv[2], "w");
    if (output == NULL) {
        fprintf(stderr, "Error: cannot open output file %s\n", argv[2]);
        exit(EXIT_FAILURE);
    }
    
    // Print the index list
    printList(output, indexList);
    fprintf(output, "\n\n");
    
    // Print words in alphabetical order using the index list
    moveFront(indexList);
    while (index(indexList) >= 0) {
        int currentIndex = get(indexList);
        fprintf(output, "%s\n", uniqueWords[currentIndex]);
        moveNext(indexList);
    }
    
    fclose(output);
    
    // Cleanup
    for (int i = 0; i < wordCount; i++) {
        free(uniqueWords[i]);
    }
    free(uniqueWords);
    freeList(&indexList);
    
    return EXIT_SUCCESS;
}