#include<stdlib.h>
#include<stdio.h>
#include<string.h>


typedef struct{
    char **chunk; //array of strings
    int size; //current chunks
    int capacity; //total slots
} ChunkArray;


// --- CHUNK ARRAY FUNCTIONS ----

ChunkArray *create_array(int initial_capacity){
    ChunkArray *arr = malloc(sizeof(ChunkArray));
    arr->capacity = initial_capacity;
    arr->size = 0;
    arr->chunk = malloc(initial_capacity *sizeof(char *));
    return arr;
}

void append(ChunkArray *arr, char *chunk){
    if(arr->size== arr->capacity){
        arr->capacity *= 2;
        char **temp = realloc(arr->chunk, arr->capacity * sizeof(char *));
        //realloc can fail if system is out of memory
        if (temp == NULL){
            fprintf(stderr,"realloc failure\n");
        }
        arr->chunk = temp;
        
    }
    arr->chunk[arr->size] = strdup(chunk);
    arr->size++;
}

void free_array(ChunkArray *arr){
    for(int i =  0;i < arr->size;i++){
        free(arr->chunk[i]);
        arr->chunk[i] = NULL;
    }
    free(arr->chunk);
    arr->chunk = NULL;
    free(arr);
    arr = NULL;
}


// -- MAIN ---
int main(){

    //creating an array
    ChunkArray *arr = create_array(4);
    
    //count the sentences
    int num_sent = 0;
    
    //substitute for the sample document
    char buffer[1024];
    char line[256];
    FILE *f = fopen("simple.txt","r");
    if (f == NULL){
        fprintf(stderr, "could not open the file\n");
        return 1;
    }
    while (fgets(line, sizeof(line),f) != NULL){
        //printf("%s",line);
            char *token =strtok(line, ".");
            while (token!=NULL){
                append(arr, token);
                token = strtok(NULL,".");
                num_sent++;
            }
    }
    fclose(f);
    
    for(int i = 0; i < arr->size; i++){
        printf("%s\n",arr->chunk[i]);
    }
    
    free_array(arr);  

    return 0;
}
