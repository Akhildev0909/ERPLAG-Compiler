/**
 * Group Number 21
 * 1: Naman Luthra 2020A7PS1682P
 * 2: Arnav Tripathi 2020A7PS0082P
 * 3: Arya Kulkarni 2020A7PS1682P
 * 4: Akhil Dev 2020A7PS0032P
 * 5: Dhanush Soma 2020A7PS0050P
**/


#include <stdlib.h>
#include "parser.h"

symbol getSymbol(char str[])
{
    symbol sy;

    if (str[0] >= 'a' && str[0] <= 'z')
    {
        sy.isTerminal = false;
        sy.nt = searchHash(nonTerminalTable, str);
        if(sy.nt==-1) printf("-1   %s\n",str);
    }
    else if (str[0] >= 'A' && str[0] <= 'Z')
    {
        sy.isTerminal = true;
        sy.t = searchHash(terminalTable, str);
        if(sy.t==-1) printf("-1   %s\n",str);
    }
    return sy;
}

symNodePtr createNode(symbol s)
{
    symNodePtr node = (symNodePtr) malloc(sizeof(symNode));
    node->nodeSym = s;
    node->next = NULL;
    return node;
}

void fillGrammar(FILE * grammarFilePtr)
{
    char ruleStr[RHSLENMAX];
    char delimit[]=" \t\r\n\v\f";
    int ruleNumber = 0;

    while(fgets(ruleStr,RHSLENMAX,grammarFilePtr)){
        ruleStr[strcspn(ruleStr, "\n")] = 0;
        char * symbolItr = strtok(ruleStr, delimit);
        symbol baseSymbol = getSymbol(symbolItr);
        if(baseSymbol.isTerminal){
            perror("Invalid grammar rule terminal can't be on lhs\n");
        }
        else {
            grammar[ruleNumber].base = getSymbol(symbolItr).nt;
        }

        symbolItr = strtok(NULL, delimit);

        while( symbolItr != NULL ) {
            symbol tempSymbol = getSymbol(symbolItr);
            symNodePtr node = createNode(tempSymbol);
            if(grammar[ruleNumber].expansion.head == NULL){
                grammar[ruleNumber].expansion.head = node;
                grammar[ruleNumber].expansion.tail = node;
            }
            else{
                grammar[ruleNumber].expansion.tail->next = node;
                grammar[ruleNumber].expansion.tail = node;
            }
            symbolItr = strtok(NULL, delimit);
        }

        ruleNumber++;
    }
    fclose(grammarFilePtr);
}