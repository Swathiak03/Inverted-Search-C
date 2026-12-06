
#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SIZE 27
#define WORD_SIZE 50
#define FILE_SIZE 100

#define SUCCESS 0
#define FAILURE -1

// File linked list
typedef struct node
{
    char filename[FILE_SIZE];
    struct node *link;
} Flist;

// Sub node - stores filename and word count
typedef struct s_node
{
    int word_count;
    char f_name[FILE_SIZE];
    struct s_node *sublink;
} sub_node;

// Main node - stores word and its file list
typedef struct m_node
{
    char word[WORD_SIZE];
    int file_count;
    sub_node *sublink;
    struct m_node *mainlink;
} main_node;

// Hash table
typedef struct hash_t
{
    int index;
    main_node *link;
} hash;

// Function declarations

// File validation and linked list
int validation(Flist **head, char *argv[]);
int insert_at_last(Flist **head, char *filename);
void print_list(Flist *head);

// Database creation
int create_database(Flist *head, hash table[]);
void upload_to_hashtable(char *word, char *filename, hash table[]);

// Database display
void display_database(hash table[]);

// Database search
int search_database(hash table[], char *word);

// Save and load database
int save_database(hash table[], char *backup_file);
int load_database(hash table[], char *backup_file);

// Update database
int update_database(Flist **head, hash table[], char *filename);

// Free allocated memory
void free_database(hash table[]);
void free_file_list(Flist *head);

#endif
