/**
 * Group Number 21
 * 1: Naman Luthra 2020A7PS1682P
 * 2: Arnav Tripathi 2020A7PS0082P
 * 3: Arya Kulkarni 2020A7PS1682P
 * 4: Akhil Dev 2020A7PS0032P
 * 5: Dhanush Soma 2020A7PS0050P
**/

#include <stdio.h>
#include <stdlib.h>

void removeComments(FILE* rp){
    printf("\n");
    char ch;
    int lineNumber = 1;
    if(TESTMODE) printf("%-5d",lineNumber);
    while((ch = fgetc(rp))!=EOF){
        if(ch=='\n'){
            printf("\n");
            lineNumber++;
            if(TESTMODE) printf("%-5d",lineNumber);
        }
        else if(ch!='*'){
            printf("%c", ch);
        }
        else{
            char c = fgetc(rp);
            if(c=='*'){
                while((ch = fgetc(rp))!=EOF){
                    if(ch=='\n'){
                        printf("\n");
                        lineNumber++;
                        if(TESTMODE) printf("%-5d",lineNumber);
                    }
                    else if(ch!='*'){
                        continue;
                    }
                    else{
                        c = fgetc(rp);
                        if(c!='*'){
                            continue;
                        }
                        else{
                            break;
                        }
                    }
                }
            }
            else{
                printf("%c%c", ch, c);
            }
        }
    }
    fclose(rp);
    printf("\n");
}