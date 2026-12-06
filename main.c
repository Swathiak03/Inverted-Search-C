#include "main.h"

int main(int argc, char *argv[])
{
    Flist *head = NULL;

    hash table[SIZE];

    int choice;
    char word[WORD_SIZE];
    char backup_file[FILE_SIZE];
    char filename[FILE_SIZE];

    /* Initialize hash table */

    for (int i = 0; i < SIZE; i++)
    {
        table[i].index = i;
        table[i].link = NULL;
    }

    /* Validate input files */

    if (argc < 2)
    {
        printf("Error: Pass input files through command line\n");
        return FAILURE;
    }

    if (validation(&head, argv) == FAILURE)
    {
        printf("Error: File validation failed\n");
        free_file_list(head);
        return FAILURE;
    }

    printf("\n");
    printf("Input files are validated successfully\n");

    print_list(head);

    while (1)
    {
        printf("\n----- INVERTED SEARCH MENU -----\n");
        printf("1. Create Database\n");
        printf("2. Display Database\n");
        printf("3. Search Database\n");
        printf("4. Save Database\n");
        printf("5. Update Database\n");
        printf("6. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                if (create_database(head, table) == SUCCESS)
                {
                    printf("Database created successfully\n");
                }
                else
                {
                    printf("Database creation failed\n");
                }
                break;

            case 2:
                display_database(table);
                break;

            case 3:
                printf("Enter the word to search: ");
                scanf("%49s", word);

                if (search_database(table, word) == FAILURE)
                {
                    printf("Word not found\n");
                }
                break;

            case 4:
                printf("Enter backup filename: ");
                scanf("%99s", backup_file);

                if (save_database(table, backup_file) == SUCCESS)
                {
                    printf("Database saved successfully\n");
                }
                else
                {
                    printf("Database saving failed\n");
                }
                break;

            case 5:
                printf("Enter the filename to update: ");
                scanf("%99s", filename);

                if (update_database(&head, table, filename) == SUCCESS)
                {
                    printf("Database updated successfully\n");
                }
                else
                {
                    printf("Database update failed\n");
                }
                break;

            case 6:
                free_database(table);
                free_file_list(head);

                printf("Exiting program\n");
                return SUCCESS;

            default:
                printf("Invalid choice\n");
        }
    }

    return SUCCESS;
}