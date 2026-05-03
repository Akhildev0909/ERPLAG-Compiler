/**
 * Group Number 21
 * 1: Naman Luthra 2020A7PS1682P
 * 2: Arnav Tripathi 2020A7PS0082P
 * 3: Arya Kulkarni 2020A7PS1682P
 * 4: Akhil Dev 2020A7PS0032P
 * 5: Dhanush Soma 2020A7PS0050P
**/

#ifndef TREE_H
#define TREE_H

#include "treeType.h"

tree * createEmptyTree();

treeNode * createTreeNode(symbol s);

void addTreeRoot(tree * treePtr, symbol s);

void addRuleToTreeNode(treeNode * node, Rule r);

void printInorderTree(tree * treePtr, FILE * fp);

#endif
