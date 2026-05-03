/**
 * Group Number 21
 * 1: Naman Luthra 2020A7PS1682P
 * 2: Arnav Tripathi 2020A7PS0082P
 * 3: Arya Kulkarni 2020A7PS1682P
 * 4: Akhil Dev 2020A7PS0032P
 * 5: Dhanush Soma 2020A7PS0050P
**/

#include "lexer.h"
#include "helper.c"
#include "stateHandlers/state0.c"
#include "stateHandlers/state1.c"
#include "stateHandlers/state2.c"
#include "stateHandlers/state3.c"
#include "stateHandlers/state4.c"
#include "stateHandlers/state5.c"
#include "stateHandlers/state6.c"
#include "stateHandlers/state7.c"
#include "stateHandlers/state8.c"
#include "stateHandlers/state12.c"
#include "stateHandlers/state14.c"
#include "stateHandlers/state16.c"
#include "stateHandlers/state19.c"
#include "stateHandlers/state22.c"
#include "stateHandlers/state25.c"
#include "stateHandlers/state28.c"
#include "stateHandlers/state34.c"
#include "stateHandlers/state35.c"
#include "stateHandlers/state36.c"
#include "stateHandlers/state39.c"
#include "stateHandlers/state48.c"

char getNextCharacter(){
    char c = *lexemeForwardPtr;
    if(c=='\n') lineNo++;
    lexemeForwardPtr++;
    if(currentLexemeLength<MAXLEXEMELEN){
        currentLexeme[currentLexemeLength] = c;
        currentLexemeLength++;
    }
    return c;
}

void retract(int numChar){
    char *switchBuffer, *currentBuffer;
    currentLexemeLength -= numChar;
    if(lexemeForwardPtr >= buf1 && lexemeForwardPtr < buf1+BUFFERSIZE){
        switchBuffer = buf2;
        currentBuffer = buf1;
    }
    else{
        switchBuffer = buf1;
        currentBuffer = buf2;
    }
    lexemeForwardPtr -= numChar;
    if (lexemeForwardPtr < currentBuffer){
        int negRetraction = currentBuffer - lexemeForwardPtr;
        lexemeForwardPtr = switchBuffer + BUFFERSIZE-1 - negRetraction;
        retractCount++;
    }
}

void fillBuffer(char *buf, FILE *fp){
    int num = fread(buf, 1, BUFFERSIZE-1, fp);
    buf[BUFFERSIZE-1] = EOF;
    if (num != BUFFERSIZE-1)
        buf[num] = EOF;
}

