void cpyString(char * dest, char * src, int size){
    strncpy(dest,src,size);
    dest[size-1]='\0';
}