/**
 * Group Number 21
 * 1: Naman Luthra 2020A7PS1682P
 * 2: Arnav Tripathi 2020A7PS0082P
 * 3: Arya Kulkarni 2020A7PS1682P
 * 4: Akhil Dev 2020A7PS0032P
 * 5: Dhanush Soma 2020A7PS0050P
**/

typedef struct treeNode{
    symbol sym;

    struct treeNode* parent;
    struct treeNode* leftSibling;
    struct treeNode* rightSibling;
    struct treeNode* leftestChild;
    struct treeNode* rightestChild;
} treeNode;

typedef struct tree{
    treeNode * root;
} tree;