int state1Handler(char inpChar){
    if(isLetter(inpChar) || isNumber(inpChar))
        return 1;
    else return 2;
}