/**
 * Group Number 21
 * 1: Naman Luthra 2020A7PS1682P
 * 2: Arnav Tripathi 2020A7PS0082P
 * 3: Arya Kulkarni 2020A7PS1682P
 * 4: Akhil Dev 2020A7PS0032P
 * 5: Dhanush Soma 2020A7PS0050P
**/

#include "stackType.h"

stack* stackInit();

void stackPush(stack* st, void* ptr);

void* stackTop(stack* st);

void* stackPop(stack* st);

bool isEmpty(stack* st);