/**
 * Group Number 21
 * 1: Naman Luthra 2020A7PS1682P
 * 2: Arnav Tripathi 2020A7PS0082P
 * 3: Arya Kulkarni 2020A7PS1682P
 * 4: Akhil Dev 2020A7PS0032P
 * 5: Dhanush Soma 2020A7PS0050P
**/

#include "tree.h"

tree * createEmptyTree(){
    tree * treePtr = (tree *) malloc(sizeof(tree));

    if(treePtr==NULL)
        perror("Tree initialisation error. Not enough memory to assign...\n");

    treePtr->root = NULL;

    return treePtr;
}

treeNode * createTreeNode(symbol s){
    treeNode * treeNodePtr = (treeNode *) malloc(sizeof(treeNode));

    if(treeNodePtr==NULL)
        perror("TreeNode initialisation error. Not enough memory to assign...\n");
    
    treeNodePtr->sym = s;
    treeNodePtr->parent = NULL;
    treeNodePtr->leftestChild = NULL;
    treeNodePtr->rightestChild = NULL;
    treeNodePtr->leftSibling = NULL;
    treeNodePtr->rightSibling = NULL;

    return treeNodePtr;
}

void addTreeRoot(tree * treePtr, symbol s){
    treePtr->root = createTreeNode(s);
}

void addChildToRight(treeNode * node, symbol s){
    treeNode * newNode = createTreeNode(s);
    newNode->parent = node;
    if(node->rightestChild==NULL){
        node->leftestChild = newNode;
        node->rightestChild = newNode;
    }
    else{
        node->rightestChild->rightSibling = newNode;
        newNode->leftSibling = node->rightestChild;
        node->rightestChild = newNode;
    }
}

void addRuleToTreeNode(treeNode * node, Rule r){
    if(node->sym.isTerminal)
        perror("Terminal has to be a leaf\n");
    
    if(r.base!=node->sym.nt)
        perror("Rule base doesn't match the node's symbol\n");
    
    symNodePtr expPtr = r.expansion.head;
    while(expPtr!=NULL){
        addChildToRight(node, expPtr->nodeSym);
        expPtr = expPtr->next;
    }
}
void printInorderTreeRoot(treeNode * root, FILE * fp){
    if(root==NULL) return;
    treeNode * childrenItr = root->leftestChild;
    printInorderTreeRoot(childrenItr,fp);

    if(root->sym.isTerminal){
        if(TESTMODE) printf("\n%s --> ",terminalString[root->sym.t]);
        fprintf(fp, "%s --> ",terminalString[root->sym.t]);
    }
    else{
        if(TESTMODE) printf("%s --> ",nonTerminalString[root->sym.nt]);
        fprintf(fp, "%s --> ",nonTerminalString[root->sym.nt]);
    }

    while(childrenItr!=NULL){
        childrenItr = childrenItr->rightSibling;
        printInorderTreeRoot(childrenItr,fp);
    }
}
void printInorderTree(tree * treePtr, FILE * fp){
    treeNode * root = treePtr->root;
    printInorderTreeRoot(root,fp);
}