/**
 * Group Number 21
 * 1: Naman Luthra 2020A7PS1682P
 * 2: Arnav Tripathi 2020A7PS0082P
 * 3: Arya Kulkarni 2020A7PS1682P
 * 4: Akhil Dev 2020A7PS0032P
 * 5: Dhanush Soma 2020A7PS0050P
**/

#include "stack.h"

stack* stackInit(){
    stack* st = (stack*)malloc(sizeof(stack));
    if(st==NULL){
        perror("Stack initialisation error. Not enough memory to assign...\n");
    }
    st->size = STACKSIZE;
    st->arr = malloc(sizeof(void*)*(st->size));
    if(st->arr==NULL){
        perror("Stack array initialisation error. Not enough memory to assign...");
    }
    st->top = 0;
    return st;
}

void stackPush(stack* st, void* ptr){
    if(st->top==(st->size)){
        st->size *= 2;
        void** temp = realloc(st->arr, sizeof(void*)*st->size);
        if(temp==NULL){
            perror("Error in doubling stack size... Not enough space\n");
        }
        else{
            st->arr = temp;
        }
    }
    st->arr[st->top] = ptr;
    (st->top)++;
}

void* stackPop(stack* st){
    if(st->top==0){
        return NULL;
    }
    (st->top)--;
    return st->arr[st->top];
}

void* stackTop(stack* st){
    if(st->top==0){
        return NULL;
    }
    int topElemPos = st->top-1;
    return st->arr[topElemPos];
}

bool isEmpty(stack* st){
    if(stackTop(st)==NULL){
        return true;
    }
    else return false;
}