terminal searchLookUpTable(char *lexeme)
{
    int res = searchHash(lookupTable, lexeme);
    if (res == KEYNOTFOUND)
        return ID;
    else
        return res;
}

TOKEN getToken() {
    TOKEN tk;
    currentLexeme[currentLexemeLength]='\0';
    terminal lookupTableResult = searchLookUpTable(currentLexeme);
    tk.name = lookupTableResult;
    strlcpy(tk.id.str, currentLexeme, currentLexemeLength+1);
    return tk;
}