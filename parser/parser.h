/**
 * Group Number 21
 * 1: Naman Luthra 2020A7PS1682P
 * 2: Arnav Tripathi 2020A7PS0082P
 * 3: Arya Kulkarni 2020A7PS1682P
 * 4: Akhil Dev 2020A7PS0032P
 * 5: Dhanush Soma 2020A7PS0050P
**/

#ifndef PARSER_H
#define PARSER_H

#include "parserDef.h"

void fillGrammar(FILE * grammarFile);

symbol getSymbol(char str[]);

void insertEndNode(symLL list, symbol s1);

void printGrammar();

// void parserInit();

//int rightmost_set_bit(unsigned long long *num);

void createParseTable();

void fillFirstSets();

void fillFollowSets();

void printFirstSets();

void printFollowSets();

void printFirst(nonTerminal nt);

// void printRuleFirstSet(ull *firstSet);

void printParseTable();

//void print_parse_tree(tree_node *root);

//void print_parse_tree_for_tool(tree_node *root, tree_type typ);

void printRule(Rule r);

//tree_node *parse_input_source_code(FILE *source);

ull *getFirstRuleSet(symNodePtr node);

// bool isSuperset(ull a[SET_SIZE], ull b[SET_SIZE]);

// void freeGrammar();

//void pretty_print(char *s);

#endif
