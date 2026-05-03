/**
 * Group Number 21
 * 1: Naman Luthra 2020A7PS1682P
 * 2: Arnav Tripathi 2020A7PS0082P
 * 3: Arya Kulkarni 2020A7PS1682P
 * 4: Akhil Dev 2020A7PS0032P
 * 5: Dhanush Soma 2020A7PS0050P
**/


#include "parser.h"
#include "tree.c"
#include "parseTree.c"
#include "grammar.c"

void fillNonTerminalsFile()
{
    FILE *grammarFilePtr = fopen("../grammar.txt", "r");
    FILE *nonterminalFile = fopen("../nonTerminals.txt", "w");
    char ruleStr[RHSLENMAX];
    char delimit[] = " \t\r\n\v\f";
    hashTable nonTerminalTable;
    initHashTable(nonTerminalTable);
    int nonTerminalNumber = 0;

    while (fgets(ruleStr, RHSLENMAX, grammarFilePtr))
    {
        char *symbolItr = strtok(ruleStr, delimit);
        bool isNew, isNonTerminal;

        while (symbolItr != NULL)
        {

            isNonTerminal = (symbolItr[0] >= 'a' && symbolItr[0] <= 'z');
            if (isNonTerminal)
            {
                isNew = (searchHash(nonTerminalTable, symbolItr) == -1);
                if (isNew)
                {
                    fprintf(nonterminalFile, "%s,\n", symbolItr);
                    hashInsert(nonTerminalTable, symbolItr, nonTerminalNumber);
                    nonTerminalNumber++;
                }
            }

            symbolItr = strtok(NULL, delimit);
        }
    }
    fclose(grammarFilePtr);
}

ull *getFirstRuleSet(symNodePtr head)
{
    set fSetNode = (set)malloc(sizeof(ull) * SET_SIZE);
    if (fSetNode == NULL)
    {
        perror("Error allocating memory to the set...");
        exit(1);
    }
    setInit(fSetNode);
    symNodePtr node = head;
    while (node != NULL)
    {
        if (node->nodeSym.isTerminal)
        {
            addElemSet(fSetNode, node->nodeSym.t);
            return fSetNode;
        }
        else
        {
            setUnion(fSetNode, fSetNode, firstSet[node->nodeSym.nt]);
            if (findElemSet(firstSet[node->nodeSym.nt], E))
            {
                if (node->next != NULL)
                {
                    removeElemSet(fSetNode, E);
                }
            }
        }
        node = node->next;
    }
    return fSetNode;
}

void printRule(Rule r)
{
    nonTerminal nt = r.base;
    symNodePtr head = r.expansion.head;
    printf("%s->", nonTerminalString[nt]);
    while (head != NULL)
    {
        if (head->nodeSym.isTerminal)
        {
            printf("%s ", terminalString[head->nodeSym.t]);
        }
        else
        {
            printf("%s ", nonTerminalString[head->nodeSym.nt]);
        }
        head = head->next;
    }
    printf("\n");

}

void printParseTable()
{
    for (int i = 0; i < NUM_OF_NONTERMINALS; i++)
    {
        for (int j = 0; j < NUM_OF_TERMINALS; j++)
        {
            if (parseTable[i][j] != NULL)
            {
                printf("NT-%s T-%s :- ",nonTerminalString[i],terminalString[j]);
                printRule(*(parseTable[i][j]));
            }
            //else printf("NO RULE\n");
        }
    }
}

void printGrammar()
{
    for (int i = 0; i < NUM_OF_RULES; i++)
    {
        printRule(grammar[i]);
    }
}

void printFirst(nonTerminal nt)
{
    printf("First set(%s) {", nonTerminalString[nt]);
    for (int i = 0; i < SET_SIZE; i++)
    {
        for (int j = 0; j < ULLNUMBITS; j++)
        {
            if (firstSet[nt][i] & ((1ULL << (ULLNUMBITS - 1)) >> j))
            {
                printf("%s, ", terminalString[j * ULLNUMBITS + j]);
            }
        }
    }
    printf("\n");
}

void printFirstSets()
{
    for (int i = 0; i < NUM_OF_NONTERMINALS; i++)
    {
        printf("[First %s] = ", nonTerminalString[i]);
        printf("{");
        for (int j = 0; j < SET_SIZE; j++)
        {
            for (int k = 0; k < ULLNUMBITS; k++)
            {
                if (findElemSet(firstSet[i], j * ULLNUMBITS + k))
                {
                    printf("%s, ", terminalString[j * ULLNUMBITS + k]);
                }
            }
        }
        printf("}\n");
    }
}

void printFollowSets()
{
    for (int i = 0; i < NUM_OF_NONTERMINALS; i++)
    {
        printf("FOLLOW[%s] = ", nonTerminalString[i]);
        printf("{ ");
        for (int j = 0; j < SET_SIZE; j++)
        {
            for (int k = 0; k < ULLNUMBITS; k++)
            {
                if (findElemSet(followSet[i], j * ULLNUMBITS + k))
                {
                    printf("%s, ", terminalString[j * ULLNUMBITS + k]);
                }
            }
        }
        printf("}\n");
    }
}

