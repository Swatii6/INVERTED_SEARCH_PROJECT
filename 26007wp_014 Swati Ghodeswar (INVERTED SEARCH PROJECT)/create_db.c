#include "Invert.h"

int create_database(Filename *head, MainNode *arr[HASH_SIZE])
{
    Filename *temp = head;
    char word[30];
    while(temp != NULL)
    {
        printf("Processing: %s\n", temp->filename);
        FILE *fptr = fopen(temp->filename, "r");
        if(fptr == NULL)
        {
            printf("COULDN'T OPEN THE FILE %s\n", temp->filename);
            temp = temp->link;
            continue;
        }
        while(fscanf(fptr, "%29s", word) == 1)
        {
            for(int i=0; word[i] != '\0'; i++)
            {
               word[i] = tolower((unsigned char)word[i]);
            }
            if(insert_database(word, arr, temp->filename) == 0)
            {
                printf("Failed to insert the database %s\n", temp->filename);
                fclose(fptr);
                return 0;
            }
        }
            fclose(fptr);
            temp = temp->link;
    }
    puts("DATABASE CREATION SUCCESSFUL");
    return 1;
}

void display(MainNode *arr[HASH_SIZE])
{
    puts("----------------------------------------------------------");
    printf("INDEX     WORD    FILE_COUNT    FILES + wordcount\n");
    puts("----------------------------------------------------------");
    for(int i=0; i<HASH_SIZE; i++)
    {
        MainNode *temp = arr[i];
        while(temp != NULL)
        {
            printf("[%2d]     ", i);
            printf("%-10s ", temp->word);
            printf("%-10d", temp->file_count);
            SubNode *temp2 = temp->link2;
            while(temp2 != NULL)
            {
                printf("%-5s ->", temp2->filename);
                printf("word count:%d", temp2->word_count);
                temp2 = temp2->link;
                if(temp2 != NULL)
                {
                    printf(" | ");
                }
            }
            printf("\n");

            temp = temp->link1;
        }
    }
}

int search(MainNode *arr[HASH_SIZE], const char *word)
{
    if(word == NULL || word[0] == '\0'  ||  strlen(word) >= 20)
    {
        printf("INVALID WORD ENTRY\n");
        return 0;
    }
    int Index = hash_function(word);
    char search_word[20];
    for(int i=0; word[i] != '\0'; i++)
    {
        search_word[i] = tolower((unsigned char)word[i]);
    }
        MainNode *temp = arr[Index];
        puts("--------------------------------------------------------------");
        while(temp != NULL)
        {
            if(strcmp(temp->word, search_word) == 0)
            {
                printf("[%d] Word: %s\n", Index,temp->word);
                printf("  File Count: %d\n", temp->file_count);
                SubNode *temp2 = temp->link2;
                printf("    FILENAME: ");
                while(temp2 != NULL)
                {
                    printf("%s, ", temp2->filename);
                    printf("Word Count : %d ", temp2->word_count);
                    temp2 = temp2->link;
                    if(temp2 != NULL)
                    {
                        printf(" | ");
                    }
                }        
                 printf("\n");
                 puts("--------------------------------------------------------------");
                 return 1;     
            }
            temp = temp->link1;
        }
        puts("WORD NOT FOUND");
        return 0;
}

