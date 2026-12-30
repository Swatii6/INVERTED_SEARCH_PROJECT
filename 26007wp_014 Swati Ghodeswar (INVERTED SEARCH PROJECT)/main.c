#include "Invert.h"

int main(int argc, char **argv)
{
    MainNode *arr[HASH_SIZE];
    initialize_hashtable(arr,HASH_SIZE);
    MainNode *Main_head = NULL;
    SubNode *Sub_head = NULL;
    int choice;
    char word_search[20];
    Filename *head = NULL;
    if(input_validation(argc,argv,&head) == 0)
    {
        return 0;
    }
    printf("SUCCESSFUL: Inserting Filename to the list : ");
    //traverse(&head);
    do{
        puts("------------MENU-----------");
        puts("1. CREATE DATABASE");
        puts("2. DISPLAY DATABASE");
        puts("3. UPDATE DATABASE");
        puts("4. SAVE DATABASE");
        puts("5. SEARCH ");
        puts("6. EXIT");
        puts("ENTER YOUR CHOICE: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1 : create_database(head, arr);
            break;
            case 2 : display(arr);
            break;
            case 4:
            {
                save_database(arr);
                break;
            }
            case 3:
            {
                char fname[30];

                printf("Enter backup filename: ");
                scanf("%29s", fname);
                update_database(arr, fname, &head);
                break;
            }
            case 5: 
            puts("Please enter word to be searched: ");
            scanf("%s", word_search);
            search(arr, word_search);
            break;
            case 6: 
                puts("Exiting.....");
                return 0;
        }
    
    }while(1);

    return 0;
}

