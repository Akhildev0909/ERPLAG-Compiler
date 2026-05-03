/**
 * Group Number 21
 * 1: Naman Luthra 2020A7PS1682P
 * 2: Arnav Tripathi 2020A7PS0082P
 * 3: Arya Kulkarni 2020A7PS1682P
 * 4: Akhil Dev 2020A7PS0032P
 * 5: Dhanush Soma 2020A7PS0050P
**/

#include "set.h"

void setInit(set s){
  for(int i = 0; i < SET_SIZE; i++){
    s[i] = 0;
  }
}

bool isEmptySet (set s){
  for(int i = 0; i < SET_SIZE; i++)
    if(s[i]!=0) return false;
  return true;
}

bool findElemSet(set s, int num){
  return ( (s[num / ULLNUMBITS] & (((1ULL << (ULLNUMBITS - 1)) >> (num % ULLNUMBITS)))) != 0 );
}

void addElemSet(set s, int num){
  s[num/ULLNUMBITS] |= ((1ULL<<(ULLNUMBITS-1))>>(num%ULLNUMBITS));
}

void removeElemSet(set s, int num){
  s[num/ULLNUMBITS] &= (~((1ULL<<(ULLNUMBITS-1))>>(num%ULLNUMBITS)));
}

void setUnion(set dest, set s1, set s2){
  for(int i = 0; i < SET_SIZE; i++){
    dest[i] = s1[i]|s2[i];
  }
}

void setIntersection(set dest, set s1, set s2){
  for(int i = 0; i < SET_SIZE; i++){
    dest[i] = s1[i]&s2[i];
  }
}

bool isSuperset(set s1, set s2){
  for(int i = 0; i < SET_SIZE; i++){
    if(s1[i]&s2[i]!=s2[i]){
      return false;
    }
  }
  return true;
}