/**
 * Group Number 21
 * 1: Naman Luthra 2020A7PS1682P
 * 2: Arnav Tripathi 2020A7PS0082P
 * 3: Arya Kulkarni 2020A7PS1682P
 * 4: Akhil Dev 2020A7PS0032P
 * 5: Dhanush Soma 2020A7PS0050P
**/

#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <stdbool.h>
#include "hashType.h"

int hashValUtil(int a, int b, int m);

void initHashTable(hashTable);

int hash(char *str);

void hashInsert(hashTable table, char *lexeme, int value);

int searchHash(hashTable table, char *lexeme);

void hashInsertPtr(hashTable table, char *lexeme, void *value_ptr);

void* searchHashPtr(hashTable table, char *lexeme);

bool keyPresentInHash(hashTable table, char *lexeme);

#endif