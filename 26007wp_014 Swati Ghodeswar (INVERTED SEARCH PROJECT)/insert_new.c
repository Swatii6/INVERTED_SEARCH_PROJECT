#include "Invert.h"

int insert_database(const char *word, MainNode *arr[HASH_SIZE], char *filename)
{
    int Index = hash_function(word);
    MainNode *temp = arr[Index];
    int flag = 0;
    MainNode *temp2 = temp;
    ///Case 1 : word is new
    while(temp != NULL)
    {
        temp2 = temp;
        if(strcmp(temp->word, word) == 0)
        {
            ///if word found in the mainNode list
            flag = 1;
            break;
        }
        temp = temp->link1;
    }
    if(flag == 0)
    {
        MainNode *newMainNode = malloc(sizeof(MainNode));
        if(newMainNode == NULL)
        {
            puts("MEMORY NOT ALLOCATED");
            return 0;
        }

        strcpy(newMainNode->word, word);
        newMainNode->file_count = 1;
        newMainNode->link1 = NULL;
        newMainNode->link2 = NULL;
        
        SubNode *newSubNode = malloc(sizeof(SubNode));
        if (newSubNode == NULL)
        {
            free(newMainNode);
            puts("MEMORY NOT ALLOCATED");
            return 0;
        }
        strcpy(newSubNode->filename, filename);
        newSubNode->word_count = 1;
        newSubNode->link = NULL;
        newMainNode->link2 = newSubNode;
        if(arr[Index] == NULL)
        {
            arr[Index] = newMainNode;
            return 1;
        }
       else
       {
          temp2->link1 = newMainNode;
          return 1;
       }
    }
    if(flag == 1)
    {
        int flag_new = 0;
        //case2 : word found but the filename not found in the list
        SubNode *temp_var1 = temp->link2;
        SubNode *temp_var2 = temp_var1;
        while(temp_var1 != NULL)
        {
            temp_var2 = temp_var1;
            if(strcmp(temp_var1->filename , filename) == 0)
            {
                //case3: if word found but filename also found in the list
                flag_new = 1;
                temp_var1->word_count++;
                return 1;
            }
            temp_var1 = temp_var1->link;
        }
        if(flag_new == 0)
        {
            SubNode *newSubNode = malloc(sizeof(SubNode));
            if(newSubNode == NULL)
            {
                puts("MEMORY NOT ALLOCATED");
                return 0;
            }
            strcpy(newSubNode->filename , filename);
            newSubNode->word_count = 1;
            newSubNode->link = NULL;

        if(temp_var2 == NULL)
        {
            temp->link2 = newSubNode;
        }
        else
        {
            temp_var2->link = newSubNode;
        }
            temp->file_count++;
            return 1;
        }
    }
}

