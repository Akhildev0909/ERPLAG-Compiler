/**
 * Group Number 21
 * 1: Naman Luthra 2020A7PS1682P
 * 2: Arnav Tripathi 2020A7PS0082P
 * 3: Arya Kulkarni 2020A7PS1682P
 * 4: Akhil Dev 2020A7PS0032P
 * 5: Dhanush Soma 2020A7PS0050P
**/


void generateParseTable(){
    for(int i=0; i<NUM_OF_RULES; i++){
        Rule rule = grammar[i];
        nonTerminal ruleBase = rule.base;
        symNodePtr head = rule.expansion.head;
        while(head){
            if(head->nodeSym.isTerminal){
                parseTable[ruleBase][head->nodeSym.t] = &grammar[i];
                break;
            }
            else{
                for(int terminalItr=0; terminalItr<NUM_OF_TERMINALS; terminalItr++){
                    if(findElemSet(firstSet[head->nodeSym.nt],terminalItr)){
                        parseTable[ruleBase][terminalItr] = &grammar[i];
                    }
                }
                if(!findElemSet(firstSet[head->nodeSym.nt],E)) break;
            }
            head = head->next;
        }
        if(head==NULL){
            for(int terminalItr=0; terminalItr<NUM_OF_TERMINALS; terminalItr++){
                if(findElemSet(followSet[ruleBase],terminalItr)){
                    parseTable[ruleBase][terminalItr] = &grammar[i];
                }
            }
        }
    }
}

bool cmpSymbolAndTerminal(symbol s, terminal t){
    return (s.isTerminal && s.t==t);
}