TOKEN getNextToken(FILE *fp)
{
    char c = '~';
    TOKEN tk;
    currentLexemeLength = 0;
    while (true){
        tk.lineNumber = lineNo;
        switch (stateId){
            case -1:
                stateId = 0;
                tk.name = LEXERROR;
                return tk;
            case 0:
                c = getNextCharacter();
                stateId = state0Handler(c);
                if(stateId==-1){
                    strlcpy(tk.id.str, currentLexeme, currentLexemeLength+1);
                    strcpy(tk.errorString, "Unexpected character type!");
                }
                break;
            case 1:
                c = getNextCharacter();
                stateId = state1Handler(c);
                break;
            case 2:
                stateId = 0;
                if(c=='\n') lineNo--;
                retract(1);
                tk = getToken();
                tk.lineNumber = lineNo;
                strlcpy(tk.id.str, currentLexeme, currentLexemeLength+1);
                return tk;
            case 3:
                c = getNextCharacter();
                stateId = state3Handler(c);
                break;
            case 4:
                c = getNextCharacter();
                stateId = state4Handler(c);
                if(stateId==-1){
                    retract(1);
                    strlcpy(tk.id.str, currentLexeme, currentLexemeLength+1);
                    strcpy(tk.errorString, "Expected a number after . in floating type!");
                }
                break;
            case 5:
                c = getNextCharacter();
                stateId = state5Handler(c);
                break;
            case 6:
                c = getNextCharacter();
                stateId = state6Handler(c);
                if(stateId==-1){
                    retract(1);
                    strlcpy(tk.id.str, currentLexeme, currentLexemeLength+1);
                    strcpy(tk.errorString, "Expected +/- or a number after exponent definition!");
                }
                break;
            case 7:
                c = getNextCharacter();
                stateId = state7Handler(c);
                if(stateId==-1){
                    strlcpy(tk.id.str, currentLexeme, currentLexemeLength+1);
                    strcpy(tk.errorString, "Expected a number after exponent definition!");
                }
                break;
            case 8:
                c = getNextCharacter();
                stateId = state8Handler(c);
                break;
            case 9:
                stateId = 0;
                if(c=='\n') lineNo--;
                retract(1);
                tk.name = RNUM;
                currentLexeme[currentLexemeLength] = '\0';
                tk.rnum = atof(currentLexeme);
                lexemeBeginPtr = lexemeForwardPtr+1;
                return tk;
            case 10:
                stateId = 0;
                if(c=='\n') lineNo--;
                retract(1);
                tk.name = NUM;
                currentLexeme[currentLexemeLength] = '\0';
                tk.num = atoi(currentLexeme);
                lexemeBeginPtr = lexemeForwardPtr+1;
                return tk;
            case 11:
                stateId = 0;
                if(c=='\n') lineNo--;
                retract(1);
                tk.name = RNUM;
                currentLexeme[currentLexemeLength] = '\0';
                tk.rnum = atof(currentLexeme);
                lexemeBeginPtr = lexemeForwardPtr+1;
                return tk;
            case 12:
                c = getNextCharacter();
                stateId = state12Handler(c);
                if(stateId==-1){
                    retract(1);
                    strlcpy(tk.id.str, currentLexeme, currentLexemeLength+1);
                    strcpy(tk.errorString, "Operator '=' is not defined, for assignment use the operator ':=' and for comparision use '=='");
                }
                break;
            case 13:
                stateId = 0;
                tk.name = EQ;
                lexemeBeginPtr = lexemeForwardPtr+1;
                strlcpy(tk.id.str, currentLexeme, currentLexemeLength+1);
                return tk;
            case 14:
                c = getNextCharacter();
                stateId = state14Handler(c);
                if(stateId==-1){
                    retract(1);
                    strlcpy(tk.id.str, currentLexeme, currentLexemeLength+1);
                    strcpy(tk.errorString, "Operator '!' in not defined in language specification");
                }
                break;
            case 15:
                stateId = 0;
                tk.name = NE;
                lexemeBeginPtr = lexemeForwardPtr+1;
                strlcpy(tk.id.str, currentLexeme, currentLexemeLength+1);
                return tk;
            case 16:
                c = getNextCharacter();
                stateId = state16Handler(c);
                break;
            case 17:
                stateId = 0;
                tk.name = ASSIGNOP;
                lexemeBeginPtr = lexemeForwardPtr+1;
                strlcpy(tk.id.str, currentLexeme, currentLexemeLength+1);
                return tk;
            case 18:
                stateId = 0;
                if(c=='\n') lineNo--;
                retract(1);
                tk.name = COLON;
                lexemeBeginPtr = lexemeForwardPtr+1;
                strlcpy(tk.id.str, currentLexeme, currentLexemeLength+1);
                return tk;
            case 19:
                c = getNextCharacter();
                stateId = state19Handler(c);
                break;
            case 20:
                stateId = 0;
                if(c=='\n') lineNo--;
                retract(1);
                tk.name = GT;
                lexemeBeginPtr = lexemeForwardPtr+1;
                strlcpy(tk.id.str, currentLexeme, currentLexemeLength+1);
                return tk;
            case 21:
                stateId = 0;
                tk.name = GE;
                lexemeBeginPtr = lexemeForwardPtr+1;
                strlcpy(tk.id.str, currentLexeme, currentLexemeLength+1);
                return tk;
            case 22:
                c = getNextCharacter();
                stateId = state22Handler(c);
                break;
            case 23:
                stateId = 0;
                tk.name = DRIVERENDDEF;
                lexemeBeginPtr = lexemeForwardPtr+1;
                strlcpy(tk.id.str, currentLexeme, currentLexemeLength+1);
                return tk;
            case 24:
                stateId = 0;
                if(c=='\n') lineNo--;
                retract(1);
                tk.name = ENDDEF;
                lexemeBeginPtr = lexemeForwardPtr+1;
                strlcpy(tk.id.str, currentLexeme, currentLexemeLength+1);
                return tk;
            case 25:
                c = getNextCharacter();
                stateId = state25Handler(c);
                break;
            case 26:
                stateId = 0;
                if(c=='\n') lineNo--;
                retract(1);
                tk.name = LT;
                lexemeBeginPtr = lexemeForwardPtr+1;
                strlcpy(tk.id.str, currentLexeme, currentLexemeLength+1);
                return tk;
            case 27:
                stateId = 0;
                tk.name = LE;
                lexemeBeginPtr = lexemeForwardPtr+1;
                strlcpy(tk.id.str, currentLexeme, currentLexemeLength+1);
                return tk;
            case 28:
                c = getNextCharacter();
                stateId = state28Handler(c);
                break;
            case 29:
                stateId = 0;
                tk.name = DRIVERDEF;
                lexemeBeginPtr = lexemeForwardPtr+1;
                strlcpy(tk.id.str, currentLexeme, currentLexemeLength+1);
                return tk;
            case 30:
                stateId = 0;
                if(c=='\n') lineNo--;
                retract(1);
                tk.name = DEF;
                lexemeBeginPtr = lexemeForwardPtr+1;
                strlcpy(tk.id.str, currentLexeme, currentLexemeLength+1);
                return tk;
            case 31:
                stateId = 0;
                tk.name = PLUS;
                lexemeBeginPtr = lexemeForwardPtr+1;
                strlcpy(tk.id.str, currentLexeme, currentLexemeLength+1);
                return tk;
            case 32:
                stateId = 0;
                tk.name = MINUS;
                lexemeBeginPtr = lexemeForwardPtr+1;
                strlcpy(tk.id.str, currentLexeme, currentLexemeLength+1);
                return tk;
            case 33:
                stateId = 0;
                tk.name = DIV;
                lexemeBeginPtr = lexemeForwardPtr+1;
                strlcpy(tk.id.str, currentLexeme, currentLexemeLength+1);
                return tk;
            case 34:
                c = getNextCharacter();
                stateId = state34Handler(c);
                break;
            case 35:
                c = getNextCharacter();
                stateId = state35Handler(c);
                break;
            case 36:
                c = getNextCharacter();
                stateId = state36Handler(c);
                break;
            case 37:
                stateId = 0;
                currentLexemeLength = 0;
                break;
            case 38:
                stateId = 0;
                if(c=='\n') lineNo--;
                retract(1);
                tk.name = MUL;
                lexemeBeginPtr = lexemeForwardPtr+1;
                strlcpy(tk.id.str, currentLexeme, currentLexemeLength+1);
                return tk;
            case 39:
                c = getNextCharacter();
                stateId = state39Handler(c);
                if(stateId==-1){
                    retract(1);
                    strlcpy(tk.id.str, currentLexeme, currentLexemeLength+1);
                    strcpy(tk.errorString, "Operator '.' in not defined in language specification. Did you mean '..' ?");
                }
                break;
            case 40:
                stateId = 0;
                tk.name = RANGEOP;
                lexemeBeginPtr = lexemeForwardPtr+1;
                strlcpy(tk.id.str, currentLexeme, currentLexemeLength+1);
                return tk;
            case 41:
                stateId = 0;
                tk.name = SEMICOL;
                lexemeBeginPtr = lexemeForwardPtr+1;
                strlcpy(tk.id.str, currentLexeme, currentLexemeLength+1);
                return tk;
            case 42:
                stateId = 0;
                tk.name = COMMA;
                lexemeBeginPtr = lexemeForwardPtr+1;
                strlcpy(tk.id.str, currentLexeme, currentLexemeLength+1);
                return tk;
            case 43:
                stateId = 0;
                tk.name = SQBO;
                lexemeBeginPtr = lexemeForwardPtr+1;
                strlcpy(tk.id.str, currentLexeme, currentLexemeLength+1);
                return tk;
            case 44:
                stateId = 0;
                tk.name = SQBC;
                lexemeBeginPtr = lexemeForwardPtr+1;
                strlcpy(tk.id.str, currentLexeme, currentLexemeLength+1);
                return tk;
            case 45:
                stateId = 0;
                tk.name = BO;
                lexemeBeginPtr = lexemeForwardPtr+1;
                strlcpy(tk.id.str, currentLexeme, currentLexemeLength+1);
                return tk;
            case 46:
                stateId = 0;
                tk.name = BC;
                lexemeBeginPtr = lexemeForwardPtr+1;
                strlcpy(tk.id.str, currentLexeme, currentLexemeLength+1);
                return tk;
            case 47:
                stateId = 0;
                int num;
                if(lexemeForwardPtr == buf1+BUFFERSIZE-1){
                    if(retractCount==0)
                        fillBuffer(buf2,fp);
                    else retractCount--;
                    lexemeForwardPtr = buf2;
                }
                else if(lexemeForwardPtr == buf2+BUFFERSIZE-1){
                    if(retractCount==0)
                        fillBuffer(buf1,fp);
                    else retractCount--;
                    lexemeForwardPtr = buf1;
                }
                else{
                    tk.name = TERMINATE;
                    strlcpy(tk.id.str, currentLexeme, currentLexemeLength+1);
                return tk;
                }
                break;
            case 48:
                c = getNextCharacter();
                stateId = state48Handler(c);
                break;
            case 49:
                stateId = 0;
                if(c=='\n') lineNo--;
                retract(1);
                currentLexemeLength = 0;
                break;
        }
    }
}

