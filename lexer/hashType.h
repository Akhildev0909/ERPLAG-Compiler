/**
 * Group Number 21
 * 1: Naman Luthra 2020A7PS1682P
 * 2: Arnav Tripathi 2020A7PS0082P
 * 3: Arya Kulkarni 2020A7PS1682P
 * 4: Akhil Dev 2020A7PS0032P
 * 5: Dhanush Soma 2020A7PS0050P
**/

#ifndef HASH_TYPE_H
#define HASH_TYPE_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define HASHPRIME 97
#define HASHSIZE 100
#define MAXLEXEMELEN 100
#define KEYNOTFOUND -1

typedef struct {
    char lexeme[MAXLEXEMELEN];
    void* value;
    bool isPresent;
}hashElem;

typedef hashElem hashTable[HASHSIZE];

#endif