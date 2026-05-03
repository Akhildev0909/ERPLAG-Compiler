/**
 * Group Number 21
 * 1: Naman Luthra 2020A7PS1682P
 * 2: Arnav Tripathi 2020A7PS0082P
 * 3: Arya Kulkarni 2020A7PS1682P
 * 4: Akhil Dev 2020A7PS0032P
 * 5: Dhanush Soma 2020A7PS0050P
**/

int stateId;

typedef struct token {
    terminal name;
    union{
        struct{
            char str[MAXLEXEMELEN];
        } id;
        int num;
        float rnum;
    };
    int lineNumber;
    char errorString[100];
} TOKEN;

typedef struct tokenNode {
    TOKEN token;
    struct tokenNode * next;
} tokenNode;

typedef struct tokenList{
    tokenNode * head;
    tokenNode * tail;
} TOKEN_LIST;


int retractCount;

hashElem lookupTable[HASHSIZE];
char * buf1;
char * buf2;
char currentLexeme[MAXLEXEMELEN];
int currentLexemeLength;

TOKEN_LIST generatedTokenList;

char * lexemeBeginPtr;
char * lexemeForwardPtr;

int lineNo;