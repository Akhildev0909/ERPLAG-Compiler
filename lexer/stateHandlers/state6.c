int state6Handler(char inpChar){
    if(isNumber(inpChar))
        return 8;
    else if(inpChar=='+' | inpChar=='-')
        return 7;
    else return -1;
}