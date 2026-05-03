int state19Handler(char inpChar)
{
    if (inpChar == '=')
        return 21;
    else if (inpChar == '>')
        return 22;
    else
        return 20;
}