tree * generateParseTree(TOKEN_LIST tokList){
    // initialise empty stack
    stack * stkPtr = stackInit();

    // create a empty parse tree
    tree * parseTree = createEmptyTree();

    // create a symbol and initialise it to store MAINPROGRAM
    symbol sym;
    sym.isTerminal = false;
    sym.nt = program;
    
    // make a treenode with 'program' 
    treeNode * baseTreeNode =  createTreeNode(sym);

    // set treeNode to root of the parse tree and push it to stack
    parseTree->root = baseTreeNode;
    stackPush(stkPtr, baseTreeNode);

    // initialise pointers for tokenlist iterator and stack top
    tokenNode * tokItr = tokList.head;
    treeNode * stkTop;

    if(tokItr==NULL){
        perror("Empty token list!\n");
    }

    terminal tk;

    while(!isEmpty(stkPtr)){
        // get top of stack and current token name
        stkTop = stackTop(stkPtr);
        if(tokItr==NULL){
            if(parseTable[stkTop->sym.nt][E]==NULL){
                if(TESTMODE) printf("\n=============================================================\n\n");

                printf("\nLine %d : Syntactic Error : Parsing failed expected %s found empty\n\n", tokList.tail->token.lineNumber, nonTerminalString[stkTop->sym.nt]);

                if(TESTMODE) printf("\n=============================================================\n\n");
                return NULL;
            }
            else{
                Rule r = *parseTable[stkTop->sym.nt][E];
                addRuleToTreeNode(stkTop,r);
                if(TESTMODE) printRule(r);
                stackPop(stkPtr);
                continue;
            }
        }
        else tk = tokItr->token.name;

        if(cmpSymbolAndTerminal(stkTop->sym,tk)){
            tokItr = tokItr->next;
            stackPop(stkPtr);
            if(TESTMODE) printf("POP %s\n",terminalString[tk]);
        }
        else if(stkTop->sym.isTerminal){
            if(TESTMODE) printf("\n=============================================================\n\n");
            
            printf("\nLine %d : Syntactic Error : Unexpected token %s expected %s\n\n", tokItr->token.lineNumber, terminalString[tk], terminalString[stkTop->sym.t]);

            //panic mode recovery
            if(stkTop->sym.t==SEMICOL){
                if(TESTMODE){
                    printf("Panic mode recovery initialised\n");
                    printf("POP SEMICOL");
                }
                stackPop(stkPtr);
                continue;
            }
            else if(tk==SEMICOL){
                while(!isEmpty(stkPtr) && !(
                    (stkTop->sym.isTerminal && stkTop->sym.t==SEMICOL)
                    ||
                    (stkTop->sym.isTerminal==false && stkTop->sym.nt==statements)
                )){
                    printf("POP \n");
                    stackPop(stkPtr);
                    stkTop = stackTop(stkPtr);
                }
                if(stkTop==NULL) continue;
                else{
                    if(stkTop->sym.isTerminal) continue;
                    else tokItr = tokItr->next;
                }
                continue;
            }
            if(TESTMODE){
                printf("Panic mode recovery initialised\n");
                printf("Move next ");
            }
            while(tokItr!=NULL && !cmpSymbolAndTerminal(stkTop->sym,tokItr->token.name)){
                if(TESTMODE) printf("%s->",terminalString[tokItr->token.name]);
                    tokItr = tokItr->next;
            }
            printf("\n");
            if(TESTMODE) printf("\n=============================================================\n\n");
        }
        else if(parseTable[stkTop->sym.nt][tk]==NULL){
            if(parseTable[stkTop->sym.nt][E]==NULL){
                if(TESTMODE) printf("\n=============================================================\n\n");

                printf("\nLine %d : Syntactic Error : Expected %s got %s \n\n", tokItr->token.lineNumber, nonTerminalString[stkTop->sym.nt], terminalString[tk]);
                
                //panic mode recovery
                tokenNode * temp = tokItr;
                if(TESTMODE){
                    printf("\nPanic mode recovery initialised....\n");
                    printf("Trying to find a match in follow set of %s.... \n",nonTerminalString[stkTop->sym.nt]);
                }
                while(temp!=NULL && !findElemSet(followSet[stkTop->sym.nt],temp->token.name))
                    temp = temp->next;
                if(temp!=NULL){
                    tokItr = temp;
                    if(TESTMODE){
                        printf("Match found in follow set of %s \n",nonTerminalString[stkTop->sym.nt]);
                        printf("POP %s\n",nonTerminalString[stkTop->sym.nt]);
                    }
                    stackPop(stkPtr);
                }
                else{
                    if(TESTMODE){
                        printf("Failed to find a match in follow set of %s \n",nonTerminalString[stkTop->sym.nt]);
                        printf("Trying to find a match in first set of %s.... \n",nonTerminalString[stkTop->sym.nt]);
                    }
                    temp = tokItr;
                    while(temp!=NULL && !findElemSet(firstSet[stkTop->sym.nt],temp->token.name))
                        temp = temp->next;
                    if(temp!=NULL){
                        tokItr = temp;
                        if(TESTMODE){
                            printf("Match found in first set of %s %s \n",nonTerminalString[stkTop->sym.nt], terminalString[temp->token.name]);
                            Rule r = *parseTable[stkTop->sym.nt][tokItr->token.name];
                            printRule(r);
                        }
                    }
                    else{
                        if(TESTMODE)
                            printf("Failed to find a match in first set of %s \n",nonTerminalString[stkTop->sym.nt]);
                        temp = tokItr;
                        while(temp!=NULL && !(temp->token.name==SEMICOL))
                            temp = temp->next;
                        if(temp!=NULL){
                            stkTop = stackTop(stkPtr);
                            while(!isEmpty(stkPtr) && ((!stkTop->sym.isTerminal) && stkTop->sym.nt==statements)){
                                stackPop(stkPtr);
                            }
                        }
                        else{
                            if(TESTMODE)
                                printf("Error recovery failed popping %s \n",nonTerminalString[stkTop->sym.nt]);
                            stackPop(stkPtr);
                        }
                    }
                }
                if(TESTMODE) printf("\n=============================================================\n\n");
            }
            else{
                Rule r = *parseTable[stkTop->sym.nt][E];
                addRuleToTreeNode(stkTop,r);
                if(TESTMODE) printRule(r);
                stackPop(stkPtr);
            }
        }
        else{
            Rule r = *parseTable[stkTop->sym.nt][tk];
            if(TESTMODE) printRule(r);
            addRuleToTreeNode(stkTop,r);
            stackPop(stkPtr);
            treeNode * temp = stackTop(stkPtr);

            treeNode * ruleItr = stkTop->rightestChild;
            while(ruleItr!=NULL){
                stackPush(stkPtr, ruleItr);
                ruleItr = ruleItr->leftSibling;
            }
        }
    }

    if(tokItr!=NULL){
        if(TESTMODE) printf("\n=============================================================\n\n");

        printf("\nLine %d : Syntactic Error : Parsing failed couldn't recover \n\n", tokItr->token.lineNumber);

        if(TESTMODE) printf("\n=============================================================\n\n");

        return NULL;
    }
    else return parseTree;
}