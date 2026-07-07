#include<stdlib.h>
#include<stdio.h>
#include<string.h>


int main(){

    //count the sentences
    int num_sent = 0;
    
    //substitute for the sample document
    char buffer[1024];
    char line[256];
    FILE *f = fopen("simple.txt","r");
    while (fgets(line, sizeof(line),f) != NULL){
        //printf("%s",line);
            char *token =strtok(line, ".");
            while (token!=NULL){
                printf("%s",token);
                token = strtok(NULL,".");
                num_sent++;
            }
    }
    fclose(f);
    //printing the num of sentences
    printf("/nthe number of setnences: %d",num_sent);

    return 0;
}
