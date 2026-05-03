int state4Handler(char inpChar){
    if(isNumber(inpChar))
        return 5;
    else if(inpChar=='.'){
        retract(1);
        return 10;
    }
    else return -1;
}