void initFirstAndFollowSets(){
    for(int i=0 ;i<NUM_OF_NONTERMINALS; i++){
        firstSet[i] = (set) malloc(sizeof(ull)*SET_SIZE);
        followSet[i] = (set) malloc(sizeof(ull)*SET_SIZE);
    }
}

void fillFirstSetsFromFile(FILE * firstFilePtr){
    char setStr[RHSLENMAX];
    char delimit[]=" \t\r\n\v\f";

    while(fgets(setStr,RHSLENMAX,firstFilePtr)){
        setStr[strcspn(setStr, "\n")] = 0;
        char * symbolItr = strtok(setStr, delimit);
        symbol nonTerminalSymbol = getSymbol(symbolItr);
        if(nonTerminalSymbol.isTerminal){
            perror("Invalid file: terminal can't be on lhs\n");
        }

        symbolItr = strtok(NULL, delimit);

        while( symbolItr != NULL ) {
            symbol tempSymbol = getSymbol(symbolItr);
            if(!tempSymbol.isTerminal){
                perror("Invalid file: first set can't contain non-terminals\n");
            }
            if (!findElemSet(firstSet[nonTerminalSymbol.nt], tempSymbol.t)){
                addElemSet(firstSet[nonTerminalSymbol.nt], tempSymbol.t);
            }
            symbolItr = strtok(NULL, delimit);
        }
    }
    fclose(firstFilePtr);
}

void fillFollowSetsFromFile(FILE * followFilePtr){
    char setStr[RHSLENMAX];
    char delimit[]=" \t\r\n\v\f";

    while(fgets(setStr,RHSLENMAX,followFilePtr)){
        setStr[strcspn(setStr, "\n")] = 0;
        char * symbolItr = strtok(setStr, delimit);
        symbol nonTerminalSymbol = getSymbol(symbolItr);
        if(nonTerminalSymbol.isTerminal){
            perror("Invalid file: terminal can't be on lhs\n");
        }

        symbolItr = strtok(NULL, delimit);

        while( symbolItr != NULL ) {
            symbol tempSymbol = getSymbol(symbolItr);
            if(!tempSymbol.isTerminal){
                perror("Invalid file: first set can't contain non-terminals\n");
            }
            if (!findElemSet(followSet[nonTerminalSymbol.nt], tempSymbol.t)){
                addElemSet(followSet[nonTerminalSymbol.nt], tempSymbol.t);
            }
            symbolItr = strtok(NULL, delimit);
        }
    }
    fclose(followFilePtr);
}
void fillFirstSetForNonTerminal(nonTerminal nt){
    for(int i=0; i<NUM_OF_RULES; i++){
        if(grammar[i].base == nt){
            symNodePtr head = grammar[i].expansion.head;
            while(head != NULL){
                if(head->nodeSym.isTerminal){
                    if(!findElemSet(firstSet[nt], head->nodeSym.t)){
                        addElemSet(firstSet[nt], head->nodeSym.t);
                    }
                    break;
                }
                else{
                    if(head->nodeSym.nt == nt) break;
                    if(isEmptySet(firstSet[head->nodeSym.nt]))
                        fillFirstSetForNonTerminal(head->nodeSym.nt);
                    setUnion(firstSet[nt], firstSet[nt], firstSet[head->nodeSym.nt]);
                    if(findElemSet(firstSet[nt], E))
                        removeElemSet(firstSet[nt], E);
                    if(!findElemSet(firstSet[head->nodeSym.nt], E))
                        break;
                    head = head->next;
                    if(head == NULL){
                        if(!findElemSet(firstSet[nt], E)){
                            addElemSet(firstSet[nt], E);
                        }
                    }
                }
            }
        }
    }
}

void fillFirstSetsFromGrammar(){
    for(int i=0; i<NUM_OF_NONTERMINALS; i++){
        if(isEmptySet(firstSet[i])) 
            fillFirstSetForNonTerminal(i);
    }
}

void fillFollowSetForNonTerminal(nonTerminal nt){
    for(int j=0; j<NUM_OF_RULES; j++){
        symNodePtr head = grammar[j].expansion.head;
        while(head != NULL){
            if(!(head->nodeSym.isTerminal) && head->nodeSym.nt == nt){
                while(head != NULL){
                    if(head->next == NULL){
                        if(grammar[j].base != nt){
                            if(isEmptySet(followSet[grammar[j].base]))
                                fillFollowSetForNonTerminal(grammar[j].base);
                            setUnion(followSet[nt], followSet[nt], followSet[grammar[j].base]);
                        }
                    }
                    else{
                        if(head->next->nodeSym.isTerminal){
                            if(!findElemSet(followSet[nt], head->next->nodeSym.t)){
                                addElemSet(followSet[nt], head->next->nodeSym.t);
                            }
                            break;
                        }
                        else{
                            setUnion(followSet[nt], followSet[nt], firstSet[head->next->nodeSym.nt]);
                            if(findElemSet(followSet[nt], E))
                                removeElemSet(followSet[nt], E);
                            if(!findElemSet(firstSet[head->next->nodeSym.nt], E))
                                break;
                        }
                    }
                    head = head->next;
                }
            }
            if(head != NULL) head = head->next;
        }
    }
}

void fillFollowSetsFromGrammar(){
    for(int i=0; i<NUM_OF_NONTERMINALS; i++)
        if(isEmptySet(followSet[i]))
            fillFollowSetForNonTerminal(i);
}