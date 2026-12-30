#include "Invert.h"

int save_database(MainNode *arr[HASH_SIZE])
{
    FILE *fptr = fopen("backup.txt", "w");
    if(fptr == NULL)
    {
        puts("ERROR: Unble to open the backup file");
        return 0;
    }
    for(int i=0; i<HASH_SIZE; i++)
    {
        fprintf(fptr, "#%d ", i);
        MainNode *temp = arr[i];
        if(temp == NULL)
        {
            fprintf(fptr, "\n");
        }
        while(temp != NULL)
        {
            fprintf(fptr, "%s %d", temp->word, temp->file_count);
            SubNode *temp2 = temp->link2;
            while(temp2 != NULL)
            {
                fprintf(fptr, " %s %d ", temp2->filename, temp2->word_count);
                temp2 = temp2->link;
                if(temp2 != NULL)
                {
                    fprintf( fptr ," | ");
                }
            }
            fprintf(fptr, "\n");
            temp = temp->link1;
        }
    }
    fclose(fptr);
    puts("DATABASE SUCCESSFULLY SAVED");
    return 1;
}

#include "Invert.h"

int update_database(MainNode *arr[HASH_SIZE],char *fname, Filename **head)
{
    // Step 1: Validate the new filename
    char *argv[] = {"./a.out", fname};

    if (input_validation(2, argv, head) == 0)
    {
        puts("FAILED TO VALIDATE");
        return 0;
    }

    // Step 2: Open the new file
    FILE *fptr = fopen(fname, "r");

    if (fptr == NULL)
    {
        puts("UNABLE TO OPEN THE FILE");
        return 0;
    }

    // Step 3: Read words from the file
    char word[20];

    while (fscanf(fptr, "%19s", word) == 1)
    {
        // Convert word to lowercase
        for (int i = 0; word[i] != '\0'; i++)
        {
            word[i] = tolower((unsigned char)word[i]);
        }

        // Step 4: Insert word into existing database
        if (insert_database(word, arr, fname) == 0)
        {
            puts("FAILED TO INSERT WORD");

            fclose(fptr);
            return 0;
        }
    }

    // Step 5: Close file
    fclose(fptr);

    puts("DATABASE UPDATED SUCCESSFULLY");

    return 1;
}
