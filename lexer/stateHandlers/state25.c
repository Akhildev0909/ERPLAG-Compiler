int state25Handler(char inpChar)
{
    if (inpChar == '=')
        return 27;
    else if (inpChar == '<')
        return 28;
    else
        return 26;
}