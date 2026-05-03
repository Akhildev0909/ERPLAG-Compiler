/**
 * Group Number 21
 * 1: Naman Luthra 2020A7PS1682P
 * 2: Arnav Tripathi 2020A7PS0082P
 * 3: Arya Kulkarni 2020A7PS1682P
 * 4: Akhil Dev 2020A7PS0032P
 * 5: Dhanush Soma 2020A7PS0050P
**/

#ifndef DRIVERTYPE_H
#define DRIVERTYPE_H

#define NUM_OF_TERMINALS 62
#define NUM_OF_NONTERMINALS 76
#define MAX_SYMBOL_LENGTH 50

typedef enum {
    #include "terminals.txt"
} terminal;

typedef enum{
    #include "nonTerminals.txt"
} nonTerminal;


char nonTerminalString[NUM_OF_NONTERMINALS][MAX_SYMBOL_LENGTH];
char terminalString[NUM_OF_NONTERMINALS][MAX_SYMBOL_LENGTH];
hashTable nonTerminalTable;
hashTable terminalTable;
bool TESTMODE;
int BUFFERSIZE;

#endif