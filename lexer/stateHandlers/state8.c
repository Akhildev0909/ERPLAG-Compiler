int state8Handler(char inpChar){
    if(isNumber(inpChar))
        return 8;
    else return 9;
}