#include "main.h"

int update_database(Flist **head, hash table[], char *filename)
{
    if (head == NULL || filename == NULL)
        return FAILURE;

    /* Check extension */

    int len = strlen(filename);

    if (len < 5 ||
        strcmp(filename + len - 4, ".txt") != 0)
    {
        printf("Only .txt files are allowed\n");
        return FAILURE;
    }

    /* Check duplicate filename */

    Flist *temp = *head;

    while (temp != NULL)
    {
        if (strcmp(temp->filename, filename) == 0)
        {
            printf("File already exists\n");
            return FAILURE;
        }

        temp = temp->link;
    }

    /* Check file */

    FILE *fptr = fopen(filename, "r");

    if (fptr == NULL)
    {
        printf("Unable to open file\n");
        return FAILURE;
    }

    fseek(fptr, 0, SEEK_END);

    if (ftell(fptr) == 0)
    {
        printf("File is empty\n");
        fclose(fptr);
        return FAILURE;
    }

    fclose(fptr);

    /* Insert filename */

    if (insert_at_last(head, filename) == FAILURE)
        return FAILURE;

    /* Find newly inserted node */

    Flist *new_node = *head;

    while (new_node->link != NULL)
        new_node = new_node->link;

    /* Update database using new file */

    if (create_database(new_node, table) == FAILURE)
        return FAILURE;

    return SUCCESS;
}