void fillLookUpTable()
{
    hashInsert(lookupTable, "integer", INTEGER);
    hashInsert(lookupTable, "real", REAL);
    hashInsert(lookupTable, "boolean", BOOLEAN);
    hashInsert(lookupTable, "of", OF);
    hashInsert(lookupTable, "array", ARRAY);
    hashInsert(lookupTable, "start", START);
    hashInsert(lookupTable, "end", END);
    hashInsert(lookupTable, "declare", DECLARE);
    hashInsert(lookupTable, "module", MODULE);
    hashInsert(lookupTable, "driver", DRIVER);
    hashInsert(lookupTable, "program", PROGRAM);
    hashInsert(lookupTable, "get_value", GET_VALUE);
    hashInsert(lookupTable, "print", PRINT);
    hashInsert(lookupTable, "use", USE);
    hashInsert(lookupTable, "with", WITH);
    hashInsert(lookupTable, "parameters", PARAMETERS);
    hashInsert(lookupTable, "true", TRUE);
    hashInsert(lookupTable, "false", FALSE);
    hashInsert(lookupTable, "takes", TAKES);
    hashInsert(lookupTable, "input", INPUT);
    hashInsert(lookupTable, "returns", RETURNS);
    hashInsert(lookupTable, "AND", AND);
    hashInsert(lookupTable, "OR", OR);
    hashInsert(lookupTable, "for", FOR);
    hashInsert(lookupTable, "in", IN);
    hashInsert(lookupTable, "switch", SWITCH);
    hashInsert(lookupTable, "case", CASE);
    hashInsert(lookupTable, "break", BREAK);
    hashInsert(lookupTable, "default", DEFAULT);
    hashInsert(lookupTable, "while", WHILE);
}

