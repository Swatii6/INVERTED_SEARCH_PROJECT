
#include "Invert.h"

int input_validation(int argc, char **argv, Filename **head)
{
    if(argc < 2)
    {
        puts("ERROR: PROVIDE VALID INPUT");
        puts("USAGE : ./a.out <file1name.txt> <file2name.txt> ...");
        return 0;
    }
    puts("----------------------------------------------------");
    for(int i = 1; i < argc; i++)
    {   
        int flag = 0;
        if(strstr(argv[i] , ".txt") == NULL)
        {
            return 0;
        }
          printf("FILE EXTENSION VALIDATED SUCCESSFULLY FOR %s\n", argv[i]);
          //check if file exists and can be opened
        Filename *temp = *head;
        while(temp != NULL)
        {
            if(strcmp(temp->filename , argv[i]) == 0)
            {
                printf("%s DUPLICATE FILE\n", argv[i]);
                flag = 1;
                puts("----------------------------------------------------");
                break;
            }
            temp = temp->link;
        }
        if(flag == 1)
        {
            continue;
        }
          FILE *fptr = fopen(argv[i], "r");
          if(fptr == NULL)
          {
            printf("The FILE: %s DOES NOT EXIST\n", argv[i]);
            continue;
          }
          puts("FILE OPENED SUCCESSFULLY");
          //check if file is empty or not
          if(fgetc(fptr) == EOF)
          {
            puts("FILE IS EMPTY");
            fclose(fptr);
            puts("----------------------------------------------------");
            continue;
          }
          puts("FILE IS NOT EMPTY");
          if(insert_last(head, argv[i]) == 0)
          {
            puts("FAILED TO INSERT THE FILENAME TO THE SLL");
            puts("FILE IS EMPTY");
            puts("----------------------------------------------------");
            continue;
          }
          puts("SUCCESSFULLY INSERTED THE FILENAME TO THE SLL");
          puts("----------------------------------------------------");
    }
         puts("INPUT VALIDATION SUCCESFUL");
         puts("----------------------------------------------------");
         return 1;
}

int insert_last(Filename **head, char *gdata)
{
    Filename *newNode = malloc(sizeof(Filename));
    newNode->link = NULL; 
    if(newNode == NULL)
    {
        puts("NO MEMORY ALLOCATED IN HEAP");
        return 0;
    }  
    newNode->filename = malloc(strlen(gdata) + 1);
    if(newNode->filename == NULL)
    {
        puts("MEMORY NOT ALLOCATED");
        return 0;
    }
    strcpy(newNode->filename, gdata);
  
    if(*head == NULL)
    {
        *head = newNode;
        return 1;
    }
    Filename *temp = *head;
    while(temp->link != NULL)
    {
        temp = temp->link;
    }
    temp->link = newNode;
    return 1;
}

void is_duplicate_check(Filename *head, char *fname)
{
    Filename * temp = head;
    while(temp != NULL)
    {
        if(strcmp(temp->filename, fname) == 0)
        {
            return 0;
        }
        temp = temp->link;
    }
    return 1;
}

void initialize_hashtable(MainNode *arr[HASH_SIZE], int size)
{
    for(int i=0; i<size; i++)
    {
        arr[i] = NULL;
    }
}

int hash_function(const char *word)
{
    if(isalpha(word[0]))
    {
        return tolower(word[0]) - 'a';
    }
    return 26;
}

