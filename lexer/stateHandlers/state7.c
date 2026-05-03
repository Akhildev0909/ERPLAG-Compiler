int state7Handler(char inpChar){
    if(isNumber(inpChar))
        return 8;
    else return -1;
}