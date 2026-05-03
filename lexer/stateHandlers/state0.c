int state0Handler(char inpChar){
    // code goes here
    if(isLetter(inpChar))
        return 1;
    else if(isNumber(inpChar))
        return 3;
    else if(inpChar=='=')
        return 12;
    else if(inpChar=='!')
        return 14;
    else if(inpChar==':')
        return 16;
    else if(inpChar=='>')
        return 19;
    else if(inpChar=='<')
        return 25;
    else if(inpChar=='+')
        return 31;
    else if(inpChar=='-')
        return 32;
    else if(inpChar=='/')
        return 33;
    else if(inpChar=='*')
        return 34;
    else if(inpChar=='.')
        return 39;
    else if(inpChar==';')
        return 41;
    else if(inpChar==',')
        return 42;
    else if(inpChar=='[')
        return 43;
    else if(inpChar==']')
        return 44;
    else if(inpChar=='(')
        return 45;
    else if(inpChar==')')
        return 46;
    else if(inpChar==EOF)
        return 47;
    else if(inpChar=='=')
        return 12;
    else if(isWS(inpChar))
        return 48;
    else return -1;
}
