#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char* argv[]){

    //Try to open database file if exists
    FILE* fptr = fopen("./database.mydb", "a+");
    char * line = NULL;
    size_t len = 0;
    ssize_t read;

    if(fptr == NULL){
        printf("Error while opening the file\n");
        return 1;
    }

    if(argc == 2){ //read
        char* key = *(argv+1);

        fseek(fptr, 0, SEEK_SET);

        while ((read = getline(&line, &len, fptr)) != -1) {
            char* token = strtok(line, ";");
            if(strcmp(token, key) == 0){
                token = strtok(NULL, ";");
                if(token == NULL){
                    printf("Malformed database file\n");
                    return 1;
                }
                printf("%s", token);
                return 0;
            }
        }

        printf("No key found\n");
        return 0;
    }


    if(argc == 3){ //write
        char* key = *(argv+1);
        char* value = *(argv+2);
        FILE* fptr_temp = fopen("./database.mydb.temp", "w");
        char tokenized_string[200]; //strings in file should not be higher than this

        fseek(fptr, 0, SEEK_SET);
        int found_key = 0;

        while ((read = getline(&line, &len, fptr)) != -1) {
            strcpy(tokenized_string, line);
            char* token = strtok(tokenized_string, ";");
            if(strcmp(token, key) == 0){
                token = strtok(NULL, ";");
                if(token == NULL){
                    printf("Malformed database file\n");
                    return 1;
                }
                fprintf(fptr_temp, "%s;%s\n", key, value);
                found_key = 1;
            } else {
                fprintf(fptr_temp, "%s", line);
            }
        }

        if(!found_key){//if failed to find key write at the end of file
            fprintf(fptr_temp, "%s;%s\n", key, value);
        }

        fclose(fptr_temp);
        remove("./database.mydb");
        rename("./database.mydb.temp", "./database.mydb");
    }


    //fprintf(fptr, "Hello World\n");
    fclose(fptr);
    if (line){
        free(line);
    }
        
    return 0;
}