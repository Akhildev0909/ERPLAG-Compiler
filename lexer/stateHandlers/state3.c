int state3Handler(char inpChar){
    if(isNumber(inpChar))
        return 3;
    else if(inpChar=='.')
        return 4;
    else if(inpChar=='e' || inpChar=='E')
        return 6;
    else return 10;
}