#ifndef INVERT_H
#define INVERT_H
#define HASH_SIZE 27

#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<stdlib.h>

typedef struct Node 
{
    char *filename;
    struct Node *link;
}Filename;

typedef struct SubNode
{
    char filename[20];
    int word_count;
    struct SubNode *link;
}SubNode;

typedef struct MainNode 
{
    char word[20];
    int file_count;
    struct MainNode *link1;
    SubNode *link2;
}MainNode;

int input_validation(int argc, char **argv, Filename **head);
int insert_last(Filename **head, char *gdata);
void is_duplicate_check(Filename *head, char *fname);
void initialize_hashtable(MainNode *arr[HASH_SIZE], int size);
int hash_function(const char *word);
int insert_database(const char *word, MainNode *arr[HASH_SIZE], char *filename);
int create_database(Filename *head, MainNode *arr[HASH_SIZE]);
void display(MainNode *arr[HASH_SIZE]);
int search(MainNode *arr[HASH_SIZE], const char *word);
int save_database(MainNode *arr[HASH_SIZE]);
int update_database(MainNode *arr[HASH_SIZE],char *fname, Filename **head);

#endif
