int state5Handler(char inpChar){
    if(isNumber(inpChar))
        return 5;
    else if(inpChar=='e' || inpChar=='E')
        return 6;
    else return 11;
}