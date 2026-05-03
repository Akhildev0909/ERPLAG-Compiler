/**
 * Group Number 21
 * 1: Naman Luthra 2020A7PS1682P
 * 2: Arnav Tripathi 2020A7PS0082P
 * 3: Arya Kulkarni 2020A7PS1682P
 * 4: Akhil Dev 2020A7PS0032P
 * 5: Dhanush Soma 2020A7PS0050P
**/

#define NUM_OF_RULES 147
#define SET_SIZE 10
#define NO_RULE_FOUND -1
#define RHSLENMAX 200


typedef struct{
    union{
        terminal t;
        nonTerminal nt;
        };
    bool isTerminal;
} symbol;

extern  FILE* parseTreeFilePtr;


typedef struct symNode{
    symbol nodeSym;
    struct symNode* next;
}symNode;


typedef struct symNode* symNodePtr; 

typedef struct{
    symNodePtr head;
    symNodePtr tail;
} symLL;

typedef struct{
    nonTerminal base;
    symLL expansion;
} Rule;


set firstSet[NUM_OF_NONTERMINALS];
set followSet[NUM_OF_NONTERMINALS];

Rule grammar[NUM_OF_RULES];

symbol terminalArr[NUM_OF_TERMINALS];

Rule* parseTable[NUM_OF_NONTERMINALS][NUM_OF_TERMINALS];