void lexerInit(FILE *src)
{
    initHashTable(lookupTable);
    fillLookUpTable();
    stateId = 0;
    buf1 = (char *) malloc(sizeof(char)*BUFFERSIZE);
    buf2 = (char *) malloc(sizeof(char)*BUFFERSIZE);
    lexemeBeginPtr = buf1;
    lexemeForwardPtr = buf1;
    lineNo = 1;
    generatedTokenList.head = NULL;
    generatedTokenList.tail = NULL;

    fseek(src, 0, SEEK_SET);
    fillBuffer(buf1, src);
}

void addTokenToTokenList(TOKEN tk){
    tokenNode * newNode  = (tokenNode *) malloc(sizeof(tokenNode));
    newNode->next = NULL;
    newNode->token = tk;
    if(generatedTokenList.head==NULL){
        generatedTokenList.head = newNode;
        generatedTokenList.tail = newNode;
    }
    else{
        generatedTokenList.tail->next = newNode;
        generatedTokenList.tail = newNode;
    }
}

void tokenizeFile(FILE *src){
    TOKEN currentToken;
    lexerInit(src);
    printf("%-15s  |  %-20s  |  %-20s\n", "LINE_NUMBER", "LEXEME", "TOKEN_NAME");
    while(true) {
        currentToken = getNextToken(src);
        if(currentToken.name == TERMINATE)
            break;
        else if(currentToken.name == LEXERROR){
            if(TESTMODE) printf("\n=============================================================\n\n");

            printf("\nLine %d : Lexical Error : %s\n",currentToken.lineNumber, currentToken.errorString);

            if(TESTMODE){
                printf("\n%-15d  |  ", currentToken.lineNumber);
                printf("%-20s  |  ", currentToken.id.str);
                printf("%-20s\n", terminalString[currentToken.name]);
            }
            else printf("\nLexeme Read : %s\n\n",currentToken.id.str);

            if(TESTMODE) printf("\n=============================================================\n\n");
        }
        else {
            addTokenToTokenList(currentToken);
            printf("%-15d  |  ", currentToken.lineNumber);
            switch (currentToken.name) {
            case NUM:
                printf("%-20d  |  ", currentToken.num);
                break;
            case RNUM:
                printf("%-20f  |  ", currentToken.rnum);
                break;
            default:
                printf("%-20s  |  ", currentToken.id.str);
                break;
            }
            printf("%-20s\n", terminalString[currentToken.name]);
        }
    }
}