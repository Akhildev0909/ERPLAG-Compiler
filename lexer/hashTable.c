/**
 * Group Number 21
 * 1: Naman Luthra 2020A7PS1682P
 * 2: Arnav Tripathi 2020A7PS0082P
 * 3: Arya Kulkarni 2020A7PS1682P
 * 4: Akhil Dev 2020A7PS0032P
 * 5: Dhanush Soma 2020A7PS0050P
**/

#include "hashTable.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int hashValUtil(int n1, int n2, int n3){
    int res = 1;
    while(n2>0){
        if(n2&1){
            res = (res*n1)%n3;
        }
        n1 = (n1*n1)%n3;
        n2 >>= 1;
    }
    return res;
}

void initHashTable(hashTable table){
    if(table==NULL){
        perror("HASH TABLE ALLOCATION ERROR!! Insufficient memory");
        return;
    }
    for(int i = 0; i < HASHSIZE; i++){
        table[i].isPresent = false;
        table[i].value = NULL;
    }
}

int hash(char* str){
    int len = strlen(str);
    int res = 0;
    for(int i = 0; i < len; i++){
        res += ((str[i]*hashValUtil(HASHPRIME, i, HASHSIZE))%HASHSIZE);
    }
    return res%HASHSIZE;
}

void hashInsert(hashTable table, char* lexeme, int value){
    int hashVal = hash(lexeme);
    int quadProbe = 1;
    while(table[hashVal].isPresent){
        hashVal = (hashVal + quadProbe*quadProbe)%HASHSIZE;
        quadProbe++;
    }
	cpyString(table[hashVal].lexeme, lexeme, MAXLEXEMELEN);
	table[hashVal].isPresent = true;
	table[hashVal].value = malloc(sizeof(int));
	*(int*)(table[hashVal].value) = value;
}

int searchHash(hashTable table, char* lexeme){
    int hashVal = hash(lexeme);
    int quadProbe = 1;
    while(table[hashVal].isPresent){
        if(strcmp(lexeme, table[hashVal].lexeme)==0){
            return *(int*)(table[hashVal].value);
        }
        hashVal = (hashVal + quadProbe*quadProbe)%HASHSIZE;
        quadProbe++;
    }
    return KEYNOTFOUND;
}

void hashInsertPtr(hashTable table, char* lexeme, void* value_ptr){
    int hashVal = hash(lexeme);
    int quadProbe = 1;
    while(table[hashVal].isPresent){
        if(strcmp(table[hashVal].lexeme, lexeme)==0){
            break;
        }
        hashVal = (hashVal+quadProbe*quadProbe)%HASHSIZE;
        quadProbe++;
    }
    table[hashVal].isPresent = true;
    table[hashVal].value = value_ptr;
}

void* searchHashPtr(hashTable table, char *lexeme){
    int hashVal = hash(lexeme);
    int quadProbe = 1;
    while(table[hashVal].isPresent){
        if(strcmp(table[hashVal].lexeme, lexeme)==0){
            return table[hashVal].value;
        }
        hashVal = (hashVal+quadProbe*quadProbe)%HASHSIZE;
        quadProbe++;
    }
    return NULL;
}

bool keyPresentInHash(hashTable table, char *lexeme){
    int hashVal = hash(lexeme);
    int quadProbe = 1;
    while(table[hashVal].isPresent){
        if(strcmp(table[hashVal].lexeme, lexeme)==0){
            return true;
        }
        hashVal = (hashVal+quadProbe*quadProbe)%HASHSIZE;
        quadProbe++;
    }
    return false;    
}