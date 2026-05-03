/**
 * Group Number 21
 * 1: Naman Luthra 2020A7PS1682P
 * 2: Arnav Tripathi 2020A7PS0082P
 * 3: Arya Kulkarni 2020A7PS1682P
 * 4: Akhil Dev 2020A7PS0032P
 * 5: Dhanush Soma 2020A7PS0050P
**/

#include <stdbool.h>

bool isNumber(char c){
    return (c>='0' && c<='9');
}

bool isLetter(char c){
    if(c>='a' && c<='z') 
        return true;
    else if(c>='A' && c<='Z')
        return true;
    else if(c=='_')
        return true;
    else return false;
}

bool isWS(char c){
    return ((c=='\n' || c=='\t') || c==' ');
}