/**
 * Group Number 21
 * 1: Naman Luthra 2020A7PS1682P
 * 2: Arnav Tripathi 2020A7PS0082P
 * 3: Arya Kulkarni 2020A7PS1682P
 * 4: Akhil Dev 2020A7PS0032P
 * 5: Dhanush Soma 2020A7PS0050P
**/

#include "lexerDef.h"

TOKEN getNextToken(FILE *fp);

char getNextCharacter();

void retract(int numChar);

void fillBuffer(char *buf, FILE *fp);

void fillLookUpTable();

void fillTerminalString();

void lexerInit(FILE* src);

void tokenizeFile(FILE* src);

// void removeComments(FILE* src, char* noCommentFile);

terminal searchLookUpTable(char* lexeme);